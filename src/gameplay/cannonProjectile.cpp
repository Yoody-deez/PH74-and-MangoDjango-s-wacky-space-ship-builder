#include "cannonProjectile.h"

CannonProjectile::CannonProjectile(float px, float py, float pz, float pvx, float pvy, float pvz)
    : Projectile(px, py, pz, pvx, pvy, pvz, 0.35f, 5.0f) {}

bool CannonProjectile::isEnemy() const {
    return true;
}

void CannonProjectile::applyMotion(float dt, float gravity) {
		(void)dt;
		(void)gravity;
}