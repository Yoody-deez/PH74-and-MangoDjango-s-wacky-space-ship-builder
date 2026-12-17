#pragma once

#include "Window.h"
#include <vector>
#include <memory>

using namespace std;

/**
 * @brief Possède les fenêtres qui lui sont confiées, permet de choisir la fenêtre de rendu et coordonne la présentation des images.
 */
class WindowManager {
private:
    vector<unique_ptr<Window>> m_windows;

public:
    /**
     * @brief Ajoute une fenêtre à la fin de la liste des fenêtres gérées.
     * @param win Pointeur propriétaire non nul vers une fenêtre, transféré au gestionnaire.
     */
    void addWindow(unique_ptr<Window> win);

    /**
     * @brief Donne accès à une fenêtre selon son indice dans l'ordre d'ajout.
     * @param index Indice à partir de zéro, égal à 0 par défaut.
     * @return Pointeur emprunté vers la fenêtre, ou nullptr si l'indice est hors limites ou si l'entrée est vide.
     */
    Window* getWindow(size_t index = 0) const;

    /**
     * @brief Demande de rendre le contexte OpenGL géré par ContextGL courant pour la fenêtre choisie si l'indice est valide.
     * @param index Indice de la fenêtre dans l'ordre d'ajout, égal à 0 par défaut.
     */
    void makeCurrent(size_t index = 0);

    /**
     * @brief Demande l'échange des tampons OpenGL de chaque fenêtre gérée, dans l'ordre d'ajout.
     */
    void swapBuffersAll();
};