#pragma once
#include <glad/gl.h>

/**
 * @brief Gère un tampon OpenGL qui stocke des données de sommets ou des indices.
 */
class Buffer {
private:
    unsigned int id;
    GLenum type;

public:
    /**
     * @brief Identifie la cible OpenGL du tampon. VERTEX désigne les données de sommets et INDEX désigne leurs indices.
     */
    enum class Type {
        VERTEX = GL_ARRAY_BUFFER,
        INDEX = GL_ELEMENT_ARRAY_BUFFER
    };
    
    /**
     * @brief Génère un identifiant de tampon OpenGL et enregistre sa cible.
     * @param t Type de tampon à créer, pour les sommets ou pour les indices.
     */
    Buffer(Type t);

    /**
     * @brief Supprime le tampon OpenGL associé à cet objet.
     */
    ~Buffer();

    /**
     * @brief Lie ce tampon à sa cible OpenGL.
     */
    void bind() const;

    /**
     * @brief Délie le tampon actuellement associé à la même cible OpenGL.
     */
    void unbind() const;

    /**
     * @brief Lie le tampon et remplace son contenu par des données destinées à un usage statique.
     * @param data Pointeur vers les données à transférer.
     * @param size Taille des données en octets.
     */
    void setData(void* data, size_t size);

    /**
     * @brief Donne accès à l'identifiant OpenGL du tampon.
     * @return L'identifiant du tampon.
     */
    unsigned int getId() const;
};