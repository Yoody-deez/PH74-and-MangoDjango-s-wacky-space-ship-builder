#pragma once
#include <string>
#include "visualControl.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"

using namespace std;

/**
 * @brief Représente un libellé d'interface affiché sous forme de texte ou d'image.
 */
class Label : public VisualControl {
private:
    string text;
    Font* textFont;
    Texture* labelTexture;
    unsigned int VAO, VBO;

public:
    /**
     * @brief Crée un libellé destiné à afficher une texture.
     * @param tex Pointeur vers la texture du libellé, gérée par l'appelant.
     * @param pos Position du rectangle dans l'interface.
     * @param s Largeur et hauteur du rectangle.
     */
    Label(Texture* tex, Vector2 pos, Vector2 s) ;

    /**
     * @brief Crée un libellé textuel avec la police donnée.
     * @param t Texte UTF-8 initial.
     * @param f Pointeur vers la police utilisée pour dessiner les glyphes.
     * @param pos Position du libellé dans l'interface.
     */
    Label(const string& t, Font* f, Vector2 pos);

    /**
     * @brief Initialise les ressources OpenGL qui portent le rectangle de l'image ou les rectangles des glyphes.
     */
    void initQuad();

    /**
     * @brief Libère le tampon et le tableau de sommets OpenGL du libellé.
     */
    ~Label() override;

    /**
     * @brief Remplace le texte mémorisé par le libellé.
     * @param newText Nouveau texte UTF-8.
     */
    void setText(const string& newText);

    /**
     * @brief Donne accès au texte mémorisé.
     * @return Référence constante à la chaîne du libellé.
     */
    const string& getText() const;

    /**
     * @brief Définit la texture qui a priorité sur le texte lors du rendu.
     * @param tex Pointeur vers la texture à afficher, ou nullptr pour utiliser le rendu de texte si une police chargée et un texte sont disponibles.
     */
    void setTexture(Texture* tex);

    /**
     * @brief Dessine la texture du libellé si elle est définie, sinon dessine le texte avec l'atlas de la police chargée.
     * @note Le rendu du texte prend en compte les points de code de 32 à 254 inclus.
     */
    void render() override;
};