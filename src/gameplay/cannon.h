#pragma once
#include <glad/gl.h>
#include <memory>
#include <cmath>
#include "cannonProjectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

class cannon {
public:
    float x = 0.0f, y = 1.5f, z = 0.0f;
    float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f;
    float fireInterval = 1.5f;
    float cooldown = 0.0f;
    float projectileSpeed = 25.0f;

    cannon(float cx, float cy, float cz, float dx = 0.0f, float dy = 0.0f, float dz = -1.0f, float interval = 1.5f)
        : x(cx), y(cy), z(cz), dirX(dx), dirY(dy), dirZ(dz), fireInterval(interval) {}

    void update(float dt) {
        if (cooldown > 0.0f) {
            cooldown -= dt;
        }
    }

    bool canFire() const {
        return cooldown <= 0.0f;
    }

    std::unique_ptr<projectile> fire() {
        cooldown = fireInterval;
        return std::make_unique<cannonProjectile>(
            x + dirX * 1.0f,
            y + dirY * 1.0f,
            z + dirZ * 1.0f,
            dirX * projectileSpeed,
            dirY * projectileSpeed,
            dirZ * projectileSpeed
        );
    }

    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, texture& tex, Mesh& mesh, const float* modelMatrix) const {
        shader.use();
        if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
        if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
        if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

        tex.bind();
        mesh.draw();
        tex.unbind();
    }
};