#include "playerProjectile.h"

PlayerProjectile::PlayerProjectile(float px, float py, float pz, float pvx, float pvy, float pvz)
		: Projectile(px, py, pz, pvx, pvy, pvz, 0.3f, 4.0f) {}

bool PlayerProjectile::isEnemy() const { return false; }

void PlayerProjectile::applyMotion(float dt, float gravity) {
		vy -= gravity * dt;
}