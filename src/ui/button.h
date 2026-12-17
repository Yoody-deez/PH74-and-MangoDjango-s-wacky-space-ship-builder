#pragma once
#include <functional>
#include "../system/event.h"
#include "../graphics/texture.h"
#include "visualControl.h"
#include "label.h"

using namespace std;

/**
 * @brief Représente un bouton cliquable qui peut afficher un libellé texturé et déclencher une action.
 */
class Button : public VisualControl {
private:
    Label titleLabel;
    Vector2 borderColor;
    Vector2 bgColor;
    Vector2 hoverColor;
    bool isHovered;
    function<void()> onClick;
    unsigned int VAO, VBO;
    unsigned int buttonTextureID;

    /**
     * @brief Crée une texture OpenGL de 1 × 1 pixel pour le fond du bouton.
     * @param colorHex Valeur dont les quatre octets fournissent les composantes RGBA à OpenGL.
     * @return L'identifiant OpenGL de la texture créée.
     */
    unsigned int createSolidTexture(unsigned int colorHex);

public:

    /**
     * @brief Initialise la zone de clic, les ressources de rendu et l'action du bouton.
     * @param btnTex Pointeur vers la texture du libellé, ou nullptr si le bouton est créé sans libellé texturé.
     * @param pos Coordonnées du coin inférieur gauche du bouton.
     * @param s Largeur et hauteur du bouton.
     * @param bCol Couleur de bordure mémorisée.
     * @param bgCol Couleur de fond mémorisée.
     * @param hCol Couleur de survol mémorisée.
     * @param callback Fonction à appeler lors d'un clic gauche dans le bouton, ou fonction vide si aucune action n'est associée.
     * @note Le fond est dessiné avec une texture unie créée par le bouton.
     */
    Button(Texture* btnTex, Vector2 pos, Vector2 s, 
           Vector2 bCol, Vector2 bgCol, Vector2 hCol, function<void()> callback);

    /**
     * @brief Libère les ressources OpenGL du rectangle et de la texture de fond.
     */
    ~Button() override;

    /**
     * @brief Actualise l'état de survol et appelle l'action associée lors d'un appui gauche dans le bouton.
     * @param e Événement de souris contenant la position du curseur et, le cas échéant, le code du bouton.
     */
    void onEvent(Event e) override;

    /**
     * @brief Dessine le fond du bouton, puis son libellé si une texture de libellé a été fournie.
     */
    void render() override;
};