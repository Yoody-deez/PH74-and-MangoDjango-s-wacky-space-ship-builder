#pragma once
#include <string>
#include "shader.h"

using namespace std;

/**
 * @brief Classe représentant un programme de shaders OpenGL.
 */
class ShaderProgram {
private:
    unsigned int id; // ID du programme de shaders
public:
    /**
     * @brief Constructeur de la classe ShaderProgram.
     */
    ShaderProgram();

    /**
     * @brief Destructeur de la classe ShaderProgram.
     */
    ~ShaderProgram();

    /**
     * @brief Attache un shader au programme.
     * @param shader Pointeur vers le shader à attacher.
     */
    void attach(Shader* shader);

    /**
     * @brief Lie les shaders du programme.
     * @return true en cas de succès, false sinon.
     */
    bool link();

    /**
     * @brief Utilise le programme de shaders.
     */
    void use();

    /**
     * @brief Récupère l'ID d'une variable uniforme.
     * @param name Nom de la variable uniforme.
     * @return L'ID de la variable uniforme.
     */
    int getUniformLocation(const string& name) const;

    /**
     * @brief Sauvegarde le programme de shaders au format binaire.
     * @param path Chemin vers le fichier de sauvegarde.
     * @return true en cas de succès, false sinon.
     */
    bool saveBinary(const string& path);

    /**
     * @brief Charge un programme de shaders depuis un fichier binaire.
     * @param path Chemin vers le fichier de chargement.
     * @return true en cas de succès, false sinon.
     */
    bool loadBinary(const string& path);

    /**
     * @brief Récupère l'ID du programme de shaders.
     * @return L'ID du programme de shaders.
     */
    unsigned int getId() const;
};