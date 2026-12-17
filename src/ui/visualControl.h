#pragma once
#include "../system/event.h"
#include "../core/vector2.h"

/**
 * @brief Classe de base des contrôles visuels. Elle conserve leur position et leurs dimensions et définit les points d'entrée du rendu et des événements.
 */
class VisualControl : public EventObserver {
protected:
    Vector2 position;
    Vector2 size;

public:
    /**
     * @brief Permet de détruire un contrôle dérivé à partir d'un pointeur vers VisualControl.
     */
    virtual ~VisualControl();

    /**
     * @brief Dessine le contrôle dans l'interface selon son type.
     */
    virtual void render() = 0;

    /**
     * @brief Enregistre la position du contrôle.
     * @param pos Coordonnées X et Y dans le repère de l'interface.
     */
    virtual void setPosition(Vector2 pos);

    /**
     * @brief Enregistre les dimensions du contrôle.
     * @param s Largeur et hauteur dans les unités logiques de l'interface.
     */
    virtual void setSize(Vector2 s);
    
    /**
     * @brief Fournit un comportement par défaut sans action à la réception d'un événement.
     * @param e Événement transmis au contrôle.
     */
    void onEvent(Event e) override;
};