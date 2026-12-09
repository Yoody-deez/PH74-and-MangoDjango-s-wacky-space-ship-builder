#pragma once
#include <cmath>
#include <algorithm>
#include <vector>
#include "../graphics/mesh.h"

class Camera {
private:
    float posX, posY, posZ;
    float yaw, pitch;
    
    float sensitivity;
    float walkSpeed;
    float runSpeed;

    float viewMatrix[16];
    bool isDirty;

    void identity(float* m) {
        for (int i = 0; i < 16; i++) m[i] = 0.0f;
        m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
    }

    void computeViewMatrix() {
        float pi = 3.14159265358979323846f;
        float radYaw = yaw * pi / 180.0f;
        float radPitch = pitch * pi / 180.0f;

        float fx = std::cos(radPitch) * std::cos(radYaw);
        float fy = std::sin(radPitch);
        float fz = std::cos(radPitch) * std::sin(radYaw);

        float len = std::sqrt(fx*fx + fy*fy + fz*fz);
        fx /= len; fy /= len; fz /= len;

        float ux = 0.0f, uy = 1.0f, uz = 0.0f;

        float rx = fy * uz - fz * uy;
        float ry = fz * ux - fx * uz;
        float rz = fx * uy - fy * ux;
        float rLen = std::sqrt(rx*rx + ry*ry + rz*rz);
        rx /= rLen; ry /= rLen; rz /= rLen;

        ux = ry * fz - rz * fy;
        uy = rz * fx - rx * fz;
        uz = rx * fy - ry * fx;

        viewMatrix[0]  = rx; viewMatrix[4]  = ry; viewMatrix[8]  = rz; viewMatrix[12] = -(rx * posX + ry * posY + rz * posZ);
        viewMatrix[1]  = ux; viewMatrix[5]  = uy; viewMatrix[9]  = uz; viewMatrix[13] = -(ux * posX + uy * posY + uz * posZ);
        viewMatrix[2]  = -fx;viewMatrix[6]  = -fy;viewMatrix[10] = -fz;viewMatrix[14] = -(-fx * posX - fy * posY - fz * posZ);
        viewMatrix[3]  = 0.0f;viewMatrix[7] = 0.0f;viewMatrix[11] = 0.0f;viewMatrix[15] = 1.0f;

        isDirty = false;
    }

    bool getBarycentric(float px, float pz, float ax, float az, float bx, float bz, float cx, float cz, float& u, float& v, float& w) {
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

public:
    Camera(float startX, float startY, float startZ)
        : posX(startX), posY(startY), posZ(startZ), yaw(-90.0f), pitch(0.0f),
          sensitivity(0.1f), walkSpeed(5.0f), runSpeed(10.0f), isDirty(true) {
        identity(viewMatrix);
    }

    void processMouse(float xOffset, float yOffset) {
        yaw   += xOffset * sensitivity;
        pitch -= yOffset * sensitivity; 

        if (pitch >  89.0f) pitch =  89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        isDirty = true;
    }

    void move(char direction, float deltaTime, bool isRunning) {
        float currentSpeed = (isRunning ? runSpeed : walkSpeed) * deltaTime;
        float pi = 3.14159265358979323846f;
        float radYaw = yaw * pi / 180.0f;

        float frontX = std::cos(radYaw);
        float frontZ = std::sin(radYaw);
        float rightX = -std::sin(radYaw);
        float rightZ =  std::cos(radYaw);

        if (direction == 'W') { posX += frontX * currentSpeed; posZ += frontZ * currentSpeed; }
        if (direction == 'S') { posX -= frontX * currentSpeed; posZ -= frontZ * currentSpeed; }
        if (direction == 'A') { posX -= rightX * currentSpeed; posZ -= rightZ * currentSpeed; }
        if (direction == 'D') { posX += rightX * currentSpeed; posZ += rightZ * currentSpeed; }

        isDirty = true;
    }
		
    void applySphericalBounds(float centerX, float centerY, float centerZ, float maxRadius) {
        float dx = posX - centerX;
        float dy = posY - centerY;
        float dz = posZ - centerZ;
        float distSq = dx*dx + dy*dy + dz*dz;

        if (distSq > maxRadius * maxRadius) {
            float dist = std::sqrt(distSq);
            posX = centerX + (dx / dist) * maxRadius;
            posY = centerY + (dy / dist) * maxRadius;
            posZ = centerZ + (dz / dist) * maxRadius;
            isDirty = true;
        }
    }

    void snapToTerrain(const Mesh& terrainMesh) {
        const auto& vertices = terrainMesh.getVertices();
        bool found = false;
        float terrainY = posY;

        for (size_t i = 0; i + 2 < vertices.size(); i += 3) {
            const auto& A = vertices[i].position;
            const auto& B = vertices[i+1].position;
            const auto& C = vertices[i+2].position;

            float u, v, w;
            if (getBarycentric(posX, posZ, A[0], A[2], B[0], B[2], C[0], C[2], u, v, w)) {
                terrainY = u * A[1] + v * B[1] + w * C[1];
                found = true;
                break;
            }
        }

        if (found) {
            posY = terrainY + 2.0f;
            isDirty = true;
        }
    }

    const float* getViewMatrix() {
        if (isDirty) computeViewMatrix();
        return viewMatrix;
    }

    float getFrontX() const {
        const float pi = 3.14159265358979323846f;
        float radYaw = yaw * pi / 180.0f;
        float radPitch = pitch * pi / 180.0f;
        return std::cos(radPitch) * std::cos(radYaw);
    }

    float getFrontY() const {
        const float pi = 3.14159265358979323846f;
        float radPitch = pitch * pi / 180.0f;
        return std::sin(radPitch);
    }

    float getFrontZ() const {
        const float pi = 3.14159265358979323846f;
        float radYaw = yaw * pi / 180.0f;
        float radPitch = pitch * pi / 180.0f;
        return std::cos(radPitch) * std::sin(radYaw);
    }

    float getX() const { return posX; }
    float getY() const { return posY; }
    float getZ() const { return posZ; }
};