#pragma once
#include <glad/gl.h>
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"
#include "../core/vector3.h"

class Projectile {
public:
    float x, y, z;
    float vx, vy, vz; // Vitesse du projectile sur les axes X, Y et Z
    float radius;
    float life;
    bool alive;

    Projectile(float px, float py, float pz, float pvx, float pvy, float pvz, float r = 0.3f, float l = 4.0f);

    virtual ~Projectile();
    virtual bool isEnemy() const = 0;

    virtual void update(float dt, float gravity);
    Vector3 getPosition() const;
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const;

protected:
    virtual void applyMotion(float dt, float gravity) = 0;
};