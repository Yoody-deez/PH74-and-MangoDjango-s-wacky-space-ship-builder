#include "target.h"
#include "../physics/collision.h"
#include <iostream>


Target::Target(const string& targetId, float tx, float ty, float tz, float r, float thickness)
		: id(targetId), x(tx), y(ty), z(tz), radius(r), halfThickness(thickness) {
			hits = 0;
			hit = false;
		}

bool Target::checkHit(const Projectile& p, const Vector3& previousPosition) {
    if (!p.alive || p.isEnemy()) {
        return false;
    }

    if (!Collision::segmentHitsCylinderApprox(previousPosition, p.getPosition(), p.radius, Vector3(x, y, z), radius, halfThickness, &Vector3::x, &Vector3::y, &Vector3::z)) {
        return false;
    }

    hits++;
    hit = true;

    cout << "[CIBLE] Touchee ! (" << id << ") - Total impacts : " << hits << endl;

    return true;
}

void Target::draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const {
		shader.use();
		if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

		// Dessine la cible avec une couleur différente si elle a été touchée
		if (hit) {
				if (useTexLoc != -1) glUniform1i(useTexLoc, 0);
				if (colorLoc != -1) glUniform3f(colorLoc, 0.20f, 0.55f, 1.0f);
				mesh.draw();
				if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
				if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
		} else {
				if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
				if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
				tex.bind();
				mesh.draw();
				tex.unbind();
		}
}