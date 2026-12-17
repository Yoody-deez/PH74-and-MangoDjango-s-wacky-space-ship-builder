#pragma once
#include "VisualControl.h"
#include "../graphics/texture.h"

/**
 * @brief Représente une image affichée dans un rectangle de l'interface.
 */
class ImageControl : public VisualControl {
private:
    Texture* myTexture;
    bool keepAspect;
    unsigned int VAO, VBO;

public:

    /**
     * @brief Associe une texture au contrôle et initialise son rectangle de rendu.
     * @param tex Pointeur vers la texture de l'image, gérée par l'appelant.
     * @param aspect Préférence de conservation des proportions mémorisée par le contrôle.
     */
    ImageControl(Texture* tex, bool aspect = true);

    /**
     * @brief Libère le tampon et le tableau de sommets OpenGL du contrôle.
     */
    ~ImageControl() override;

    /**
     * @brief Dessine le rectangle à la position et aux dimensions configurées, en y appliquant la texture si elle est disponible.
     * @note Le rendu actuel applique directement les dimensions fixées par setSize, quelle que soit la valeur d'aspect.
     */
    void render() override;
};