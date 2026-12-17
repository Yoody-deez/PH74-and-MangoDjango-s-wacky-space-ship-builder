#pragma once
#include <SDL3/SDL.h>

using namespace std;

/**
 * @brief Gère la création et la libération du contexte OpenGL de l'application et charge les fonctions OpenGL avec GLAD.
 */
class ContextGL {
private:
    SDL_GLContext m_context = nullptr;

    /**
     * @brief Initialise le gestionnaire avec un identifiant de contexte nul.
     */
    ContextGL() = default;

public:
    /**
     * @brief Libère le contexte OpenGL lors de la destruction du gestionnaire.
     */
    ~ContextGL();

    /**
     * @brief Interdit de créer un gestionnaire de contexte par copie.
     */
    ContextGL(const ContextGL&) = delete;

    /**
     * @brief Interdit l'affectation par copie du gestionnaire de contexte.
     */
    ContextGL& operator=(const ContextGL&) = delete;

    /**
     * @brief Donne accès à l'instance unique du gestionnaire de contexte.
     * @return Référence à cette instance.
     */
    static ContextGL& getInstance();

    /**
     * @brief Crée un contexte OpenGL pour la fenêtre donnée, puis charge les fonctions OpenGL avec GLAD.
     * @param masterWindow Pointeur vers la fenêtre SDL utilisée pour créer le contexte.
     * @return true si la création du contexte et le chargement de GLAD réussissent, false sinon.
     * @note Si GLAD échoue après la création du contexte, shutdown() permet de libérer ce contexte.
     */
    bool init(SDL_Window* masterWindow);

    /**
     * @brief Détruit le contexte OpenGL s'il existe et remet son identifiant à nullptr.
     */
    void shutdown();

    /**
     * @brief Donne accès au contexte OpenGL enregistré.
     * @return L'identifiant du contexte SDL, ou nullptr en l'absence de contexte.
     */
    SDL_GLContext getGLContext() const;
};