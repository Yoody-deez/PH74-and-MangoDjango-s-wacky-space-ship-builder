#pragma once
#include <glad/gl.h>
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

class projectile {
public:
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float vx = 0.0f, vy = 0.0f, vz = 0.0f;
    float radius = 0.3f;
    float life = 4.0f;
    bool alive = true;

    projectile(float px, float py, float pz, float pvx, float pvy, float pvz, float r = 0.3f, float l = 4.0f)
        : x(px), y(py), z(pz), vx(pvx), vy(pvy), vz(pvz), radius(r), life(l) {}

    virtual ~projectile() = default;
    virtual bool isEnemy() const = 0;

    virtual void update(float dt, float gravity) {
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

    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, texture& tex, Mesh& mesh, const float* modelMatrix) const {
        if (!alive) return;
        shader.use();
        if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
        if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
        if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

        tex.bind();
        mesh.draw();
        tex.unbind();
    }

protected:
    virtual void applyMotion(float dt, float gravity) = 0;
};