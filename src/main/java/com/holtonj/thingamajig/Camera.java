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

}
