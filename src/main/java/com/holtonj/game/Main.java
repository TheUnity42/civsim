package com.holtonj.game;

import com.holtonj.thingamajig.Camera;
import com.holtonj.thingamajig.Color;
import com.holtonj.thingamajig.Engine;
import com.holtonj.thingamajig.KeyCode;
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
        Camera camera = new Camera(
                new Vector3(5.0f, 5.0f, 5.0f),
                new Vector3(0.0f, 0.0f, 0.0f),
                45.0f);
        Engine.setCamera(camera);
        Engine.sync();

        final Model obelisk = Engine.loadModel("src/main/resources/assets/obelisk.glb");

        while (!Thread.currentThread().isInterrupted()) {
            // update the camera
            float camRate = Engine.getInput().isShift() ? 0.3f : 0.1f;

            if (Engine.getInput().isKeyDown(KeyCode.D)) {
                camera.getPosition().setX(camera.getPosition().getX() + camRate);
            } else if (Engine.getInput().isKeyDown(KeyCode.A)) {
                camera.getPosition().setX(camera.getPosition().getX() - camRate);
            }

            // draw obelisk
            Engine.drawModel(obelisk, new Vector3(1f, 0f, 0f), 1f, Color.WHITE);

            Engine.setCamera(camera);
            Engine.sync();
        }
    }

}
