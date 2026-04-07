package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TVector2;

import lombok.AllArgsConstructor;
import lombok.Data;

@Data
@AllArgsConstructor
public class Vector2 {

    private float x;
    private float y;

    public MemorySegment toNative(final Arena arena) {
        final MemorySegment segment = TVector2.allocate(arena);
        TVector2.x(segment, x);
        TVector2.y(segment, y);
        return segment;
    }

}
