package com.holtonj.thingamajig;

import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TInput;
import com.holtonj.thingamajig.FFM.thingamajig_h;

import lombok.Data;

@Data
public class Input {

    private final Vector3 mousePosition;
    private final byte[] mouseDown;
    private final byte[] mousePressed;
    private final byte[] keyDown;
    private final byte[] keyPressed;

    private final MemorySegment mouseDownSegment;
    private final MemorySegment mousePressedSegment;
    private final MemorySegment keyDownSegment;
    private final MemorySegment keyPressedSegment;

    public Input() {
        this.mousePosition = new Vector3(0.0f, 0.0f, 0.0f);
        this.mouseDown = new byte[thingamajig_h.MAX_MOUSE_CODES()];
        this.mousePressed = new byte[thingamajig_h.MAX_MOUSE_CODES()];
        this.keyDown = new byte[thingamajig_h.MAX_KEYBOARD_CODES()];
        this.keyPressed = new byte[thingamajig_h.MAX_KEYBOARD_CODES()];
        this.mouseDownSegment = MemorySegment.ofArray(this.mouseDown);
        this.mousePressedSegment = MemorySegment.ofArray(this.mousePressed);
        this.keyDownSegment = MemorySegment.ofArray(this.keyDown);
        this.keyPressedSegment = MemorySegment.ofArray(this.keyPressed);
    }

    public void fromNative(final MemorySegment segment) {
        mousePosition.fromNative(segment);
        MemorySegment.copy(
                segment, TInput.mouseDown$offset(),
                mouseDownSegment, 0, thingamajig_h.MAX_MOUSE_CODES());
        MemorySegment.copy(
                segment, TInput.mousePressed$offset(),
                mousePressedSegment, 0, thingamajig_h.MAX_MOUSE_CODES());
        MemorySegment.copy(
                segment, TInput.keyDown$offset(),
                keyDownSegment, 0, thingamajig_h.MAX_KEYBOARD_CODES());
        MemorySegment.copy(
                segment, TInput.keyPressed$offset(),
                keyPressedSegment, 0, thingamajig_h.MAX_KEYBOARD_CODES());
    }

    public boolean isMouseDown(final MouseButton button) {
        return button != null && mouseDown[button.getCode()] != 0;
    }

    public boolean isMousePressed(final MouseButton button) {
        return button != null && mousePressed[button.getCode()] != 0;
    }

    public boolean isKeyDown(final KeyCode code) {
        return code != null && keyDown[code.getCode()] != 0;
    }

    public boolean isKeyPressed(final KeyCode code) {
        return code != null && keyPressed[code.getCode()] != 0;
    }

    public boolean isShift() {
        return isKeyDown(KeyCode.LEFT_SHIFT) || isKeyDown(KeyCode.RIGHT_SHIFT);
    }

    public boolean isCtrl() {
        return isKeyDown(KeyCode.LEFT_CONTROL) || isKeyDown(KeyCode.RIGHT_CONTROL);
    }

    public boolean isAlt() {
        return isKeyDown(KeyCode.LEFT_ALT) || isKeyDown(KeyCode.RIGHT_ALT);
    }
}
