#pragma once
#include <glad/gl.h>
#include "Buffer.h"

/**
 * @brief Gère un objet de tableau de sommets OpenGL (VAO), qui mémorise la configuration des attributs de sommet.
 */
class VertexArray {
private:
    unsigned int id;

public:

    /**
     * @brief Génère un identifiant de tableau de sommets OpenGL.
     */
    VertexArray();

    /**
     * @brief Supprime le tableau de sommets OpenGL associé à cet objet.
     */
    ~VertexArray();

    /**
     * @brief Active ce tableau de sommets dans OpenGL.
     */
    void bind() const;

    /**
     * @brief Délie le tableau de sommets actuellement actif dans OpenGL.
     */
    void unbind() const;

    /**
     * @brief Configure et active un attribut de sommet en l'associant à un tampon.
     * @param vbo Tampon de sommets qui contient les données de l'attribut.
     * @param index Emplacement de l'attribut d'entrée dans le shader de sommets.
     * @param size Nombre de composantes de l'attribut par sommet.
     * @param type Type OpenGL des composantes, GL_FLOAT par défaut.
     * @param normalized GL_TRUE pour normaliser les valeurs entières lors de leur conversion en flottants, GL_FALSE pour conserver leur échelle.
     * @param stride Distance en octets entre deux valeurs successives de l'attribut. La valeur 0 indique des données contiguës.
     * @param pointer Décalage en octets du premier attribut par rapport au début du tampon, représenté par un pointeur. La valeur 0 désigne le début du tampon.
     */
    void addAttribute(const Buffer& vbo, int index, int size, GLenum type = GL_FLOAT, GLboolean normalized = GL_FALSE, GLsizei stride = 0, const void* pointer = 0);
};