#pragma once
#include <string>
#include "EventManager.h"

using namespace std;

/**
 * @brief Classe de base des scènes du jeu. Elle conserve leur titre et leur gestionnaire d'événements, et définit les opérations de leur cycle de vie.
 */
class Scene {
protected:
    string title;
    EventManager eventManager;

public:
    /**
     * @brief Initialise le titre de la scène.
     * @param t Titre à associer à la scène.
     */
    Scene(const string& t);

    /**
     * @brief Permet de détruire une scène dérivée à partir d'un pointeur vers Scene.
     */
    virtual ~Scene();

    /**
     * @brief Prépare la scène lorsqu'elle devient active.
     */
    virtual void load() = 0;

    /**
     * @brief Met à jour l'état de la scène pour l'image courante.
     * @param dt Temps écoulé depuis l'image précédente, en secondes.
     */
    virtual void unload() = 0;

    /**
     * @brief Dessine la scène pour l'image courante.
     */
    virtual void update(float dt) = 0;

    /**
     * @brief Dessine la scène pour l'image courante.
     */
    virtual void render() = 0;
    
    /**
     * @brief Donne accès au gestionnaire d'événements de la scène.
     * @return Référence modifiable au gestionnaire d'événements.
     */
    EventManager& getEventManager();

    /**
     * @brief Renvoie le titre de la scène.
     * @return Une copie du titre.
     */
    string getTitle() const;
};