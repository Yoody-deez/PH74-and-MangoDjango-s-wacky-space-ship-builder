#pragma once
#include <cmath>
#include "../graphics/mesh.h"

class Player
{
private:
	float walkSpeed;
	float runSpeed;
	float verticalSpeed;
	float posX, posY, posZ;
	bool grounded;
	bool isDirty;
public:
	Player(/* args */);
	~Player();
	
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

	void move(char direction, float deltaTime, bool isRunning, float yaw) {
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
};