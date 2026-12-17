#pragma once
#include <glad/gl.h>
#include <string>
#include "projectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

using namespace std;

class Target {
public:
    string id;
    float x, y, z;
    float radius;
    float halfThickness;
    int hits; // Nombre de fois que la cible a été touchée
    bool hit; // Indique si la cible a été touchée lors de la dernière vérification

    /**
     * @brief Crée un nouvel objet cible.
     * 
     * @param targetId  ID
     * @param tx Position X
     * @param ty Position Y
     * @param tz Position Z
     * @param r Rayon
     * @param thickness Épasseur
     */
    Target(const string& targetId, float tx, float ty, float tz, float r = 2.0f, float thickness = 0.17f);

    /**
     * @brief Vérifie si un projectile a touché la cible.
     * 
     * @param p Le projectile à vérifier.
     * @param prevX Position X précédente du projectile.
     * @param prevY Position Y précédente du projectile.
     * @param prevZ Position Z précédente du projectile.
     * @return true si le projectile a touché la cible, false sinon.
     */
    bool checkHit(const Projectile& p, const Vector3& previousPosition);
    //bool checkHit(const Projectile& p, float prevX, float prevY, float prevZ); Ancien code de Malik

    /**
     * @brief Dessine la cible.
     * 
     * @param shader Le programme shader à utiliser.
     * @param modelLoc L'emplacement de la matrice de modèle.
     * @param colorLoc L'emplacement de la couleur.
     * @param useTexLoc L'emplacement de l'indicateur d'utilisation de texture.
     * @param tex La texture à utiliser.
     * @param mesh Le maillage à dessiner.
     * @param modelMatrix La matrice de modèle.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const;
};