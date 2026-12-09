#pragma once
#include "projectile.h"

class cannonProjectile : public projectile {
public:
    cannonProjectile(float px, float py, float pz, float pvx, float pvy, float pvz)
        : projectile(px, py, pz, pvx, pvy, pvz, 0.35f, 5.0f) {}

    bool isEnemy() const override { return true; }

protected:
    void applyMotion(float dt, float gravity) override {
        (void)dt;
        (void)gravity;
    }
};