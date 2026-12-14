#pragma once
#include "../physics/collision.h"
#include "../core/vector3.h"
#include "../physics/aabb.h"
#include <vector>
#include <cmath>

class Player {
private:
    Vector3 position;
    Vector3 horizontalVelocity;

    float walkSpeed = 5.0f;
    float runSpeed = 10.0f;

    float verticalSpeed = 0.0f;
    float jumpSpeed = 7.0f;
    float gravity = 9.81f;

    float eyeHeight = 2.0f;
    float width = 0.8f;
    float height = 2.2f;

    bool grounded = false;

public:
    Player(float x, float y, float z);

    void setMovementInput(
        float forward,
        float strafe,
        bool isRunning,
        float yaw
    );

    void jump();

    void update(
        float deltaTime,
        const std::vector<AABB>& colliders
    );
    void setPosition(float x, float y, float z);

    AABB getCollider() const;

    Vector3 getPosition() const;
    Vector3 getEyePosition() const;

    bool isGrounded() const;
};