#include "thingamajig.h"
#include "raylib.h"
#include <stdatomic.h>
#include <string.h>

typedef struct {
    enum { T_CMD_LOAD, T_CMD_UNLOAD } type;
    uintptr_t handle;
} TCommand;

typedef struct {
    TCommand commands[MAX_COMMAND_BUFFER_SIZE];
    int count;
} TCommandBuffer;

typedef struct {
    uintptr_t handle;
    Vector3 position;
    float scale;
    Color tint;
} TRenderCommand;

typedef struct {
    TRenderCommand commands[MAX_RENDER_BUFFER_SIZE];
    int count;
} TRenderBuffer;

typedef struct {
    Model model;
    char path[MAX_STRLEN];
    enum { T_MODEL_EMPTY, T_MODEL_RESERVED, T_MODEL_LOADED } state;
} TModelSlot;

/*
 * Sync Primitives
 */
static atomic_bool alive = false;
static atomic_bool sync = false;

/*
 * Swap Buffers
 */
static TCommandBuffer commandBufferA = {0};
static TCommandBuffer commandBufferB = {0};
static TCommandBuffer* liveCommandBuffer = &commandBufferA;
static TCommandBuffer* backCommandBuffer = &commandBufferB;

static TRenderBuffer renderBufferA = {0};
static TRenderBuffer renderBufferB = {0};
static TRenderBuffer* liveRenderBuffer = &renderBufferA;
static TRenderBuffer* backRenderBuffer = &renderBufferB;

static Camera cameraA = {0};
static Camera cameraB = {0};
static Camera* liveCamera = &cameraA;
static Camera* backCamera = &cameraB;

static TInput inputA = {0};
static TInput inputB = {0};
static TInput* liveInput = &inputA;
static TInput* backInput = &inputB;

/*
 * Resources
 */
static TModelSlot models[MAX_MODEL_COUNT] = {0};

#define SWAPPTR(a, b)                                                                                                  \
    do {                                                                                                               \
        auto tmp = (a);                                                                                                \
        (a) = (b);                                                                                                     \
        (b) = tmp;                                                                                                     \
    } while (0)

static inline Vector3 TCastVector3(TVector3 vector) {
    return (Vector3){vector.x, vector.y, vector.z};
}

static inline Color TCastColor(TColor color) {
    return (Color){color.r, color.g, color.b, color.a};
}

static void TPollInput(void) {
    // get mouse positions
    Vector2 mousePosition = GetMousePosition();
    liveInput->mousePosition.x = mousePosition.x;
    liveInput->mousePosition.y = mousePosition.y;
    liveInput->mousePosition.z = GetMouseWheelMove();
    // get mouse button pressed and holds
    for (int i = 0; i < MAX_MOUSE_CODES; i++) {
        liveInput->mouseDown[i] = IsMouseButtonDown(i);
        liveInput->mousePressed[i] = IsMouseButtonPressed(i);
    }
    // get all keycode pressed and holds
    for (int i = 0; i < MAX_KEYBOARD_CODES; i++) {
        liveInput->keyDown[i] = IsKeyDown(i);
        liveInput->keyPressed[i] = IsKeyPressed(i);
    }
}

void TInit(TWindow window) {
    // set configuration
    SetConfigFlags(window.windowFlags);
    // initialize window
    InitWindow((int)window.width, (int)window.height, window.title);
    // set target FPS
    SetTargetFPS((int)window.targetFps);
    // setup cameras
    cameraA.up = (Vector3){0.0f, 1.0f, 0.0f};
    cameraB.up = (Vector3){0.0f, 1.0f, 0.0f};
    cameraA.projection = CAMERA_PERSPECTIVE;
    cameraB.projection = CAMERA_PERSPECTIVE;

    atomic_store_explicit(&alive, true, memory_order_release);
}

