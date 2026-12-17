#pragma once
#include "../core/vector2.h"

/**
 * @brief Représente un événement de souris transmis aux observateurs de la scène.
 */
struct Event {
    enum class Type { MOUSE_CLICK, MOUSE_MOVE }; // Distingue un déplacement de souris d'un appui ou d'un relâchement de bouton.
    Type type; // Indique la catégorie de l'événement.
    Vector2 mousePos; // Position absolue du curseur dans le repère logique de l'interface, dont l'origine est en haut à gauche.
    int button; // Code utilisé par le moteur pour les événements de bouton. La valeur 1 correspond à un appui sur le bouton gauche. La valeur -1 correspond à un relâchement ou à un appui sur un autre bouton.
};

/**
 * @brief Définit l'interface des objets qui reçoivent les événements diffusés par un gestionnaire d'événements.
 */
class EventObserver {
public:
    /**
     * @brief Permet de détruire un observateur dérivé à partir d'un pointeur vers EventObserver.
     */
    virtual ~EventObserver() = default;

    /**
     * @brief Traite un événement reçu par l'observateur.
     * @param e Événement transmis par le gestionnaire.
     */
    virtual void onEvent(Event e) = 0;
};