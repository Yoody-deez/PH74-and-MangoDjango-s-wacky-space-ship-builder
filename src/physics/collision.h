#pragma once
#include "aabb.h"
#include <vector>

namespace Collision {

    using Component = float Vector3::*;

    struct AxisMovement {
        float distance;
        bool blocked;
    };

    inline AxisMovement clipAxis(
        const AABB& body,
        const std::vector<AABB>& colliders,
        float delta,
        Component axis,
        Component side1,
        Component side2
    );
}