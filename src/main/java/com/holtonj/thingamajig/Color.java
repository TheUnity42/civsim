package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TColor;

import lombok.Data;

@Data
public class Color {

    private byte r;
    private byte g;
    private byte b;
    private byte a;

    public Color(int r, int g, int b) {
        this(r, g, b, 255);
    }

    public Color(int r, int g, int b, int a) {
        this.r = (byte) r;
        this.g = (byte) g;
        this.b = (byte) b;
        this.a = (byte) a;
    }

    public MemorySegment toNative(final Arena arena) {
        final MemorySegment segment = TColor.allocate(arena);
        TColor.r(segment, r);
        TColor.g(segment, g);
        TColor.b(segment, b);
        TColor.a(segment, a);
        return segment;
    }

    public static final Color LIGHTGRAY = new Color(200, 200, 200);
    public static final Color GRAY = new Color(130, 130, 130);
    public static final Color DARKGRAY = new Color(80, 80, 80);
    public static final Color YELLOW = new Color(253, 249, 0);
    public static final Color GOLD = new Color(255, 203, 0);
    public static final Color ORANGE = new Color(255, 161, 0);
    public static final Color PINK = new Color(255, 109, 194);
    public static final Color RED = new Color(230, 41, 55);
    public static final Color MAROON = new Color(190, 33, 55);
    public static final Color GREEN = new Color(0, 228, 48);
    public static final Color LIME = new Color(0, 158, 47);
    public static final Color DARKGREEN = new Color(0, 117, 44);
    public static final Color SKYBLUE = new Color(102, 191, 255);
    public static final Color BLUE = new Color(0, 121, 241);
    public static final Color DARKBLUE = new Color(0, 82, 172);
    public static final Color PURPLE = new Color(200, 122, 255);
    public static final Color VIOLET = new Color(135, 60, 190);
    public static final Color DARKPURPLE = new Color(112, 31, 126);
    public static final Color WHITE = new Color(255, 255, 255);
    public static final Color BLACK = new Color(0, 0, 0);
    public static final Color BLANK = new Color(0, 0, 0, 0);

}
