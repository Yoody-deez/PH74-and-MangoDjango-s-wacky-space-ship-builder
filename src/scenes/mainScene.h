#pragma once
#include <iostream>
#include "../system/scene.h"
#include "../system/sceneManager.h"
#include "../ui/imageControl.h"
#include "../ui/label.h"
#include "../ui/button.h"
#include "../core/engine.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"
#include "../core/matrix4x4.h"
#include "../settings/localisationManager.h"

using namespace std;

class MainScene : public Scene {
private:
    ImageControl bg;
    
    Label titleLabel;
    Label btnStartLabel;
    Label btnSettingsLabel;
    Label btnCreditsLabel;
    Label btnQuitLabel;

    Button btnStart;
    Button btnSettings;
    Button btnCredits;
    Button btnQuit;

public:
    MainScene(Texture* bgTexture, Font* gameFont) 
        : Scene("MainScene"),
        bg(bgTexture, true),
        titleLabel(LocalisationManager::getInstance().getTranslation("Main_Title"), gameFont, Vector2(100.0f, 450.0f)),
        btnStartLabel(LocalisationManager::getInstance().getTranslation("Main_PlayButton"), gameFont, Vector2(100.0f, 300.0f)),
        btnSettingsLabel(LocalisationManager::getInstance().getTranslation("Main_SettingsButton"), gameFont, Vector2(100.0f, 240.0f)),
        btnCreditsLabel(LocalisationManager::getInstance().getTranslation("Main_CreditsButton"), gameFont, Vector2(100.0f, 180.0f)),
        btnQuitLabel(LocalisationManager::getInstance().getTranslation("Main_QuitButton"), gameFont, Vector2(100.0f, 120.0f)),

        btnStart(nullptr, Vector2(100.0f, 300.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            cout << "Action: Démarrer le jeu" << endl;
            SceneManager::getInstance().switchTo("GameScene");
        }),
        btnSettings(nullptr, Vector2(100.0f, 240.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            cout << "Action: Ouvrir les paramètres" << endl;
            SceneManager::getInstance().switchTo("SettingsScene");
        }),
        btnCredits(nullptr, Vector2(100.0f, 180.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            cout << "Action: Afficher les crédits" << endl;
            SceneManager::getInstance().switchTo("CreditsScene");
        }),
        btnQuit(nullptr, Vector2(100.0f, 120.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            cout << "Action: Quitter l'application" << endl;
            Engine::getInstance().stop();
            SDL_Event quitEvent;
            quitEvent.type = SDL_EVENT_QUIT;
            SDL_PushEvent(&quitEvent);
        })
    {
        bg.setPosition({0.0f, 0.0f});
        bg.setSize({800.0f, 600.0f});
    }

    ~MainScene() override {}

    void updateTexts() {
        titleLabel.setText(LocalisationManager::getInstance().getTranslation("Main_Title"));
        btnStartLabel.setText(LocalisationManager::getInstance().getTranslation("Main_PlayButton"));
        btnSettingsLabel.setText(LocalisationManager::getInstance().getTranslation("Main_SettingsButton"));
        btnCreditsLabel.setText(LocalisationManager::getInstance().getTranslation("Main_CreditsButton"));
        btnQuitLabel.setText(LocalisationManager::getInstance().getTranslation("Main_QuitButton"));
    }

    void load() override {
        cout << "Chargement de la scène : " << title << endl;
        updateTexts();
        eventManager.attach(&btnStart);
        eventManager.attach(&btnSettings);
        eventManager.attach(&btnCredits);
        eventManager.attach(&btnQuit);
    }

    void unload() override {
        cout << "Déchargement de la scène : " << title << endl;
        eventManager.detach(&btnStart);
        eventManager.detach(&btnSettings);
        eventManager.detach(&btnCredits);
        eventManager.detach(&btnQuit);
    }

    void update(float dt) override {}

    void render() override {
        Matrix4x4 orthoMatrix = Matrix4x4::ortho(0.0f, 800.0f, 0.0f, 600.0f, -1.0f, 1.0f);

        GLint currentShader = 0;
        glGetIntegerv(GL_CURRENT_PROGRAM, &currentShader);
        if (currentShader != 0) {
            glUniformMatrix4fv(glGetUniformLocation(currentShader, "uProjection"), 1, GL_FALSE, orthoMatrix);
        }

        bg.render();
        titleLabel.render();
        
        btnStart.render();
        btnStartLabel.render(); 

        btnSettings.render();
        btnSettingsLabel.render();

        btnCredits.render();
        btnCreditsLabel.render();

        btnQuit.render();
        btnQuitLabel.render();
    }
};