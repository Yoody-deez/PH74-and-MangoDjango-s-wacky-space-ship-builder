#pragma once
#include <string>
#include <SDL3/SDL.h>

using namespace std;

/**
 * @brief Représente une fenêtre SDL destinée au rendu OpenGL et gère sa durée de vie.
 */
class Window {
private:
    SDL_Window* m_sdlWindow = nullptr;
    string m_title;

public:

    /**
     * @brief Crée une fenêtre SDL carrée compatible avec OpenGL.
     * @param title Titre initial de la fenêtre.
     * @param x Coordonnée horizontale demandée à l'écran.
     * @param y Coordonnée verticale demandée à l'écran.
     * @param size Longueur du côté, utilisée comme largeur et comme hauteur.
     * @note La position demandée est appliquée si la création réussit et si x et y sont tous deux supérieurs ou égaux à zéro.
     */
    Window(const string& title, int x, int y, int size);

    /**
     * @brief Détruit la fenêtre SDL si elle a été créée.
     */
    ~Window();

    /**
     * @brief Donne accès à la fenêtre sous-jacente pour les appels SDL.
     * @return Pointeur emprunté vers la fenêtre SDL, ou nullptr si sa création a échoué.
     */
    SDL_Window* getSDLWindow() const;

    /**
     * @brief Mémorise le nouveau titre et met à jour celui de la fenêtre SDL si elle existe.
     * @param title Nouveau titre de la fenêtre.
     */
    void setTitle(const string& title);

    /**
     * @brief Demande à SDL de rendre le contexte OpenGL fourni courant pour cette fenêtre.
     * @param context Contexte OpenGL à associer à la fenêtre.
     */
    void makeCurrent(SDL_GLContext context);

    /**
     * @brief Demande l'échange des tampons OpenGL pour présenter l'image rendue dans la fenêtre.
     */
    void swapBuffers();
};