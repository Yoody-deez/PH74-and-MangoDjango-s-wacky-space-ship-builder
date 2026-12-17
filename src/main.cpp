#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <iostream>
#include <filesystem>

#include "ContextGL.h"
#include "../build/shaders/shader.h"
#include "../build/shaders/shaderProgram.h"

#include "system/sceneManager.h"
#include "scenes/mainScene.h"
#include "scenes/settingsScene.h"
#include "scenes/creditsScene.h"
#include "scenes/gameScene.h"
#include "graphics/texture.h"
#include "graphics/font.h"
#include "core/engine.h"
#include "core/configManager.h"
#include "settings/settingsApplier.h"
#include "settings/localisationManager.h"

using namespace std;

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

int WinMain(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        cerr << "Erreur SDL_Init: " << SDL_GetError() << endl;
        return -1;
    }

    filesystem::path configPath = filesystem::path(__FILE__).parent_path() / "settings" / "settings.xml";

    if (ConfigManager::getInstance().loadFromFile(configPath.string())) {
        cout << "[CONFIG] Parametres charges depuis le fichier :" << endl;
    } else {
        cout << "[CONFIG] Utilisation des valeurs par defaut." << endl;
    }

    cout << "  - Langue Index : " << ConfigManager::getInstance().getLanguageIndex() << endl;
    cout << "  - Resolution Index : " << ConfigManager::getInstance().getResolutionIndex() << endl;
    cout << "  - Plein ecran : " << (ConfigManager::getInstance().isFullscreen() ? "Oui" : "Non") << endl;
    cout << "  - VSync : " << (ConfigManager::getInstance().isVsync() ? "Oui" : "Non") << endl;
    cout << "  - Sensibilite Souris : " << ConfigManager::getInstance().getMouseSensitivity() << endl;
    cout << "  - FOV : " << ConfigManager::getInstance().getFov() << endl;

    int langIdx = ConfigManager::getInstance().getLanguageIndex();
    string langCode = (langIdx == 1) ? "en" : "fr";
    LocalisationManager::getInstance().setLanguage(langCode);

    SDL_Window* sdlWin = SDL_CreateWindow("Moteur 3D - C++ / OpenGL", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
    if (!sdlWin) {
        SDL_Quit();
        return -1;
    }

    if (!ContextGL::getInstance().init(sdlWin)) {
        ContextGL::getInstance().shutdown();
        SDL_DestroyWindow(sdlWin);
        SDL_Quit();
        return -1;
    }

    SettingsApplier::applySettings(sdlWin);

    int exitCode = 0;

    // Les ressources OpenGL doivent etre detruites avant le contexte.
    {
        Shader vs("shaders/vertexShader.vs", GL_VERTEX_SHADER);
        Shader fs("shaders/fragmentShader.fs", GL_FRAGMENT_SHADER);

        const bool vertexCompiled = vs.compile();
        const bool fragmentCompiled = fs.compile();

        if (!vertexCompiled || !fragmentCompiled) {
            cerr << "Erreur de compilation des shaders !" << endl;
            exitCode = -1;
        } else {
            ShaderProgram shaderProgram;
            shaderProgram.attach(&vs);
            shaderProgram.attach(&fs);

            if (!shaderProgram.link()) {
                cerr << "Erreur de linkage du shader program !" << endl;
                exitCode = -1;
            } else {
                shaderProgram.use();

                // Ressources partagees dont main conserve la propriete.
                Font gameFont("assets/fonts/VCR_OSD_MONO_1.001.ttf");
                Texture bgTexture("assets/textures/Skyboxes/skybox-space.png");

                auto& sceneMgr = SceneManager::getInstance();
                sceneMgr.addScene("MainScene", new MainScene(&bgTexture, &gameFont));
                sceneMgr.addScene("SettingsScene", new SettingsScene(&bgTexture, &gameFont, sdlWin));
                sceneMgr.addScene("CreditsScene", new CreditsScene(&bgTexture, &gameFont));
                sceneMgr.addScene("GameScene", new GameScene(sdlWin, &shaderProgram, &gameFont));
                sceneMgr.switchTo("MainScene");

                // La boucle principale est desormais geree par Engine.
                Engine::getInstance().run(
                    sdlWin, shaderProgram, WINDOW_WIDTH, WINDOW_HEIGHT
                );

                // Detruire les scenes avant les ressources partagees.
                sceneMgr.removeScene("MainScene");
                sceneMgr.removeScene("SettingsScene");
                sceneMgr.removeScene("CreditsScene");
                sceneMgr.removeScene("GameScene");
            }
        }
    }

    ContextGL::getInstance().shutdown();
    SDL_DestroyWindow(sdlWin);
    SDL_Quit();
    return exitCode;
}
