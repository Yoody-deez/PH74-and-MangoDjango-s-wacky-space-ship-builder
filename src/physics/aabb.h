#pragma once

#include "../core/vector3.h"

struct AABB {
    Vector3 min;
    Vector3 max;

    bool intersects(const AABB& other) const {
        return min.x < other.max.x &&
               max.x > other.min.x &&

               min.y < other.max.y &&
               max.y > other.min.y &&

               min.z < other.max.z &&
               max.z > other.min.z;
    }

    static AABB fromCenterSize(
        const Vector3& center,
        const Vector3& size
    ) {
        return {
            Vector3(
                center.x - size.x * 0.5f,
                center.y - size.y * 0.5f,
                center.z - size.z * 0.5f
            ),
            Vector3(
                center.x + size.x * 0.5f,
                center.y + size.y * 0.5f,
                center.z + size.z * 0.5f
            )
        };
    }
};