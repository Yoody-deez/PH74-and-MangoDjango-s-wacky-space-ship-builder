#pragma once
#include "projectile.h"

class CannonProjectile : public Projectile {
public:
    CannonProjectile(float px, float py, float pz, float pvx, float pvy, float pvz);

    bool isEnemy() const override;

protected:
    void applyMotion(float dt, float gravity) override;
};