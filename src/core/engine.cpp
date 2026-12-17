#include "engine.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <glad/gl.h>

#include "../system/sceneManager.h"
#include "../system/event.h"
#include "../scenes/gameScene.h"
#include "matrix4x4.h"
#include "../../build/shaders/shaderProgram.h"

Engine::Engine() : isRunning(false) {}

Engine::~Engine() {
	stop();
}

Engine& Engine::getInstance() {
	static Engine instance;
	return instance;
}

void Engine::init(const std::string& configPath) {
	std::cout << "Initialisation du moteur..." << std::endl;
		
	settings.load(configPath);

	isRunning = true;
}

void Engine::run(SDL_Window* sdlWin, ShaderProgram& shaderProgram, int logicalWidth, int logicalHeight) {
    if (!sdlWin || logicalWidth <= 0 || logicalHeight <= 0) {
        std::cerr << "Parametres de la boucle principale invalides." << std::endl;
        stop();
        return;
    }

    auto& sceneMgr = SceneManager::getInstance();
    isRunning = true;
    Uint64 lastTime = SDL_GetTicks();
    SDL_Event sdlEvent{};

    // L'interface conserve ses dimensions logiques, meme en plein ecran.
    const Matrix4x4 orthoProj = Matrix4x4::ortho(
        0.0f, static_cast<float>(logicalWidth),
        0.0f, static_cast<float>(logicalHeight), -1.0f, 1.0f
    );
    const int projLoc = shaderProgram.getUniformLocation("uProjection");

    while (isRunning) {
        // 1. Calcul du temps ecoule depuis la frame precedente.
        const Uint64 currentTime = SDL_GetTicks();
        const float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        int winWidth = 0, winHeight = 0;
        const bool validSize = SDL_GetWindowSize(sdlWin, &winWidth, &winHeight) && winWidth > 0 && winHeight > 0;
        const float scaleX = validSize ? static_cast<float>(logicalWidth) / winWidth : 1.0f;
        const float scaleY = validSize ? static_cast<float>(logicalHeight) / winHeight : 1.0f;

        // 2. Gestion des evenements SDL et transmission a la scene active.
        while (isRunning && SDL_PollEvent(&sdlEvent)) {
            if (sdlEvent.type == SDL_EVENT_QUIT) {
                stop();
                break;
            }

            if (!validSize) continue;

            Event e{};
            switch (sdlEvent.type) {
                case SDL_EVENT_MOUSE_MOTION:
                    if (auto* gs = dynamic_cast<GameScene*>(sceneMgr.getCurrentScene())) {
                        gs->onMouseMove(sdlEvent.motion.xrel, sdlEvent.motion.yrel);
                    }
                    e.type = Event::Type::MOUSE_MOVE;
                    e.mousePos = Vector2(sdlEvent.motion.x * scaleX,
                                         sdlEvent.motion.y * scaleY);
                    break;

                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    if (auto* gs = dynamic_cast<GameScene*>(sceneMgr.getCurrentScene())) {
                        gs->onMouseClick(sdlEvent.button.button == SDL_BUTTON_LEFT);
                    }
                    e.type = Event::Type::MOUSE_CLICK;
                    e.button = (sdlEvent.button.button == SDL_BUTTON_LEFT) ? 1 : -1;
                    e.mousePos = Vector2(sdlEvent.button.x * scaleX, sdlEvent.button.y * scaleY);
                    break;

                case SDL_EVENT_MOUSE_BUTTON_UP:
                    e.type = Event::Type::MOUSE_CLICK;
                    e.button = -1;
                    e.mousePos = Vector2(sdlEvent.button.x * scaleX, sdlEvent.button.y * scaleY);
                    break;

                default:
                    // Ne pas transmettre un Event sans type pris en charge.
                    continue;
            }

            if (auto* scene = sceneMgr.getCurrentScene()) {
                scene->getEventManager().notify(e);
            }
        }

        if (!isRunning) break;

        // Restaurer le programme 2D avant de modifier son uniforme.
        shaderProgram.use();
        if (projLoc != -1) {
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, orthoProj);
        }

        // 3. Mise a jour de la scene active.
        sceneMgr.update(deltaTime);
        if (!isRunning) break;

        // 4. Rendu et presentation de la frame.
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        sceneMgr.render();
        SDL_GL_SwapWindow(sdlWin);
    }
}

void Engine::stop() {
	if (isRunning) {
		std::cout << "Arrêt du moteur en cours..." << std::endl;
		isRunning = false;
	}
}

// Récupérer les paramètres
Settings& Engine::getSettings() {
		return settings;
}

void Engine::saveSettings(const std::string& configPath) {
	settings.save(configPath);
	std::cout << "Paramètres sauvegardés dans : " << configPath << std::endl;
}

bool Engine::getIsRunning() const { return isRunning; }