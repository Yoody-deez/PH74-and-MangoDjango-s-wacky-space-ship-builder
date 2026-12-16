#pragma once
#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>
#include <iostream>

#include "../system/scene.h"
#include "../system/sceneManager.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"
#include "../ui/label.h"
#include "../core/matrix4x4.h"
#include "../core/configManager.h"
#include "../../build/shaders/shader.h"
#include "../../build/shaders/shaderProgram.h"
#include "../gameplay/camera.h"
#include "../gameplay/joueur.h"
#include "../gameplay/platform.h"
#include "../gameplay/projectile.h"
#include "../gameplay/playerProjectile.h"
#include "../gameplay/cannonProjectile.h"
#include "../gameplay/cannon.h"
#include "../gameplay/target.h"
#include "../gameplay/endPlatform.h"

using namespace std;

class GameScene : public Scene {
private:
    SDL_Window* m_sdlWin;
    ShaderProgram* shader2D;
    ShaderProgram shader3D;
    Shader vs3D;
    Shader fs3D;

    Player player;
    Camera camera;
    vector<Platform> platforms;
    vector<AABB> colliders;

    bool isRunning;
    bool sprintWasDown;
    bool jumpWasDown;
    Mesh groundMesh;
    Texture groundTexture;
    Mesh skyDomeMesh;
    Texture skyTexture;
    Mesh cubeMesh;

    Texture redTexture;
    Texture yellowTexture;
    Texture blueTexture;
    Texture purpleTexture;

    Mesh projectileMesh;
    Mesh cannonMesh;
    Mesh targetMesh;

    Texture blackTexture;
    EndPlatform endPlatform;

    vector<unique_ptr<Projectile>> projectiles;
    vector<Cannon> cannons;
    vector<Target> targets;

    float gravity;
    float fireCooldown;

    Label lblHp;
    Label lblAmmo;
    Label lblCrosshair;
    Label lblFps;

    int hp;
    int ammo;
    float fpsTimer;
    int frameCount;

    void identity(float* m);

    void translation(float* m, float x, float y, float z);

    void scale(float* m, float sx, float sy, float sz);

    void rotationY(float* m, float angleRad);

    void multiply(const float* a, const float* b, float* result);

    void perspective(float* m, float fovDegrees, float aspect, float nearPlane, float farPlane);

    void initParcourt();
public:
    GameScene(SDL_Window* sdlWin, ShaderProgram* uiShader, Font* gameFont);

    void load() override;

    void unload() override;

    void firePlayerShot();

    void onMouseClick(bool leftDown);

    void update(float dt) override;

    void onMouseMove(float xrel, float yrel);

    void render() override;
};