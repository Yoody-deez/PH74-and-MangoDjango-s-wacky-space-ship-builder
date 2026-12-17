#pragma once
#include "visualControl.h"

/**
 * @brief Représente une barre d'interface qui conserve une valeur de progression comprise entre deux bornes.
 */
class ProgressBar : public VisualControl {
private:
    float minVal;
    float currentVal;
    float maxVal;
    Vector2 borderColor;
    Vector2 bgColor;
    Vector2 progressColor;
    unsigned int VAO, VBO;

    /**
     * @brief Initialise le rectangle OpenGL utilisé pour dessiner la barre.
     */
    void initQuad();

public:

    /**
     * @brief Initialise la barre et fixe sa valeur de progression à la borne minimale.
     * @param min Borne minimale de la progression.
     * @param max Borne maximale de la progression.
     * @param pos Coordonnées du coin inférieur gauche de la barre.
     * @param s Largeur et hauteur de la barre.
     * @param bCol Couleur de bordure mémorisée.
     * @param bgCol Couleur de fond mémorisée.
     * @param pCol Couleur de progression mémorisée.
     */
    ProgressBar(float min, float max, Vector2 pos, Vector2 s, 
                Vector2 bCol = Vector2(0,0), Vector2 bgCol = Vector2(0.2f,0.2f), Vector2 pCol = Vector2(0.5f,0.5f));

    /**
     * @brief Libère le tampon et le tableau de sommets OpenGL de la barre.
     */
    ~ProgressBar() override;

    /**
     * @brief Enregistre la progression en limitant la valeur à l'intervalle de la barre.
     * @param val Nouvelle valeur de progression, dans les mêmes unités que les bornes.
     */
    void setProgress(float val);

    /**
     * @brief Renvoie la progression enregistrée.
     * @return La valeur courante après application des bornes.
     */
    float getProgress() const;

    /**
     * @brief Dessine le rectangle de la barre.
     * @note Le rendu actuel utilise la position et les dimensions du contrôle pour dessiner le rectangle entier, quelle que soit la progression enregistrée.
     */
    void render() override;
};