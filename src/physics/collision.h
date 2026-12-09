#pragma once

#include "aabb.h"
#include <algorithm>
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
    ) {
        AxisMovement result{delta, false};

        constexpr float epsilon = 0.00001f;

        for (const AABB& obstacle : colliders) {

            // Vérifier le chevauchement sur les
            // deux axes perpendiculaires.
            bool overlap1 =
                body.min.*side1 < obstacle.max.*side1 - epsilon &&
                body.max.*side1 > obstacle.min.*side1 + epsilon;

            bool overlap2 =
                body.min.*side2 < obstacle.max.*side2 - epsilon &&
                body.max.*side2 > obstacle.min.*side2 + epsilon;

            if (!overlap1 || !overlap2)
                continue;

            // Déplacement dans le sens positif.
            if (delta > 0.0f &&
                body.max.*axis <= obstacle.min.*axis + epsilon) {

                float gap = std::max(
                    0.0f,
                    obstacle.min.*axis - body.max.*axis
                );

                if (gap <= result.distance) {
                    result.distance = gap;
                    result.blocked = true;
                }
            }

            // Déplacement dans le sens négatif.
            else if (delta < 0.0f &&
                     body.min.*axis >= obstacle.max.*axis - epsilon) {

                float gap = std::min(
                    0.0f,
                    obstacle.max.*axis - body.min.*axis
                );

                if (gap >= result.distance) {
                    result.distance = gap;
                    result.blocked = true;
                }
            }
        }

        return result;
    }
}