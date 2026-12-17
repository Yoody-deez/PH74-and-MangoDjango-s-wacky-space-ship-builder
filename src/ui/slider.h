#pragma once
#include "../system/event.h"
#include "visualControl.h"
#include "label.h"

/**
 * @brief Représente un curseur horizontal qui permet de régler une valeur numérique à la souris et affiche la valeur courante.
 */
class Slider : public VisualControl {
private:
    float minVal;
    float currentVal;
    float maxVal;
    float step;
    bool isHovered;
    bool isDragging;
    unsigned int VAO, VBO;
    unsigned int trackTextureID;
    Label valueLabel;

    /**
     * @brief Crée une texture OpenGL de 1 × 1 pixel pour la piste du curseur.
     * @param colorHex Valeur dont les quatre octets fournissent les composantes RGBA à OpenGL.
     * @return L'identifiant OpenGL de la texture créée.
     */
    unsigned int createSolidTexture(unsigned int colorHex);

    /**
     * @brief Initialise le rectangle OpenGL utilisé pour dessiner la piste du curseur.
     */
    void initQuad();
public:

    /**
     * @brief Initialise le curseur à la valeur minimale de son intervalle.
     * @param min Valeur minimale du curseur.
     * @param max Valeur maximale du curseur, supérieure à min.
     * @param st Pas de réglage mémorisé par le contrôle.
     * @param pos Coordonnées du coin inférieur gauche de la piste.
     * @param s Largeur et hauteur de la piste.
     * @param f Pointeur vers la police du libellé de valeur.
     * @note Le réglage à la souris varie en continu sur l'intervalle.
     */
    Slider(float min, float max, float st, Vector2 pos, Vector2 s, Font* f);

    /**
     * @brief Libère les ressources OpenGL du rectangle et de la texture de la piste.
     */
    ~Slider() override;

    /**
     * @brief Renvoie la valeur sélectionnée avec le curseur.
     * @return La valeur numérique courante.
     */
    float getValue() const;

    /**
     * @brief Place le libellé le long de la piste selon la valeur courante et affiche cette valeur avec une décimale.
     */
    void updateLabelPositionAndText();

    /**
     * @brief Gère le glissement et ajuste la valeur selon la position horizontale de la souris, dans les limites du curseur.
     * @param e Événement de déplacement, d'appui ou de relâchement de la souris.
     */
    void onEvent(Event e) override;

    /**
     * @brief Dessine la piste du curseur, puis le libellé de la valeur courante.
     */
    void render() override;
};