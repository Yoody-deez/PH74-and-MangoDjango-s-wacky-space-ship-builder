#pragma once
#include "../core/vector3.h"

struct AABB {
    Vector3 min;
    Vector3 max;

    bool intersects(const AABB& other) const;

    static AABB fromCenterSize(
        const Vector3& center,
        const Vector3& size
    );
};