#include "collision.h"
#include <algorithm>
#include <cmath>

namespace Collision {

    AxisMovement clipAxis(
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

            bool overlap1 =
                body.min.*side1 < obstacle.max.*side1 - epsilon &&
                body.max.*side1 > obstacle.min.*side1 + epsilon;

            bool overlap2 =
                body.min.*side2 < obstacle.max.*side2 - epsilon &&
                body.max.*side2 > obstacle.min.*side2 + epsilon;

            if (!overlap1 || !overlap2)
                continue;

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
    ) {
        // Vecteur représentant le déplacement.
        Vector3 segment(
            end.x - start.x,
            end.y - start.y,
            end.z - start.z
        );

        float segmentLengthSq =
            segment.x * segment.x +
            segment.y * segment.y +
            segment.z * segment.z;

        // Projection du centre sur le segment.
        float t = 0.0f;

        if (segmentLengthSq > 1e-6f) {
            t = (
                (cylinderCenter.x - start.x) * segment.x +
                (cylinderCenter.y - start.y) * segment.y +
                (cylinderCenter.z - start.z) * segment.z
            ) / segmentLengthSq;

            t = std::clamp(t, 0.0f, 1.0f);
        }

        // Point le plus proche du centre.
        Vector3 closest(
            start.x + t * segment.x,
            start.y + t * segment.y,
            start.z + t * segment.z
        );

        // Vérification des contraintes géométriques.
        Vector3 offset(
            closest.x - cylinderCenter.x,
            closest.y - cylinderCenter.y,
            closest.z - cylinderCenter.z
        );

        float radialDistSq =
            (offset.*side1) * (offset.*side1) +
            (offset.*side2) * (offset.*side2);

        float hitRadius = cylinderRadius + projectileRadius;

        bool withinRadius =
            radialDistSq <= hitRadius * hitRadius;

        bool withinHeight =
            std::abs(offset.*axis) <=
            cylinderHalfHeight + projectileRadius;

        return withinRadius && withinHeight;
    }
}