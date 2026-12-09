#pragma once
#include "projectile.h"

class playerProjectile : public projectile {
public:
    playerProjectile(float px, float py, float pz, float pvx, float pvy, float pvz)
        : projectile(px, py, pz, pvx, pvy, pvz, 0.3f, 4.0f) {}

    bool isEnemy() const override { return false; }

protected:
    void applyMotion(float dt, float gravity) override {
        vy -= gravity * dt;
    }
};