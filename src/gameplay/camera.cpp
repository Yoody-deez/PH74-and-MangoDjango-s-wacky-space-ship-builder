#include "camera.h"
#include <cmath>
#include <algorithm>
#include <vector>
#include "../graphics/mesh.h"


void Camera::identity(float* m) {
		for (int i = 0; i < 16; i++) m[i] = 0.0f;
		m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
}

void Camera::computeViewMatrix() {
		float pi = 3.14159265358979323846f;
		float radYaw = yaw * pi / 180.0f;
		float radPitch = pitch * pi / 180.0f;

		float fx = cos(radPitch) * cos(radYaw);
		float fy = sin(radPitch);
		float fz = cos(radPitch) * sin(radYaw);

		float len = sqrt(fx*fx + fy*fy + fz*fz);
		fx /= len; fy /= len; fz /= len;

		float ux = 0.0f, uy = 1.0f, uz = 0.0f;

		float rx = fy * uz - fz * uy;
		float ry = fz * ux - fx * uz;
		float rz = fx * uy - fy * ux;
		float rLen = sqrt(rx*rx + ry*ry + rz*rz);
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

bool Camera::getBarycentric(float px, float pz, float ax, float az, float bx, float bz, float cx, float cz, float& u, float& v, float& w) {
		float v0x = bx - ax, v0z = bz - az;
		float v1x = cx - ax, v1z = cz - az;
		float v2x = px - ax, v2z = pz - az;
		float d00 = v0x * v0x + v0z * v0z;
		float d01 = v0x * v1x + v0z * v1z;
		float d11 = v1x * v1x + v1z * v1z;
		float d20 = v2x * v0x + v2z * v0z;
		float d21 = v2x * v1x + v2z * v1z;
		float denom = d00 * d11 - d01 * d01;
		if (abs(denom) < 1e-6f) return false;
		v = (d11 * d20 - d01 * d21) / denom;
		w = (d00 * d21 - d01 * d20) / denom;
		u = 1.0f - v - w;
		return (u >= 0.0f && u <= 1.0f) && (v >= 0.0f && v <= 1.0f) && (w >= 0.0f && w <= 1.0f);
}

Camera::Camera(float startX, float startY, float startZ)
		: posX(startX), posY(startY), posZ(startZ), yaw(-90.0f), pitch(0.0f),
			sensitivity(0.1f), isDirty(true) {
		identity(viewMatrix);
}

void Camera::processMouse(float xOffset, float yOffset) {
		yaw   += xOffset * sensitivity;
		pitch -= yOffset * sensitivity; 

		if (pitch >  89.0f) pitch =  89.0f;
		if (pitch < -89.0f) pitch = -89.0f;

		isDirty = true;
}

void Camera::setPosition(float x, float y, float z) {
		if (posX == x && posY == y && posZ == z)
				return;

		posX = x;
		posY = y;
		posZ = z;

		isDirty = true;
}

float Camera::getYaw() const {
		return yaw;
}

const float* Camera::getViewMatrix() {
		if (isDirty) computeViewMatrix();
		return viewMatrix;
}

float Camera::getFrontX() const {
		const float pi = 3.14159265358979323846f;
		float radYaw = yaw * pi / 180.0f;
		float radPitch = pitch * pi / 180.0f;
		return cos(radPitch) * cos(radYaw);
}

float Camera::getFrontY() const {
		const float pi = 3.14159265358979323846f;
		float radPitch = pitch * pi / 180.0f;
		return sin(radPitch);
}

float Camera::getFrontZ() const {
		const float pi = 3.14159265358979323846f;
		float radYaw = yaw * pi / 180.0f;
		float radPitch = pitch * pi / 180.0f;
		return cos(radPitch) * sin(radYaw);
}

float Camera::getX() const { return posX; }
float Camera::getY() const { return posY; }
float Camera::getZ() const { return posZ; }