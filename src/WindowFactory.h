#pragma once

#include "Window.h"
#include <memory>

using namespace std;

/**
 * @brief Regroupe la création des fenêtres SDL et le choix de leurs dimensions et positions initiales.
 */
class WindowFactory {
public:
    /**
     * @brief Contient les pointeurs propriétaires vers les fenêtres créées par la fabrique.
     */
    struct WindowSet {
        unique_ptr<Window> game; // Pointeur propriétaire vers l'objet représentant la fenêtre game. Code réutilisé.
    };

    /**
     * @brief Crée la fenêtre carrée « Wacky Spaceship Builder » avec un côté choisi au hasard entre 300 et 400 inclus et calcule sa position au centre de l'écran principal.
     * @return L'ensemble contenant l'objet Window créé. Son pointeur SDL est nul si la création de la fenêtre a échoué.
     */
    static WindowSet createWindows();
};