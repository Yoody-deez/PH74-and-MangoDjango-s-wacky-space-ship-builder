#pragma once
#include <SDL3/SDL.h>

/**
 * @brief Applique à la fenêtre SDL et au contexte OpenGL les réglages d'affichage lus dans ConfigManager.
 */
class SettingsApplier {
public:

    /**
     * @brief Règle la synchronisation verticale du contexte OpenGL courant et applique le mode plein écran ou fenêtré à la fenêtre.
     * @param sdlWin Pointeur vers la fenêtre SDL à configurer.
     * @note En mode fenêtré, la fenêtre est redimensionnée selon la résolution choisie et recentrée. Dans les deux modes, la zone de rendu OpenGL est ajustée aux dimensions de la fenêtre en pixels.
     */
    static void applySettings(SDL_Window* sdlWin);
};