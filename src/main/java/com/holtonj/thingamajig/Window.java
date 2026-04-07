package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TWindow;

import lombok.Builder;
import lombok.Data;

@Data
@Builder
public class Window {

    private int width;
    private int height;
    private String title;
    private int targetFps;
    private int windowFlags;

    public MemorySegment toNative(final Arena arena) {
        final MemorySegment segment = TWindow.allocate(arena);
        TWindow.width(segment, width);
        TWindow.height(segment, height);
        TWindow.targetFps(segment, targetFps);
        TWindow.windowFlags(segment, windowFlags);

        final MemorySegment str = arena.allocateFrom(title);
        TWindow.title(segment, str);

        return segment;
    }

}
