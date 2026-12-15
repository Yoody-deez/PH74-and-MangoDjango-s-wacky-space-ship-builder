#include "target.h"
#include <iostream>
#include <cmath>
#include <algorithm>


Target::Target(const std::string& targetId, float tx, float ty, float tz, float r = 2.0f, float thickness = 0.8f)
		: id(targetId), x(tx), y(ty), z(tz), radius(r), halfThickness(thickness) {
			hits = 0;
			hit = false;
		}

bool Target::checkHit(const Projectile& p, float prevX, float prevY, float prevZ) {
		// Vérifie si le projectile est vivant et s'il est un projectile du joueur. Les projectiles ennemis ne peuvent pas toucher les cibles.
		if (!p.alive || p.isEnemy()) {
				return false;
		}

		// Calcul de la projection du projectile sur le segment de mouvement
		float segX = p.x - prevX;
		float segY = p.y - prevY;
		float segZ = p.z - prevZ;
		float segLenSq = segX * segX + segY * segY + segZ * segZ;

		// Calcul du paramètre t pour trouver le point le plus proche sur le segment de mouvement
		float t = 0.0f;
		if (segLenSq > 1e-6f) {
				t = ((x - prevX) * segX + (y - prevY) * segY + (z - prevZ) * segZ) / segLenSq;
				t = std::clamp(t, 0.0f, 1.0f);
		}

		// Calcul du point le plus proche sur le segment de mouvement
		float closestX = prevX + t * segX;
		float closestY = prevY + t * segY;
		float closestZ = prevZ + t * segZ;

		// Calcul de la distance entre le point le plus proche et le centre de la cible
		float dx = closestX - x;
		float dy = closestY - y;
		float dz = closestZ - z;

		// Vérifie si le projectile est à l'intérieur du rayon de la cible et à l'intérieur de l'épaisseur verticale
		float horizDistSq = dx * dx + dz * dz;
		float hitRadius = radius + p.radius;
		bool withinRadius = horizDistSq <= (hitRadius * hitRadius);
		bool withinHeight = std::fabs(dy) <= (halfThickness + p.radius);

		// Si le projectile touche la cible, incrémente le compteur de hits et marque la cible comme touchée
		if (withinRadius && withinHeight) {
				hits++;
				hit = true;
				std::cout << "[CIBLE] Touchee ! (" << id << ") - Total impacts : " << hits << std::endl;
				return true;
		}

		return false;
}

void Target::draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, texture& tex, Mesh& mesh, const float* modelMatrix) const {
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