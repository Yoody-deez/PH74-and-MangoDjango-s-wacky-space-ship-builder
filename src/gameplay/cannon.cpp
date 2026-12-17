#include "cannon.h"
#include <memory>
#include "cannonProjectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

Cannon::Cannon(float cx, float cy, float cz, float dx, float dy, float dz, float interval, float cooldown)
: x(cx), y(cy), z(cz), dirX(dx), dirY(dy), dirZ(dz), fireInterval(interval) {
    projectileSpeed = 25.0f;
    this->cooldown = cooldown;
}

void Cannon::update(float dt) {
    if (cooldown > 0.0f) {
        cooldown -= dt;
    }
}

bool Cannon::canFire() const {
    return cooldown <= 0.0f;
}

unique_ptr<Projectile> Cannon::fire() {
    cooldown = fireInterval;
    return make_unique<CannonProjectile>(
        x + dirX * 1.0f,
        y + dirY * 1.0f,
        z + dirZ * 1.0f,
        dirX * projectileSpeed,
        dirY * projectileSpeed,
        dirZ * projectileSpeed
    );
}

void Cannon::draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const {
    shader.use();
    if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
    if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
    if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

    tex.bind();
    mesh.draw();
    tex.unbind();
}