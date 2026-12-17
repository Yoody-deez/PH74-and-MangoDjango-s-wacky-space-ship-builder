#pragma once
#include <string>
#include "resource.h"

/**
 * @brief Représente une texture OpenGL 2D et conserve ses dimensions en pixels.
 */
class Texture : public Resource {
private:
    unsigned int id;
    int width;
    int height;

public:

    /**
     * @brief Charge une image et transfère ses pixels vers une texture OpenGL 2D.
     * @param path Chemin du fichier image à charger.
     * @param pixelArt true pour un filtrage au plus proche voisin, false pour un filtrage linéaire.
     * @param repeat true pour répéter la texture, false pour prolonger les pixels du bord.
     * @note En cas d'échec du chargement ou de la conversion de l'image, l'identifiant et les dimensions valent 0.
     */
    Texture(const std::string& path, bool pixelArt = false, bool repeat = false);

    /**
     * @brief Prend en charge une texture OpenGL déjà créée.
     * @param existingId Identifiant de la texture, qui sera supprimée par le destructeur.
     * @param w Largeur de la texture en pixels.
     * @param h Hauteur de la texture en pixels.
     */
    Texture(unsigned int existingId, int w, int h);

    /**
     * @brief Supprime la texture OpenGL associée à cet objet.
     */
    ~Texture() override;

    /**
     * @brief Lie cette texture 2D à l'unité de texture OpenGL active.
     */
    void bind() const;

    /**
     * @brief Délie la texture 2D de l'unité de texture OpenGL active.
     */
    void unbind() const;

    /**
     * @brief Donne accès à l'identifiant OpenGL de la texture.
     * @return L'identifiant de la texture.
     */
    unsigned int getId() const;

    /**
     * @brief Renvoie la largeur de la texture.
     * @return La largeur en pixels.
     */
    int getWidth() const;

    /**
     * @brief Renvoie la hauteur de la texture.
     * @return La hauteur en pixels.
     */
    int getHeight() const;
};