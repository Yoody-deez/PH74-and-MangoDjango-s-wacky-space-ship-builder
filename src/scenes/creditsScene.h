#pragma once
#include "../system/scene.h"
#include "../ui/imageControl.h"
#include "../ui/label.h"
#include "../ui/button.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"

using namespace std;

/**
 * @brief Affiche les crédits du jeu et permet de revenir au menu principal.
 */
class CreditsScene : public Scene {
private:
    ImageControl bg;
    Texture* backTex;

    Label titleLabel;
    Label creditsLine1;
    Label creditsLine2;
    Label creditsLine3;
    Button btnBack;
    Label btnBackLabel;

public:

    /**
     * @brief Initialise le fond, les textes des crédits et le bouton de retour.
     * @param bgTexture Pointeur vers la texture de fond de l'écran des crédits.
     * @param gameFont Pointeur vers la police des crédits et du libellé du bouton.
     */
    CreditsScene(Texture* bgTexture, Font* gameFont);

    /**
     * @brief Détruit la scène des crédits et ses éléments d'interface.
     */
    ~CreditsScene() override;

    /**
     * @brief Actualise les textes dans la langue active et inscrit le bouton de retour auprès du gestionnaire d'événements.
     */
    void load() override;

    /**
     * @brief Désinscrit le bouton de retour du gestionnaire d'événements à la fermeture de la scène.
     */
    void unload() override;

    /**
     * @brief Fournit le point d'entrée de mise à jour par image des crédits. L'action de retour est traitée par le gestionnaire d'événements.
     * @param dt Temps écoulé depuis l'image précédente, en secondes.
     */
    void update(float dt) override;

    /**
     * @brief Dessine le fond, le titre, les lignes de crédits et le bouton de retour.
     */
    void render() override;
};