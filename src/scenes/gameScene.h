#pragma once
#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <cmath>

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

class gameScene : public scene {
private:
    SDL_Window* m_sdlWin;
    ShaderProgram* shader2D;
    ShaderProgram shader3D;
    Shader vs3D;
    Shader fs3D;

    Player player;
    Camera camera;
    std::vector<Platform> platforms;
    std::vector<AABB> colliders;

    bool isRunning = false;
    bool sprintWasDown = false;
    bool jumpWasDown = false;
    Mesh groundMesh;
    texture groundTexture;
    Mesh skyDomeMesh;
    texture skyTexture;

    label lblHp;
    label lblAmmo;
    label lblCrosshair;
    label lblFps;

    int hp = 100;
    int ammo = 20;
    float fpsTimer = 0.0f;
    int frameCount = 0;

    void identity(float* m) {
        for (int i = 0; i < 16; i++) m[i] = 0.0f;
        m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
    }

    void translation(float* m, float x, float y, float z) {
        identity(m);
        m[12] = x; m[13] = y; m[14] = z;
    }

    void scale(float* m, float sx, float sy, float sz) {
        identity(m);
        m[0] = sx; m[5] = sy; m[10] = sz;
    }

    void multiply(const float* a, const float* b, float* result) {
        float temp[16];
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                temp[col * 4 + row] =
                    a[0 * 4 + row] * b[col * 4 + 0] +
                    a[1 * 4 + row] * b[col * 4 + 1] +
                    a[2 * 4 + row] * b[col * 4 + 2] +
                    a[3 * 4 + row] * b[col * 4 + 3];
            }
        }
        for (int i = 0; i < 16; i++) result[i] = temp[i];
    }

    void perspective(float* m, float fovDegrees, float aspect, float nearPlane, float farPlane) {
        for (int i = 0; i < 16; i++) m[i] = 0.0f;
        const float pi = 3.14159265358979323846f;
        float fovRad = fovDegrees * pi / 180.0f;
        float f = 1.0f / std::tan(fovRad / 2.0f);
        m[0]  = f / aspect;
        m[5]  = f;
        m[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
        m[11] = -1.0f;
        m[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
    }

public:
    gameScene(SDL_Window* sdlWin, ShaderProgram* uiShader, font* gameFont)
        : scene("GameScene"),
          m_sdlWin(sdlWin),
          shader2D(uiShader),
          vs3D("shaders/vertex3d.vs", GL_VERTEX_SHADER),
          fs3D("shaders/fragment3d.fs", GL_FRAGMENT_SHADER),
          player(0.0f, 1.0f, 10.0f),
          camera(0.0f, 3.0f, 10.0f),
          groundMesh(Mesh::makeQuad(250.0f, 125.0f)), 
          groundTexture("assets/textures/grass.png", false, true),
          skyDomeMesh("assets/models/demisphere.obj"),
          skyTexture("assets/textures/Skyboxes/skybox-day.png"),
          lblHp("PV: 100", gameFont, Vector2(20.0f, 20.0f)),
          lblAmmo("MUNITIONS: 20", gameFont, Vector2(20.0f, 55.0f)),
          lblCrosshair("+", gameFont, Vector2(392.0f, 290.0f)),
          lblFps("FPS: 0", gameFont, Vector2(650.0f, 550.0f))
    {
        if (vs3D.compile() && fs3D.compile()) {
            shader3D.attach(&vs3D);
            shader3D.attach(&fs3D);
            shader3D.link();
        }

        colliders.push_back({
            Vector3(-250.0f, -1.0f, -250.0f),
            Vector3( 250.0f,  0.0f,  250.0f)
        });

        // Création de plateformes pour le joueur.
        platforms.emplace_back(
            Vector3(0.0f, 0.5f, 4.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(0.0f, 1.5f, -2.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(0.0f, 2.5f, -8.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        for (const Platform& platform : platforms) {
            colliders.push_back(platform.getCollider());
        }
    }

    void load() override {
        SDL_SetWindowRelativeMouseMode(m_sdlWin, true);
    }

    void unload() override {
        SDL_SetWindowRelativeMouseMode(m_sdlWin, false);
    }

    void update(float dt) override {
        const bool* keystate = SDL_GetKeyboardState(nullptr);

        if (keystate[SDL_SCANCODE_ESCAPE]) {
            sceneManager::getInstance().switchTo("MainScene");
            return;
        }

        // 1. Toggle sprint
        bool sprintDown = keystate[SDL_SCANCODE_LSHIFT] || keystate[SDL_SCANCODE_RSHIFT];
        if (sprintDown && !sprintWasDown) {
            isRunning = !isRunning;
        }
        sprintWasDown = sprintDown;

        float forward = 0.0f;
        float strafe = 0.0f;

        if (keystate[SDL_SCANCODE_W]) forward += 1.0f;
        if (keystate[SDL_SCANCODE_S]) forward -= 1.0f;
        if (keystate[SDL_SCANCODE_D]) strafe += 1.0f;
        if (keystate[SDL_SCANCODE_A]) strafe -= 1.0f;

        // 2. Déplacement horizontal.
        player.setMovementInput(
            forward, strafe, isRunning, camera.getYaw()
        );

        // 3. Demande de saut.
        bool jumpDown = keystate[SDL_SCANCODE_SPACE];

        if (jumpDown && !jumpWasDown){
            player.jump();
        }
 
        jumpWasDown = jumpDown;

        // 4. Gravité et collisions.
        player.update(dt, colliders);

        // 5. Synchronisation de la caméra.
        Vector3 eyes = player.getEyePosition();

        camera.setPosition(eyes.x, eyes.y, eyes.z);
    }

    void onMouseMove(float xrel, float yrel) {
        camera.processMouse(xrel, yrel);
    }

    void render() override {
        int w, h;
        SDL_GetWindowSizeInPixels(m_sdlWin, &w, &h);
        if (w <= 0 || h <= 0) return;

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);

        float proj[16];
        float aspect = static_cast<float>(w) / static_cast<float>(h);
        float fov = ConfigManager::getInstance().getFov();
        perspective(proj, fov, aspect, 0.1f, 1000.0f);

        shader3D.use();
        glUniformMatrix4fv(shader3D.getUniformLocation("uView"), 1, GL_FALSE, camera.getViewMatrix());
        glUniformMatrix4fv(shader3D.getUniformLocation("uProjection"), 1, GL_FALSE, proj);

        glDepthMask(GL_FALSE);
        glDisable(GL_CULL_FACE);
        float skyTrans[16], skyScale[16], skyModel[16];
        translation(skyTrans, camera.getX(), camera.getY(), camera.getZ());
        scale(skyScale, 300.0f, 300.0f, 300.0f);
        multiply(skyTrans, skyScale, skyModel);
        glUniformMatrix4fv(shader3D.getUniformLocation("uModel"), 1, GL_FALSE, skyModel);
        skyTexture.bind();
        skyDomeMesh.draw();

        glDepthMask(GL_TRUE);
        glDisable(GL_CULL_FACE);
        float groundModel[16];
        identity(groundModel);
        glUniformMatrix4fv(shader3D.getUniformLocation("uModel"), 1, GL_FALSE, groundModel);
        groundTexture.bind();
        groundMesh.draw();

        glDisable(GL_DEPTH_TEST);
        shader2D->use();
        matrix4x4 orthoMatrix = matrix4x4::ortho(0.0f, 800.0f, 0.0f, 600.0f, -1.0f, 1.0f);
        glUniformMatrix4fv(shader2D->getUniformLocation("uProjection"), 1, GL_FALSE, orthoMatrix);

        lblHp.render();
        lblAmmo.render();
        lblCrosshair.render();
        lblFps.render();
    }
};