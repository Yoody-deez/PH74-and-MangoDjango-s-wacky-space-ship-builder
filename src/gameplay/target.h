#pragma once
#include <glad/gl.h>
#include <string>
#include <iostream>
#include <cmath>
#include <algorithm>
#include "projectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

class target {
public:
    std::string id;
    float x = 0.0f, y = 1.0f, z = 0.0f;
    float radius = 2.0f;
    float halfThickness = 0.8f;
    int hits = 0;
    bool hit = false;

    /**
     * @brief Construct a new target object
     * 
     * @param targetId  ID
     * @param tx Position X
     * @param ty Position Y
     * @param tz Position Z
     * @param r Radius
     * @param thickness Thickness
     */
    target(const std::string& targetId, float tx, float ty, float tz, float r = 2.0f, float thickness = 0.8f)
        : id(targetId), x(tx), y(ty), z(tz), radius(r), halfThickness(thickness) {}

    bool checkHit(const projectile& p, float prevX, float prevY, float prevZ) {
        if (!p.alive || p.isEnemy()) {
            return false;
        }

        float segX = p.x - prevX;
        float segY = p.y - prevY;
        float segZ = p.z - prevZ;
        float segLenSq = segX * segX + segY * segY + segZ * segZ;

        float t = 0.0f;
        if (segLenSq > 1e-6f) {
            t = ((x - prevX) * segX + (y - prevY) * segY + (z - prevZ) * segZ) / segLenSq;
            t = std::clamp(t, 0.0f, 1.0f);
        }

        float closestX = prevX + t * segX;
        float closestY = prevY + t * segY;
        float closestZ = prevZ + t * segZ;

        float dx = closestX - x;
        float dy = closestY - y;
        float dz = closestZ - z;

        float horizDistSq = dx * dx + dz * dz;
        float hitRadius = radius + p.radius;
        bool withinRadius = horizDistSq <= (hitRadius * hitRadius);
        bool withinHeight = std::fabs(dy) <= (halfThickness + p.radius);

        if (withinRadius && withinHeight) {
            hits++;
            hit = true;
            std::cout << "[CIBLE] Touchee ! (" << id << ") - Total impacts : " << hits << std::endl;
            return true;
        }

        return false;
    }

    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, texture& tex, Mesh& mesh, const float* modelMatrix) const {
        shader.use();
        if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, modelMatrix);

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
};