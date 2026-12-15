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
    Mesh cubeMesh;

    texture redTexture;
    texture yellowTexture;
    texture blueTexture;
    texture purpleTexture;

    Mesh projectileMesh;
    Mesh cannonMesh;
    Mesh targetMesh;

    texture blackTexture;
    EndPlatform endPlatform;

    std::vector<std::unique_ptr<projectile>> projectiles;
    std::vector<cannon> cannons;
    std::vector<target> targets;

    float gravity = 20.0f;
    float fireCooldown = 0.0f;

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

    void rotationY(float* m, float angleRad) {
        identity(m);
        float c = std::cos(angleRad);
        float s = std::sin(angleRad);
        m[0]  = c;  m[2]  = s;
        m[8]  = -s; m[10] = c;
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

    void initParcourt(){
        cannons.clear();
        targets.clear();
        projectiles.clear();

        // Position initiale du joueur et de la caméra
        player.setPosition(0.0f, 1.0f, 10.0f);
        camera.setPosition(0.0f, 3.0f, 10.0f);
        
        //Plateformes
        platforms.emplace_back(
            Vector3(0.0f, 0.5f, 4.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(0.0f, 2.5f, -2.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(-4.0f, 4.5f, -10.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(4.0f, 6.5f, -18.0f),
            Vector3(2.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(0.0f, 7.5f, -28.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(12.0f, 8.0f, -32.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(20.0f, 10.0f, -32.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(30.0f, 12.0f, -32.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(40.0f, 14.0f, -40.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(50.0f, 16.0f, -30.0f),
            Vector3(3.0f, 1.0f, 3.0f)
        );

        platforms.emplace_back(
            Vector3(45.0f, 16.5f, -20.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(35.0f, 17.0f, -20.0f),
            Vector3(3.5f, 1.0f, 3.5f)
        );

        platforms.emplace_back(
            Vector3(25.0f, 19.0f, -13.0f),
            Vector3(3.0f, 1.0f, 3.0f)
        );

        platforms.emplace_back(
            Vector3(15.0f, 20.0f, -25.0f),
            Vector3(2.0f, 1.0f, 3.0f)
        );

        platforms.emplace_back(
            Vector3(5.0f, 20.5f, -13.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(-5.0f, 22.0f, -13.0f),
            Vector3(4.0f, 1.0f, 4.0f)
        );

        platforms.emplace_back(
            Vector3(-15.0f, 23.0f, -18.0f),
            Vector3(3.0f, 1.0f, 3.0f)
        );

        platforms.emplace_back(
            Vector3(-13.0f, 22.0f, -30.0f),
            Vector3(2.5f, 1.0f, 2.5f)
        );

        platforms.emplace_back(
            Vector3(-20.0f, 21.0f, -40.0f),
            Vector3(2.0f, 1.0f, 2.0f)
        );

        platforms.emplace_back(
            Vector3(-13.3f, 22.0f, -45.5f),
            Vector3(1.0f, 1.0f, 1.0f)
        );

        // Cibles (id, x, y, z, radius, halfThickness)
        targets.emplace_back("Cible_1", -4.0f, 2.5f, -8.0f, 2.0f, 0.8f);
        targets.emplace_back("Cible_2", 70.0f, 16.0f, -30.0f, 2.0f, 0.8f);
        targets.emplace_back("Cible_3", -30.3f, 22.0f, -25.5f, 1.0f, 0.8f);
        targets.emplace_back("Cible_4", -5.0f, 22.0f, 15.0f, 0.7f, 0.8f);
        targets.emplace_back("Cible_5", 40.0f, 35.5f, -25.0f, 0.7f, 0.8f);

        // Cannons (x, y, z), direction (dirX, dirY, dirZ), fireRate
        cannons.emplace_back(20.0f, 11.0f, -20.0f, 0.0f, 0.0f, -2.0f, 1.0f);
        cannons.emplace_back(20.0f, 19.0f, -20.0f, 0.5f, 0.0f, 0.0f, 2.0f);
        cannons.emplace_back(-15.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 2.0f);
        cannons.emplace_back(-13.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 2.5f);
        cannons.emplace_back(-17.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 3.0f);

        endPlatform.setUnlocked(false);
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
          redTexture("assets/textures/red.png"),
          yellowTexture("assets/textures/yellow.png"),
          blueTexture("assets/textures/blue.png"),
          purpleTexture("assets/textures/purple.png"),
          projectileMesh("assets/models/projectile_sphere.obj"),
          cannonMesh("assets/models/cannon_prism.obj"),
          targetMesh("assets/models/cible.obj"),
          cubeMesh("assets/models/cube.obj"),
          blackTexture("assets/textures/black.png"),
          endPlatform(Vector3(-15.0f, 23.0f, -60.0f), Vector3(5.0f, 0.5f, 5.0f)),
          lblHp("PV: 100", gameFont, Vector2(20.0f, 20.0f)),
          lblAmmo("MUNITIONS: INF", gameFont, Vector2(20.0f, 55.0f)),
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

        initParcourt();

        for (const Platform& platform : platforms) {
            colliders.push_back(platform.getCollider());
        }
    }

    void load() override {
        SDL_SetWindowRelativeMouseMode(m_sdlWin, true);
        initParcourt();
    }

    void unload() override {
        SDL_SetWindowRelativeMouseMode(m_sdlWin, false);
    }

    void firePlayerShot() {
        if (fireCooldown > 0.0f) return;
        fireCooldown = 0.15f;

        float dirX = camera.getFrontX();
        float dirY = camera.getFrontY();
        float dirZ = camera.getFrontZ();

        float len = std::sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
        if (len > 0.0001f) {
            dirX /= len;
            dirY /= len;
            dirZ /= len;
        } else {
            dirX = 0.0f;
            dirY = 0.0f;
            dirZ = -1.0f;
        }

        float speed = 45.0f;
        projectiles.push_back(std::make_unique<playerProjectile>(
            camera.getX() + dirX * 1.2f,
            camera.getY() + dirY * 1.2f - 0.15f,
            camera.getZ() + dirZ * 1.2f,
            dirX * speed,
            dirY * speed + 2.0f,
            dirZ * speed
        ));
    }

    void onMouseClick(bool leftDown) {
        if (leftDown) {
            firePlayerShot();
        }
    }

    void update(float dt) override {
        frameCount++;
        fpsTimer += dt;
        if (fpsTimer >= 0.5f) {
            int fps = static_cast<int>(frameCount / fpsTimer);
            lblFps.setText("FPS: " + std::to_string(fps));
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        if (fireCooldown > 0.0f) {
            fireCooldown -= dt;
        }
        
        const bool* keystate = SDL_GetKeyboardState(nullptr);

        if (keystate[SDL_SCANCODE_ESCAPE]) {
            sceneManager::getInstance().switchTo("MainScene");
            return;
        }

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

        player.setMovementInput(
            forward, strafe, isRunning, camera.getYaw()
        );

        bool jumpDown = keystate[SDL_SCANCODE_SPACE];

        if (jumpDown && !jumpWasDown){
            player.jump();
        }
 
        jumpWasDown = jumpDown;

        player.update(dt, colliders);

        Vector3 eyes = player.getEyePosition();

        camera.setPosition(eyes.x, eyes.y, eyes.z);

        for (auto& c : cannons) {
            c.update(dt);
            if (c.canFire()) {
                projectiles.push_back(c.fire());
            }
        }

        for (auto& p : projectiles) {
            if (!p || !p->alive) continue;

            float prevX = p->x;
            float prevY = p->y;
            float prevZ = p->z;

            p->update(dt, gravity);
            if (!p->alive) continue;

            if (p->isEnemy()) {
                float playerCenterX = player.getPosition().x;
                float playerCenterY = player.getPosition().y + 1.1f;
                float playerCenterZ = player.getPosition().z;

                float dx = p->x - playerCenterX;
                float dy = p->y - playerCenterY;
                float dz = p->z - playerCenterZ;
                float distSq = dx * dx + dy * dy + dz * dz;
                float hitRadius = p->radius + 1.1f;

                if (distSq <= hitRadius * hitRadius) {
                    p->alive = false;
                    hp = std::max(0, hp - 10);
                    lblHp.setText("PV: " + std::to_string(hp));
                    std::cout << "[JOUEUR] Touche par un canon ! PV restants : " << hp << std::endl;

                    if (hp <= 0) {
                        hp = 100;
                        lblHp.setText("PV: " + std::to_string(hp));
                        sceneManager::getInstance().switchTo("MainScene");
                        return;
                    }
                }
            } else {
                for (auto& t : targets) {
                    if (t.checkHit(*p, prevX, prevY, prevZ)) {
                        p->alive = false;
                        break;
                    }
                }
            }
        }

        projectiles.erase(
            std::remove_if(projectiles.begin(), projectiles.end(),
                [](const std::unique_ptr<projectile>& p) { return !p || !p->alive; }),
            projectiles.end()
        );

        bool allTargetsHit = !targets.empty() && std::all_of(
            targets.begin(), targets.end(),
            [](const target& t) { return t.hit; }
        );
        if (allTargetsHit && !endPlatform.isUnlocked()) {
            endPlatform.setUnlocked(true);
            std::cout << "[FIN] Toutes les cibles sont touchees ! La plateforme noire est apparue." << std::endl;
        }

        if (endPlatform.playerSteppedOn(player.getCollider())) {
            hp = 100;
            lblHp.setText("PV: " + std::to_string(hp));
            sceneManager::getInstance().switchTo("MainScene");
            return;
        }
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

        GLint modelLoc = shader3D.getUniformLocation("uModel");
        GLint colorLoc = shader3D.getUniformLocation("uColor");
        GLint useTexLoc = shader3D.getUniformLocation("uUseTexture");

        glDepthMask(GL_FALSE);
        glDisable(GL_CULL_FACE);
        if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
        if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
        float skyTrans[16], skyScale[16], skyModel[16];
        translation(skyTrans, camera.getX(), camera.getY(), camera.getZ());
        scale(skyScale, 300.0f, 300.0f, 300.0f);
        multiply(skyTrans, skyScale, skyModel);
        if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, skyModel);
        skyTexture.bind();
        skyDomeMesh.draw();

        glDepthMask(GL_TRUE);
        glDisable(GL_CULL_FACE);
        if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
        if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
        float groundModel[16];
        identity(groundModel);
        if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, groundModel);
        groundTexture.bind();
        groundMesh.draw();
        groundTexture.unbind();

        if (useTexLoc != -1) glUniform1i(useTexLoc, 0);
        if (colorLoc != -1) glUniform3f(colorLoc, 0.61f, 0.25f, 0.96f);
        for (const auto& plat : platforms) {
            Vector3 pos = plat.getPosition();
            Vector3 sz = plat.getSize();
            float pTrans[16], pScale[16], pModel[16];
            translation(pTrans, pos.x, pos.y, pos.z);
            scale(pScale, sz.x, sz.y, sz.z);
            multiply(pTrans, pScale, pModel);
            if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, pModel);
            cubeMesh.draw();
        }
        if (useTexLoc != -1) glUniform1i(useTexLoc, 1);
        if (colorLoc != -1) glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);

        for (const auto& c : cannons) {
            float cTrans[16], cRot[16], cScale[16], temp[16], cModel[16];
            translation(cTrans, c.x, c.y, c.z);
            rotationY(cRot, std::atan2(c.dirX, c.dirZ));
            scale(cScale, 1.0f, 1.0f, 1.0f);
            multiply(cTrans, cRot, temp);
            multiply(temp, cScale, cModel);
            c.draw(shader3D, modelLoc, colorLoc, useTexLoc, redTexture, cannonMesh, cModel);
        }

        for (const auto& t : targets) {
            float tTrans[16], tScale[16], tModel[16];
            translation(tTrans, t.x, t.y, t.z);
            scale(tScale, 1.0f, 1.0f, 1.0f);
            multiply(tTrans, tScale, tModel);
            t.draw(shader3D, modelLoc, colorLoc, useTexLoc, yellowTexture, targetMesh, tModel);
        }

        for (const auto& p : projectiles) {
            if (!p || !p->alive) continue;
            float pTrans[16], pScale[16], pModel[16];
            translation(pTrans, p->x, p->y, p->z);
            scale(pScale, p->radius * 2.0f, p->radius * 2.0f, p->radius * 2.0f);
            multiply(pTrans, pScale, pModel);
            texture& pTex = p->isEnemy() ? redTexture : blueTexture;
            p->draw(shader3D, modelLoc, colorLoc, useTexLoc, pTex, projectileMesh, pModel);
        }

        if (endPlatform.isUnlocked()) {
            Vector3 ePos = endPlatform.getPosition();
            Vector3 eSz = endPlatform.getSize();
            float eTrans[16], eScale[16], eModel[16];
            translation(eTrans, ePos.x, ePos.y, ePos.z);
            scale(eScale, eSz.x, eSz.y, eSz.z);
            multiply(eTrans, eScale, eModel);
            endPlatform.draw(shader3D, modelLoc, colorLoc, useTexLoc, &blackTexture, cubeMesh, eModel);
        }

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