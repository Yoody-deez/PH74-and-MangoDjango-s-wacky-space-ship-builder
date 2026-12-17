#pragma once
#include "projectile.h"

/**
 * @brief Représente un projectile tiré par le joueur et soumis à la gravité.
 */
class PlayerProjectile : public Projectile {
public:
    /**
     * @brief Crée un projectile du joueur avec un rayon de 0,3 unité et une durée de vie de 4 secondes.
     * @param px Coordonnée X initiale.
     * @param py Coordonnée Y initiale.
     * @param pz Coordonnée Z initiale.
     * @param pvx Composante X de la vitesse initiale.
     * @param pvy Composante Y de la vitesse initiale.
     * @param pvz Composante Z de la vitesse initiale.
     */
    PlayerProjectile(float px, float py, float pz, float pvx, float pvy, float pvz);

    /**
     * @brief Identifie le projectile comme un tir du joueur.
     * @return false pour ce type de projectile.
     */
    bool isEnemy() const override;

protected:
    /**
     * @brief Applique la gravité à la vitesse verticale du projectile.
     * @param dt Durée du pas de simulation, en secondes.
     * @param gravity Accélération de la pesanteur appliquée vers le bas.
     */
    void applyMotion(float dt, float gravity) override;
};