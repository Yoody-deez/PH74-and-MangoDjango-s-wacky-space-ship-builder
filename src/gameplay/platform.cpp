#include "platform.h"

Platform::Platform(
    const Vector3& position,
    const Vector3& size
) : position(position), size(size) {}

AABB Platform::getCollider() const {
    return AABB::fromCenterSize(position, size);
}

Vector3 Platform::getPosition() const {
    return position;
}

Vector3 Platform::getSize() const {
    return size;
}