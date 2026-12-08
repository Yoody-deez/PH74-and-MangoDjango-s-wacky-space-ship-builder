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

class mainScene : public scene {
private:
    imageControl bg;
    
    label titleLabel;
    label btnStartLabel;
    label btnSettingsLabel;
    label btnCreditsLabel;
    label btnQuitLabel;

    button btnStart;
    button btnSettings;
    button btnCredits;
    button btnQuit;

public:
    mainScene(texture* bgTexture, font* gameFont) 
        : scene("MainScene"),
        bg(bgTexture, true),
        titleLabel(LocalisationManager::getInstance().getTranslation("Main_Title"), gameFont, Vector2(100.0f, 450.0f)),
        btnStartLabel(LocalisationManager::getInstance().getTranslation("Main_PlayButton"), gameFont, Vector2(100.0f, 300.0f)),
        btnSettingsLabel(LocalisationManager::getInstance().getTranslation("Main_SettingsButton"), gameFont, Vector2(100.0f, 240.0f)),
        btnCreditsLabel(LocalisationManager::getInstance().getTranslation("Main_CreditsButton"), gameFont, Vector2(100.0f, 180.0f)),
        btnQuitLabel(LocalisationManager::getInstance().getTranslation("Main_QuitButton"), gameFont, Vector2(100.0f, 120.0f)),

        btnStart(nullptr, Vector2(100.0f, 300.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            std::cout << "Action: Démarrer le jeu" << std::endl;
            sceneManager::getInstance().switchTo("GameScene");
        }),
        btnSettings(nullptr, Vector2(100.0f, 240.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            std::cout << "Action: Ouvrir les paramètres" << std::endl;
            sceneManager::getInstance().switchTo("SettingsScene");
        }),
        btnCredits(nullptr, Vector2(100.0f, 180.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            std::cout << "Action: Afficher les crédits" << std::endl;
            sceneManager::getInstance().switchTo("CreditsScene");
        }),
        btnQuit(nullptr, Vector2(100.0f, 120.0f), Vector2(200.0f, 50.0f), Vector2(0.0f, 0.0f), Vector2(0.2f, 0.2f), Vector2(0.4f, 0.4f), [this]() {
            std::cout << "Action: Quitter l'application" << std::endl;
            Engine::getInstance().stop();
            SDL_Event quitEvent;
            quitEvent.type = SDL_EVENT_QUIT;
            SDL_PushEvent(&quitEvent);
        })
    {
        bg.setPosition({0.0f, 0.0f});
        bg.setSize({800.0f, 600.0f});
    }

    ~mainScene() override {}

    void updateTexts() {
        titleLabel.setText(LocalisationManager::getInstance().getTranslation("Main_Title"));
        btnStartLabel.setText(LocalisationManager::getInstance().getTranslation("Main_PlayButton"));
        btnSettingsLabel.setText(LocalisationManager::getInstance().getTranslation("Main_SettingsButton"));
        btnCreditsLabel.setText(LocalisationManager::getInstance().getTranslation("Main_CreditsButton"));
        btnQuitLabel.setText(LocalisationManager::getInstance().getTranslation("Main_QuitButton"));
    }

    void load() override {
        std::cout << "Chargement de la scène : " << title << std::endl;
        updateTexts();
        eventManager.attach(&btnStart);
        eventManager.attach(&btnSettings);
        eventManager.attach(&btnCredits);
        eventManager.attach(&btnQuit);
    }

    void unload() override {
        std::cout << "Déchargement de la scène : " << title << std::endl;
        eventManager.detach(&btnStart);
        eventManager.detach(&btnSettings);
        eventManager.detach(&btnCredits);
        eventManager.detach(&btnQuit);
    }

    void update(float dt) override {}

    void render() override {
        matrix4x4 orthoMatrix = matrix4x4::ortho(0.0f, 800.0f, 0.0f, 600.0f, -1.0f, 1.0f);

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