#pragma once
#include "../system/event.h"
#include "visualControl.h"
#include "label.h"

/**
 * @brief Représente une case à cocher qui bascule entre deux états et affiche un X lorsqu'elle est cochée.
 */
class Checkbox : public VisualControl {
private:
    bool checked;
    Label checkLabel;
    unsigned int VAO, VBO;
    unsigned int bgTextureID;

    /**
     * @brief Crée une texture OpenGL de 1 × 1 pixel pour le fond de la case.
     * @param colorHex Valeur dont les quatre octets fournissent les composantes RGBA à OpenGL.
     * @return L'identifiant OpenGL de la texture créée.
     */
    unsigned int createSolidTexture(unsigned int colorHex);

    /**
     * @brief Initialise le rectangle OpenGL utilisé pour dessiner le fond de la case.
     */
    void initQuad();

public:
    /**
     * @brief Initialise la case à cocher et son indicateur visuel.
     * @param pos Coordonnées du coin inférieur gauche de la case.
     * @param s Largeur et hauteur de la case.
     * @param f Pointeur vers la police utilisée pour afficher le X.
     * @param initialState true pour créer une case cochée, false pour une case décochée.
     */
    Checkbox(Vector2 pos, Vector2 s, Font* f, bool initialState = false);

    /**
     * @brief Libère les ressources OpenGL du rectangle et de la texture de fond.
     */
    ~Checkbox() override;

    /**
     * @brief Indique l'état actuel de la case.
     * @return true si la case est cochée, false sinon.
     */
    bool isChecked() const;

    /**
     * @brief Modifie l'état de la case et actualise son indicateur visuel.
     * @param c true pour cocher la case, false pour la décocher.
     */
    void setChecked(bool c);

    /**
     * @brief Inverse l'état de la case lors d'un appui gauche dans ses limites.
     * @param e Événement de souris contenant la position du curseur et le code du bouton.
     */
    void onEvent(Event e) override;

    /**
     * @brief Dessine le fond de la case et affiche le X si elle est cochée.
     */
    void render() override;
};