#pragma once

#include "../core/vector3.h"
#include "../physics/aabb.h"

class Platform {
private:
    Vector3 position;
    Vector3 size;

public:
    Platform(const Vector3& position, const Vector3& size);

    AABB getCollider() const;

    Vector3 getPosition() const;
    Vector3 getSize() const;
};