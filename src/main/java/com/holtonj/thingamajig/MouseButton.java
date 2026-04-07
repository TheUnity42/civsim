package com.holtonj.thingamajig;

public enum MouseButton {
    LEFT(0),
    RIGHT(1),
    MIDDLE(2),
    SIDE(3),
    EXTRA(4),
    FORWARD(5),
    BACK(6);

    public final int code;

    MouseButton(int code) {
        this.code = code;
    }

    public int getCode() {
        return code;
    }
}
