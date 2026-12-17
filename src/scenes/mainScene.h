#pragma once
#include "../system/scene.h"
#include "../ui/imageControl.h"
#include "../ui/label.h"
#include "../ui/button.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"

using namespace std;

/**
 * @brief Représente le menu principal, qui permet de lancer le jeu, d'ouvrir les paramètres, de consulter les crédits et de quitter l'application.
 */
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
    /**
     * @brief Initialise le fond, les textes et les actions des boutons du menu principal.
     * @param bgTexture Pointeur vers la texture de fond du menu.
     * @param gameFont Pointeur vers la police du titre et des libellés.
     */
    MainScene(Texture* bgTexture, Font* gameFont);

    /**
     * @brief Détruit la scène du menu principal et ses éléments d'interface.
     */
    ~MainScene() override;

    /**
     * @brief Actualise le titre et les libellés des boutons dans la langue active.
     */
    void updateTexts();

    /**
     * @brief Actualise les textes et inscrit les boutons auprès du gestionnaire d'événements à l'ouverture du menu.
     */
    void load() override;

    /**
     * @brief Désinscrit les boutons du gestionnaire d'événements à la fermeture du menu.
     */
    void unload() override;

    /**
     * @brief Fournit le point d'entrée de mise à jour par image du menu. Les interactions sont traitées par le gestionnaire d'événements.
     * @param dt Temps écoulé depuis l'image précédente, en secondes.
     */
    void update(float dt) override;

    /**
     * @brief Dessine le fond, le titre et les boutons dans une projection orthographique de 800 par 600 unités.
     */
    void render() override;
};