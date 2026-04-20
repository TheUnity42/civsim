package com.holtonj.game;

import com.holtonj.thingamajig.Camera;
import com.holtonj.thingamajig.Color;
import com.holtonj.thingamajig.Engine;
import com.holtonj.thingamajig.Model;
import com.holtonj.thingamajig.Vector3;
import com.holtonj.thingamajig.Window;

public class Main {

    public static void main(String[] args) {
        final Window window = Window.builder()
                .width(800)
                .height(600)
                .title("Test Window")
                .targetFps(60)
                .build();
        // initialize
        Engine.init(window);
        // spawn the java side thread
        Thread thread = new Thread(Main::javaThread, "Java-Thread");
        thread.start();
        // run loop
        Engine.run();
        thread.interrupt();
        try {
            thread.join();
        } catch (final Exception ex) {
            ex.printStackTrace();
        }
        // JVM exit
        System.exit(0);
    }

    private static void javaThread() {
        // set camera
        Camera.Orbital camera = new Camera.Orbital(
                5.0f, 0.0f, 0.5f,
                new Vector3(0.0f, 0.0f, 0.0f),
                45.0f);
        Engine.setCamera(camera);
        Engine.sync();

        final Model obelisk = Engine.loadModel("src/main/resources/assets/obelisk.glb");

        while (!Thread.currentThread().isInterrupted()) {
            camera.update();

            // draw obelisk
            Engine.drawModel(obelisk, new Vector3(0f, 0f, 0f), 1f, Color.WHITE);

            Engine.sync();
        }
    }

}
