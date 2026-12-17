#pragma once
#include <glad/gl.h>
#include <string>
#include "projectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

using namespace std;

/**
 * @brief Représente une cible du niveau qui détecte et comptabilise les impacts des projectiles du joueur.
 */
class Target {
public:
    string id;
    float x, y, z;
    float radius;
    float halfThickness;
    int hits; // Nombre de fois que la cible a été touchée
    bool hit; // Indique si la cible a été touchée lors de la dernière vérification

    /**
     * @brief Crée une cible avec un compteur d'impacts initialisé à zéro.
     * @param targetId Identifiant de la cible.
     * @param tx Coordonnée X du centre de la cible.
     * @param ty Coordonnée Y du centre de la cible.
     * @param tz Coordonnée Z du centre de la cible.
     * @param r Rayon de la cible, égal à 2 unités par défaut.
     * @param thickness Demi-épaisseur de la cible sur l'axe X, égale à 0,17 unité par défaut.
     */
    Target(const string& targetId, float tx, float ty, float tz, float r = 2.0f, float thickness = 0.17f);

    /**
     * @brief Vérifie si le trajet d'un projectile actif du joueur touche la cible et enregistre l'impact.
     * @param p Projectile à tester. Sa position actuelle et son rayon servent au test.
     * @param previousPosition Position précédente du projectile, utilisée comme début du trajet à tester.
     * @return true si un impact est détecté et comptabilisé, false sinon.
     */
    bool checkHit(const Projectile& p, const Vector3& previousPosition);
    //bool checkHit(const Projectile& p, float prevX, float prevY, float prevZ); Ancien code de Malik

    /**
     * @brief Dessine la cible avec sa texture ou en bleu si elle est marquée comme touchée.
     * @param shader Programme de shaders utilisé pour le rendu.
     * @param modelLoc Emplacement de l'uniforme de la matrice de modèle.
     * @param colorLoc Emplacement de l'uniforme de couleur.
     * @param useTexLoc Emplacement de l'uniforme qui active l'utilisation d'une texture.
     * @param tex Texture utilisée pour une cible encore intacte.
     * @param mesh Maillage de la cible à dessiner.
     * @param modelMatrix Pointeur vers la matrice de modèle de la cible.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const;
};