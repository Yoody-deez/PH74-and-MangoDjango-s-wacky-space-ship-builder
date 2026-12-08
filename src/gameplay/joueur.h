#pragma once
#include "../core/vector3.h"
#include "../graphics/mesh.h"

class Player {
private:
    Vector3 position;

    float walkSpeed = 5.0f;
    float runSpeed = 10.0f;

    float verticalSpeed = 0.0f;
    float jumpSpeed = 7.0f;
    float gravity = 9.81f;

    float eyeHeight = 2.0f;

    bool grounded = false;

    bool getBarycentric(
        float px, float pz,
        float ax, float az,
        float bx, float bz,
        float cx, float cz,
        float& u, float& v, float& w
    );

    void resolveGroundCollision(
        const Mesh& terrainMesh,
        float previousY
    );

public:
    Player(float x, float y, float z);

    void move(
        float forward,
        float strafe,
        float deltaTime,
        bool isRunning,
        float yaw
    );

    void jump();

    void update(float deltaTime, const Mesh& terrainMesh);

    Vector3 getPosition() const;
    Vector3 getEyePosition() const;

    bool isGrounded() const;
};