#pragma once
#include "../system/scene.h"
#include "../ui/imageControl.h"
#include "../ui/label.h"
#include "../ui/button.h"
#include "../ui/selector.h"
#include "../ui/checkbox.h"
#include "../ui/slider.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"
#include "../settings/settingsApplier.h"

using namespace std;

/**
 * @brief Affiche les réglages du jeu et permet d'appliquer et de sauvegarder les choix de langue, d'affichage, de sensibilité et de champ de vision.
 */
class SettingsScene : public Scene {
private:
    ImageControl bg;
    
    Label titleLabel;
    Label lblLanguage;
    Label lblResolution;
    Label lblFullscreen;
    Label lblVsync;
    Label lblMouseSens;
    Label lblFov;

    Label btnApplyLabel;
    Label btnBackLabel;
    
    Selector langSelector;
    Selector resSelector;
    Checkbox chkFullscreen;
    Checkbox chkVsync;
    Slider sliderMouseSens;
    Slider sliderFov;
    
    Button btnApply;
    Button btnBack;

    SDL_Window* m_sdlWin;

public:

    /**
     * @brief Initialise les contrôles de réglage et les boutons d'application et de retour.
     * @param bgTexture Pointeur vers la texture de fond de l'écran des paramètres.
     * @param gameFont Pointeur vers la police des textes et des contrôles.
     * @param sdlWin Pointeur vers la fenêtre SDL à laquelle appliquer les réglages d'affichage.
     */
    SettingsScene(Texture* bgTexture, Font* gameFont, SDL_Window* sdlWin);

    /**
     * @brief Détruit la scène des paramètres et ses éléments d'interface.
     */
    ~SettingsScene() override;

    /**
     * @brief Actualise les libellés et les options du sélecteur de langue dans la langue active.
     */
    void updateTexts();

    /**
     * @brief Actualise les textes et inscrit les contrôles auprès du gestionnaire d'événements à l'ouverture de la scène.
     */
    void load() override;

    /**
     * @brief Désinscrit les contrôles du gestionnaire d'événements à la fermeture de la scène.
     */
    void unload() override;

    /**
     * @brief Fournit le point d'entrée de mise à jour par image des paramètres. Les interactions sont traitées par le gestionnaire d'événements.
     * @param dt Temps écoulé depuis l'image précédente, en secondes.
     */
    void update(float dt) override;

    /**
     * @brief Dessine le fond, les textes et les contrôles dans une projection orthographique de 800 par 600 unités.
     */
    void render() override;
};