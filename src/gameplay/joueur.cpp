#include "joueur.h"

Player::Player(float x, float y, float z)
    : position(x, y, z) {}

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

bool Player::getBarycentric(float px, float pz, float ax, float az, float bx, float bz, float cx, float cz, float& u, float& v, float& w) {
        float v0x = bx - ax, v0z = bz - az;
        float v1x = cx - ax, v1z = cz - az;
        float v2x = px - ax, v2z = pz - az;
        float d00 = v0x * v0x + v0z * v0z;
        float d01 = v0x * v1x + v0z * v1z;
        float d11 = v1x * v1x + v1z * v1z;
        float d20 = v2x * v0x + v2z * v0z;
        float d21 = v2x * v1x + v2z * v1z;
        float denom = d00 * d11 - d01 * d01;
        if (std::abs(denom) < 1e-6f) return false;
        v = (d11 * d20 - d01 * d21) / denom;
        w = (d00 * d21 - d01 * d20) / denom;
        u = 1.0f - v - w;
        return (u >= 0.0f && u <= 1.0f) && (v >= 0.0f && v <= 1.0f) && (w >= 0.0f && w <= 1.0f);
    }

void Player::move(
    float forward,
    float strafe,
    float deltaTime,
    bool isRunning,
    float yaw
	) {
    float length = std::sqrt(
        forward * forward + strafe * strafe
    );

    if (length > 1.0f) {
        forward /= length;
        strafe /= length;
    }

    constexpr float pi = 3.14159265358979323846f;
    float radYaw = yaw * pi / 180.0f;

    float frontX = std::cos(radYaw);
    float frontZ = std::sin(radYaw);

    float rightX = -frontZ;
    float rightZ = frontX;

    float speed = isRunning ? runSpeed : walkSpeed;

    position.x += (frontX * forward + rightX * strafe)
                  * speed * deltaTime;

    position.z += (frontZ * forward + rightZ * strafe)
                  * speed * deltaTime;
}

void Player::jump() {
    if (!grounded)
        return;

    verticalSpeed = jumpSpeed;
    grounded = false;
}

void Player::update(
    float deltaTime,
    const Mesh& terrainMesh
) {
    float previousY = position.y;

    verticalSpeed -= gravity * deltaTime;
    position.y += verticalSpeed * deltaTime;

    resolveGroundCollision(terrainMesh, previousY);
}

void Player::resolveGroundCollision(
    const Mesh& terrainMesh,
    float previousY
) {
    grounded = false;

    // Aucune collision avec le sol pendant la montée.
    if (verticalSpeed > 0.0f)
        return;

    const auto& vertices = terrainMesh.getVertices();

    bool found = false;
    float groundY = 0.0f;

    for (std::size_t i = 0; i + 2 < vertices.size(); i += 3) {
        const auto& A = vertices[i].position;
        const auto& B = vertices[i + 1].position;
        const auto& C = vertices[i + 2].position;

        float u, v, w;

        if (!getBarycentric(
                position.x, position.z,
                A[0], A[2],
                B[0], B[2],
                C[0], C[2],
                u, v, w
            ))
            continue;

        float terrainY = u * A[1]
                       + v * B[1]
                       + w * C[1];

        // Les pieds ont-ils traversé cette surface ?
        if (previousY >= terrainY &&
            position.y <= terrainY) {

            if (!found || terrainY > groundY) {
                groundY = terrainY;
                found = true;
            }
        }
    }

    if (found) {
        position.y = groundY;
        verticalSpeed = 0.0f;
        grounded = true;
    }
}