#include "endPlatform.h"

EndPlatform::EndPlatform(const Vector3& pos, const Vector3& sz)
		: position(pos), size(sz) {
			unlocked = false;
		}

void EndPlatform::setUnlocked(bool value) {
		unlocked = value;
}

bool EndPlatform::isUnlocked() const {
		return unlocked;
}

Vector3 EndPlatform::getPosition() const {
		return position;
}

Vector3 EndPlatform::getSize() const {
		return size;
}

AABB EndPlatform::getCollider() const {
		return AABB::fromCenterSize(position, size);
}

bool EndPlatform::playerSteppedOn(const AABB& playerBox) const {
		if (!unlocked) return false;

		AABB box = getCollider();
		bool overlapX = playerBox.max.x >= box.min.x && playerBox.min.x <= box.max.x;
		bool overlapZ = playerBox.max.z >= box.min.z && playerBox.min.z <= box.max.z;
		bool overlapY = playerBox.min.y <= (box.max.y + 0.15f) && playerBox.max.y >= box.min.y;

		return overlapX && overlapY && overlapZ;
}

void EndPlatform::draw(
		ShaderProgram& shader,
		GLint modelLoc,
		GLint colorLoc,
		GLint useTexLoc,
		Texture* blackTex,
		Mesh& mesh,
		const float* modelMatrix
) const {
		if (!unlocked) return;

		shader.use();
		if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

		if (blackTex != nullptr) {
				if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
				if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
				blackTex->bind();
				mesh.draw();
				blackTex->unbind();
		} else {
				if (useTexLoc != -1) glUniform1i(useTexLoc, 0);
				if (colorLoc != -1) glUniform3f(colorLoc, 0.05f, 0.05f, 0.06f);
				mesh.draw();
				if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
				if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
		}
}