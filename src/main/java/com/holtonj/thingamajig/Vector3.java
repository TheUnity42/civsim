package com.holtonj.thingamajig;

import java.lang.foreign.Arena;
import java.lang.foreign.MemorySegment;

import com.holtonj.thingamajig.FFM.TVector3;

import lombok.AllArgsConstructor;
import lombok.Data;

@Data
@AllArgsConstructor
public class Vector3 {

    private float x;
    private float y;
    private float z;

    public MemorySegment toNative(final Arena arena) {
        final MemorySegment segment = TVector3.allocate(arena);
        TVector3.x(segment, x);
        TVector3.y(segment, y);
        TVector3.z(segment, z);
        return segment;
    }

    public void fromNative(final MemorySegment segment) {
        x = TVector3.x(segment);
        y = TVector3.y(segment);
        z = TVector3.z(segment);
    }

    public float incrementX(float dx) {
        return x += dx;
    }

    public float incrementY(float dy) {
        return y += dy;
    }

    public float incrementZ(float dz) {
        return z += dz;
    }

}
