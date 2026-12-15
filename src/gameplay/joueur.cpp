#include "joueur.h"
#include "../physics/collision.h"

Player::Player(float x, float y, float z)
    : position(x, y, z) {
        walkSpeed = 5.0f;
        runSpeed = 10.0f;

        verticalSpeed = 0.0f;
        jumpSpeed = 7.0f;
        gravity = 9.81f;

        eyeHeight = 2.0f;
        width = 0.8f;
        height = 2.2f;

        grounded = false;
    }

Vector3 Player::getPosition() const {
    return position;
}

Vector3 Player::getEyePosition() const {
    return Vector3(
        position.x,
        position.y + eyeHeight,
        position.z
    );
}

bool Player::isGrounded() const {
    return grounded;
}

void Player::setMovementInput(
    float forward,
    float strafe,
    bool isRunning,
    float yaw
) {
    float length = sqrt(
        forward * forward + strafe * strafe
    );

    if (length > 1.0f) {
        forward /= length;
        strafe /= length;
    }

    constexpr float pi = 3.14159265358979323846f;
    float radYaw = yaw * pi / 180.0f;

    float frontX = cos(radYaw);
    float frontZ = sin(radYaw);

    float rightX = -frontZ;
    float rightZ = frontX;

    float speed = isRunning ? runSpeed : walkSpeed;

    horizontalVelocity.x =
        (frontX * forward + rightX * strafe) * speed;

    horizontalVelocity.z =
        (frontZ * forward + rightZ * strafe) * speed;
}

void Player::jump() {
    if (!grounded)
        return;

    verticalSpeed = jumpSpeed;
    grounded = false;
}

void Player::update(
    float deltaTime,
    const vector<AABB>& colliders
) {
    if (deltaTime <= 0.0f)
        return;

    // 1. Application de la gravité.
    verticalSpeed -= gravity * deltaTime;

    float dx = horizontalVelocity.x * deltaTime;
    float dz = horizontalVelocity.z * deltaTime;
    float dy = verticalSpeed * deltaTime;

    // 2. Déplacement sur X.
    auto movementX = Collision::clipAxis(
        getCollider(), colliders, dx,
        &Vector3::x, &Vector3::y, &Vector3::z
    );

    position.x += movementX.distance;

    // 3. Déplacement sur Z.
    auto movementZ = Collision::clipAxis(
        getCollider(), colliders, dz,
        &Vector3::z, &Vector3::x, &Vector3::y
    );

    position.z += movementZ.distance;

    // 4. Déplacement sur Y.
    auto movementY = Collision::clipAxis(
        getCollider(), colliders, dy,
        &Vector3::y, &Vector3::x, &Vector3::z
    );

    position.y += movementY.distance;

    // 5. Réaction à la collision verticale.
    grounded = false;

    if (movementY.blocked) {
        if (dy < 0.0f) {
            grounded = true;
        }

        verticalSpeed = 0.0f;
    }
}

void Player::setPosition(float x, float y, float z) {
    position.x = x;
    position.y = y;
    position.z = z;
}

AABB Player::getCollider() const {
    float halfWidth = width * 0.5f;

    return {
        Vector3(
            position.x - halfWidth,
            position.y,
            position.z - halfWidth
        ),
        Vector3(
            position.x + halfWidth,
            position.y + height,
            position.z + halfWidth
        )
    };
}