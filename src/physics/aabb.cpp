#include "aabb.h"


bool AABB::intersects(const AABB& other) const {
		return min.x < other.max.x &&
						max.x > other.min.x &&

						min.y < other.max.y &&
						max.y > other.min.y &&

						min.z < other.max.z &&
						max.z > other.min.z;
}

AABB AABB::fromCenterSize(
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
