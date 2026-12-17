#pragma once
#include <glad/gl.h>
#include <memory>
#include "cannonProjectile.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

using namespace std;

/**
 * @brief Classe représentant un canon dans le jeu. Le canon peut tirer des projectiles dans une direction et à intervalle spécifié.
 */
class Cannon {
public:
    float x, y, z;
    float dirX, dirY, dirZ;
    float fireInterval;
    float cooldown;
    float projectileSpeed;

    /**
     * @brief Construit un canon avec une position, une direction et un intervalle de tir spécifiés.
     * 
     * @param cx Position en X.
     * @param cy Position en Y.
     * @param cz Position en Z.
     * @param dx Direction du projectile en X.
     * @param dy Direction du projectile en Y.
     * @param dz Direction du projectile en Z.
     * @param interval Intervalle de tir.
     * @param cooldown Laps du temps de recharge initial du canon après sa génération.
     * @note La normale de vecteur direction influence la vitesse du projectile. 
     */
    Cannon(float cx, float cy, float cz, float dx = 0.0f, float dy = 0.0f, float dz = -1.0f, float interval = 1.5f, float cooldown = 0.0f);

    /**
     * @brief Met à jour l'état du canon, notamment le cooldown entre les tirs.
     * @param dt Delta time depuis la dernière mise à jour.
     */
    void update(float dt);

    /**
     * @brief Vérifie si le canon peut tirer.
     * @return true si le canon peut tirer, false sinon.
     */
    bool canFire() const;

    /**
     * @brief Tire un projectile depuis le canon.
     * @return Un pointeur unique vers le projectile tiré.
     */
    unique_ptr<Projectile> fire();

    /**
     * @brief Dessine le canon et applique la texture au maillage.
     * 
     * @param shader Programme shader à utiliser.
     * @param modelLoc Localisation de la matrice de modèle.
     * @param colorLoc Localisation de la couleur.
     * @param useTexLoc Localisation de l'indicateur d'utilisation de texture.
     * @param tex Texture à utiliser.
     * @param mesh Maillage à dessiner.
     * @param modelMatrix Matrice de modèle.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const;
};