void TRun(void) {
    // start loop
    while (!WindowShouldClose()) {
        // poll inputs
        TPollInput();

        // perform swap
        if (atomic_load_explicit(&sync, memory_order_acquire) == true) {
            // reset buffers
            liveCommandBuffer->count = 0;
            liveRenderBuffer->count = 0;
            // swap all pointers
            SWAPPTR(liveCommandBuffer, backCommandBuffer);
            SWAPPTR(liveRenderBuffer, backRenderBuffer);
            SWAPPTR(liveInput, backInput);
            // copy camera config
            *liveCamera = *backCamera;
            // sync performed
            atomic_store_explicit(&sync, false, memory_order_release);
        }

        // perform all commands
        for (int i = 0; i < liveCommandBuffer->count; i++) {
            TCommand* cmd = &liveCommandBuffer->commands[i];
            if (cmd->type == T_CMD_LOAD) {
                // load and optimize model
                models[cmd->handle].model = LoadModel(models[cmd->handle].path);
                GenTextureMipmaps(&models[cmd->handle].model.materials->maps[MATERIAL_MAP_DIFFUSE].texture);
                models[cmd->handle].state = T_MODEL_LOADED;
            } else if (cmd->type == T_CMD_UNLOAD) {
                // unload model if its present
                if (models[cmd->handle].state == T_MODEL_LOADED) {
                    UnloadModel(models[cmd->handle].model);
                }
                models[cmd->handle].state = T_MODEL_EMPTY;
            }
        }

        // start the frame
        BeginDrawing();
        // clear frame
        ClearBackground(WHITE);
        // begin 3D rendering mode
        BeginMode3D(*liveCamera);

        DrawGrid(10, 1.0f);

        // perform all renders
        for (int i = 0; i < liveRenderBuffer->count; i++) {
            TRenderCommand* cmd = &liveRenderBuffer->commands[i];
            // draw model if loaded
            if (models[cmd->handle].state == T_MODEL_LOADED) {
                DrawModel(models[cmd->handle].model, cmd->position, cmd->scale, cmd->tint);
            }
        }

        EndMode3D();

        // 2D Drawing phase
        DrawFPS(10, 10);

        EndDrawing();
    }

    // in shutdown. set unalive
    atomic_store_explicit(&alive, false, memory_order_release);

    // unload all models
    for (uintptr_t i = 0; i < MAX_MODEL_COUNT; ++i) {
        if (models[i].state == T_MODEL_LOADED) {
            UnloadModel(models[i].model);
        }
    }

    // close window
    CloseWindow();
}

void TSync(void) {
    // signal sync to trigger buffer swap
    atomic_store_explicit(&sync, true, memory_order_release);
    // wait for buffer swap to occur
    while (atomic_load_explicit(&sync, memory_order_acquire) == true) {
        // check if the engine shutdown
        if (!atomic_load_explicit(&alive, memory_order_acquire)) {
            return;
        }

        // spin lock
    }
}

void TSetCamera(TCamera camera) {
    backCamera->position = TCastVector3(camera.position);
    backCamera->target = TCastVector3(camera.target);
    backCamera->fovy = camera.fov;
}

TInput TGetInput(void) {
    return *backInput;
}

TModelHandle TLoadModel(const char* file) {
    // find a free slot
    TModelHandle handle = MAX_MODEL_COUNT;
    for (uintptr_t i = 0; i < MAX_MODEL_COUNT; i++) {
        if (models[i].state == T_MODEL_EMPTY) {
            // reserve the spot
            handle = i;
            models[i].state = T_MODEL_RESERVED;
            strncpy(models[i].path, file, MAX_STRLEN - 1);
        }
    }

    // if we didnt found a spot
    if (handle >= MAX_MODEL_COUNT || backCommandBuffer->count >= MAX_COMMAND_BUFFER_SIZE) {
        return MAX_MODEL_COUNT;
    }

    // create a command to load the model
    TCommand* cmd = &backCommandBuffer->commands[backCommandBuffer->count++];
    cmd->type = T_CMD_LOAD;
    cmd->handle = handle;

    // return handle
    return handle;
}

void TUnloadModel(TModelHandle handle) {
    if (handle >= MAX_MODEL_COUNT || backCommandBuffer->count >= MAX_COMMAND_BUFFER_SIZE)
        return;

    // create a command to unload the model
    TCommand* cmd = &backCommandBuffer->commands[backCommandBuffer->count++];
    cmd->type = T_CMD_UNLOAD;
    cmd->handle = handle;
}

void TDrawModel(TModelHandle handle, TVector3 position, float scale, TColor tint) {
    if (handle >= MAX_MODEL_COUNT || backRenderBuffer->count >= MAX_RENDER_BUFFER_SIZE)
        return;

    // create a render command
    TRenderCommand* cmd = &backRenderBuffer->commands[backRenderBuffer->count++];
    cmd->handle = handle;
    cmd->position = TCastVector3(position);
    cmd->scale = scale;
    cmd->tint = TCastColor(tint);
}
