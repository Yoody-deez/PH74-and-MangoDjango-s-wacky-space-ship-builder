#pragma once

#include "aabb.h"
#include <vector>

namespace Collision {

    using Component = float Vector3::*;

    struct AxisMovement {
        float distance;
        bool blocked;
    };

    AxisMovement clipAxis(
        const AABB& body,
        const std::vector<AABB>& colliders,
        float delta,
        Component axis,
        Component side1,
        Component side2
    );

    bool segmentHitsCylinderApprox(
        const Vector3& start,
        const Vector3& end,
        float projectileRadius,
        const Vector3& cylinderCenter,
        float cylinderRadius,
        float cylinderHalfHeight,
        Component axis,
        Component side1,
        Component side2
    );
}