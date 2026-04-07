#ifndef THINGAMAJIG_H
#define THINGAMAJIG_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_STRLEN 512
#define MAX_MOUSE_CODES 7
#define MAX_KEYBOARD_CODES 512
#define MAX_MODEL_COUNT 1024
#define MAX_COMMAND_BUFFER_SIZE 1024
#define MAX_RENDER_BUFFER_SIZE 1024

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uintptr_t;
typedef uintptr_t TModelHandle;

typedef struct {
    float x;
    float y;
} TVector2;

typedef struct {
    float x;
    float y;
    float z;
} TVector3;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} TColor;

typedef struct {
    uint32_t width;
    uint32_t height;
    char* title;
    uint32_t targetFps;
    uint32_t windowFlags;
} TWindow;

typedef struct {
    TVector3 position;
    TVector3 target;
    float fov;
} TCamera;

typedef struct {
    TVector3 mousePosition;
    _Bool mouseDown[MAX_MOUSE_CODES];
    _Bool mousePressed[MAX_MOUSE_CODES];
    _Bool keyDown[MAX_KEYBOARD_CODES];
    _Bool keyPressed[MAX_KEYBOARD_CODES];
} TInput;

/**
 * @brief initializes the game window.
 *
 * @param window
 */
void TInit(TWindow window);

/**
 * @brief Runs the central game engine loop. must be run on the same thread as TInit
 *
 * @param window
 */
void TRun(void);

/**
 * @brief Perform a syncronization between the off thread and the rendering thread
 *
 */
void TSync(void);

/**
 * @brief Sets the main camera configuration
 *
 * @param camera
 */
void TSetCamera(TCamera camera);

/**
 * @brief
 *
 * @return TInput
 */
TInput TGetInput(void);

/**
 * @brief Loads a model from a file. This should be a glb file with its own textures contained
 *
 * @param file
 * @return TModelHandle
 */
TModelHandle TLoadModel(const char* file);

/**
 * @brief Unloads a model and frees resources.
 *
 * @param handle
 */
void TUnloadModel(TModelHandle handle);

/**
 * @brief Renders a model on screen
 *
 * @param model
 * @param position
 * @param scale
 * @param tint
 */
void TDrawModel(TModelHandle model, TVector3 position, float scale, TColor tint);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // THINGAMAJIG_H
