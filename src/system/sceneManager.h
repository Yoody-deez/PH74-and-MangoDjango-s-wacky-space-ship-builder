#pragma once
#include <string>
#include <unordered_map>
#include "Scene.h"

using namespace std;

/**
 * @brief Gère les scènes enregistrées, les transitions entre elles et la mise à jour et le rendu de la scène active.
 */
class SceneManager {
private:
    unordered_map<string, Scene*> scenes;
    Scene* currentScene;

    /**
     * @brief Initialise le gestionnaire avec une liste de scènes vide et une scène active nulle.
     */
    SceneManager();

public:

    /**
     * @brief Donne accès à l'instance unique du gestionnaire de scènes.
     * @return Référence à cette instance.
     */
    static SceneManager& getInstance();

    /**
     * @brief Interdit de créer un gestionnaire de scènes par copie.
     */
    SceneManager(const SceneManager&) = delete;

    /**
     * @brief Interdit l'affectation par copie du gestionnaire de scènes.
     */
    SceneManager& operator=(const SceneManager&) = delete;

    /**
     * @brief Détruit toutes les scènes encore enregistrées dans le gestionnaire.
     */
    ~SceneManager();

    /**
     * @brief Enregistre une scène si le titre est libre et que le pointeur est non nul.
     * @param title Titre sous lequel enregistrer la scène.
     * @param scene Pointeur vers la scène. Le gestionnaire en prend la responsabilité si elle est enregistrée.
     */
    void addScene(const string& title, Scene* scene);

    /**
     * @brief Retire et détruit la scène désignée. Si elle est active, appelle unload avant de la détruire.
     * @param title Titre sous lequel la scène à retirer est enregistrée.
     */
    void removeScene(const string& title);

    /**
     * @brief Si le titre est enregistré, désactive la scène courante puis charge la scène demandée.
     * @param title Titre sous lequel la scène à activer est enregistrée.
     * @note Un titre inconnu déclenche un message d'erreur.
     */
    void switchTo(const string& title);

    /**
     * @brief Transmet la mise à jour à la scène active, si elle existe.
     * @param dt Temps écoulé depuis l'image précédente, en secondes.
     */
    void update(float dt);

    /**
     * @brief Demande à la scène active de se dessiner, si elle existe.
     */
    void render();

    /**
     * @brief Donne accès à la scène active.
     * @return Pointeur vers la scène active, ou nullptr si aucune scène n'est active.
     */
    Scene* getCurrentScene() const;
};