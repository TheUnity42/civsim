package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TCamera;

import lombok.AllArgsConstructor;
import lombok.Data;

@Data
@AllArgsConstructor
public class Camera {

    private Vector3 position;
    private Vector3 target;
    private float fov;

    public MemorySegment toNative(final Arena arena) {
        final MemorySegment segment = TCamera.allocate(arena);
        TCamera.position(segment, position.toNative(arena));
        TCamera.target(segment, target.toNative(arena));
        TCamera.fov(segment, fov);
        return segment;
    }

    public static class Orbital extends Camera {

        private float radius;
        private float yaw;
        private float pitch;
        private float angularRate = 0.001f;
        private float translationRate = 0.1f;
        private Vector2 lastMouse = new Vector2(0f, 0f);

        public Orbital(float radius, float yaw, float pitch, Vector3 target, float fov) {
            super(new Vector3(0f, 0f, 0f), target, fov);
            this.radius = radius;
            this.yaw = yaw;
            this.pitch = pitch;
            updateCamera();
        }

        public void updateCamera() {
            float xzr = (float) (radius * Math.cos(pitch));
            getPosition().setX(getTarget().getX() + (float) (xzr * Math.sin(yaw)));
            getPosition().setY(getTarget().getY() + (float) (radius * Math.sin(pitch)));
            getPosition().setZ(getTarget().getZ() + (float) (xzr * Math.cos(yaw)));
        }

        public void update() {
            //
            final Input input = Engine.getInput();
            final float scale = input.isShift() ? 3.0f : 1.0f;
            final Vector3 mouse = input.getMousePosition();

            // zoom
            if (input.getMousePosition().getZ() != 0) {
                radius -= (scale * input.getMousePosition().getZ() * radius * 0.1f);
            }

            // rotation
            if (input.isMouseDown(MouseButton.LEFT)) {
                float deltaX = mouse.getX() - lastMouse.getX();
                float deltaY = mouse.getY() - lastMouse.getY();

                yaw -= deltaX * angularRate;
                pitch += deltaY * angularRate;
            }

            lastMouse.setX(mouse.getX());
            lastMouse.setY(mouse.getY());

            // translation
            final float panRate = scale * translationRate * (radius / 10.0f);
            if (input.isKeyDown(KeyCode.A)) {
                getTarget().incrementX((float) Math.sin(yaw) * panRate);
                getTarget().incrementZ((float) -Math.cos(yaw) * panRate);
            }
            if (input.isKeyDown(KeyCode.D)) {
                getTarget().incrementX((float) -Math.sin(yaw) * panRate);
                getTarget().incrementZ((float) Math.cos(yaw) * panRate);
            }
            if (input.isKeyDown(KeyCode.W)) {
                getTarget().incrementX((float) -Math.sin(yaw) * panRate);
                getTarget().incrementZ((float) -Math.cos(yaw) * panRate);
            }
            if (input.isKeyDown(KeyCode.S)) {
                getTarget().incrementX((float) Math.sin(yaw) * panRate);
                getTarget().incrementZ((float) Math.cos(yaw) * panRate);
            }

            updateCamera();
            Engine.setCamera(this);
        }

    }

}
