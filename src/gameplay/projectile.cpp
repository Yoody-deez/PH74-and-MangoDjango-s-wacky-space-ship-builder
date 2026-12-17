#include "projectile.h"

Projectile::Projectile(float px, float py, float pz, float pvx, float pvy, float pvz, float r, float l)
		: x(px), y(py), z(pz), vx(pvx), vy(pvy), vz(pvz), radius(r), life(l) {
				alive = true;
		}

Projectile::~Projectile() = default;

void Projectile::update(float dt, float gravity) {
		if (!alive) return;

		life -= dt;
		if (life <= 0.0f) {
				alive = false;
				return;
		}

		applyMotion(dt, gravity);

		x += vx * dt;
		y += vy * dt;
		z += vz * dt;

		if (y <= radius) {
				alive = false;
		}
}

Vector3 Projectile::getPosition() const {
    return Vector3(x, y, z);
}

void Projectile::draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const {
		if (!alive) return;
		shader.use();
		if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
		if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
		if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

		tex.bind();
		mesh.draw();
		tex.unbind();
}