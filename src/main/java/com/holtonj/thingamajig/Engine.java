package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TColor;
import com.holtonj.thingamajig.FFM.thingamajig_h;

import lombok.experimental.UtilityClass;

@UtilityClass
public class Engine {

    private static Input input;

    public static void init(Window window) {
        try {
            // System.load("C:\\Projects\\thingamajig\\build\\thingamajig.dll");
            System.loadLibrary("thingamajig");
        } catch (final Exception ex) {
            ex.printStackTrace();
        }

        try (final Arena arena = Arena.ofConfined()) {
            // initialize
            thingamajig_h.TInit(window.toNative(arena));
        }

        // initialize inputs
        input = new Input();
    }

    public static void run() {
        // run main game loop
        thingamajig_h.TRun();
    }

    public static void sync() {
        // call sync and swap buffers
        thingamajig_h.TSync();
        // set inputs post sync
        try (final Arena arena = Arena.ofConfined()) {
            final MemorySegment segment = thingamajig_h.TGetInput(arena);
            input.fromNative(segment);
        }
    }

    public static void setCamera(final Camera camera) {
        try (final Arena arena = Arena.ofConfined()) {
            // set camera
            thingamajig_h.TSetCamera(camera.toNative(arena));
        }
    }

    public static Input getInput() {
        return input;
    }

    public static Model loadModel(final String path) {
        try (final Arena arena = Arena.ofConfined()) {
            final MemorySegment segment = arena.allocateFrom(path);
            final long handle = thingamajig_h.TLoadModel(segment);
            return new Model(handle);
        }
    }

    public static void unloadModel(final Model model) {
        thingamajig_h.TUnloadModel(model.getHandle());
    }

    public static void drawModel(final Model model, Vector3 position, float scale, Color tint) {
        try (final Arena arena = Arena.ofConfined()) {
            thingamajig_h.TDrawModel(
                    model.getHandle(),
                    position.toNative(arena),
                    scale,
                    tint.toNative(arena));
        }
    }

}
