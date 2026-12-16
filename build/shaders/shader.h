#pragma once
#include <string>
#include <glad/gl.h>

using namespace std;

/**
 * @brief Classe représentant un shader OpenGL.
 */
class Shader {
protected:
    unsigned int id;

public:
    /**
     * @brief Constructeur de la classe Shader.
     * @param path Chemin vers le fichier source du shader.
     * @param shaderType Type du shader (GL_VERTEX_SHADER, GL_FRAGMENT_SHADER, etc.).
     */
    Shader(const string& path, GLenum shaderType);

    /**
     * @brief Destructeur de la classe Shader.
     */
    virtual ~Shader();

    /**
     * @brief Compile le shader.
     * @return true en cas de succès, false sinon.
     */
    bool compile();

    /**
     * @brief Récupère l'ID du shader.
     * @return L'ID du shader.
     */
    unsigned int getId() const;
};