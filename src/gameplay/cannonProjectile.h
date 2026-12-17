#pragma once
#include "projectile.h"

/**
 * @brief Représente un projectile ennemi tiré par un canon, qui se déplace en ligne droite à vitesse constante.
 */
class CannonProjectile : public Projectile {
public:

    /**
     * @brief Crée un projectile de canon avec un rayon de 0,35 unité et une durée de vie de 5 secondes.
     * @param px Coordonnée X initiale.
     * @param py Coordonnée Y initiale.
     * @param pz Coordonnée Z initiale.
     * @param pvx Composante X de la vitesse initiale.
     * @param pvy Composante Y de la vitesse initiale.
     * @param pvz Composante Z de la vitesse initiale.
     */
    CannonProjectile(float px, float py, float pz, float pvx, float pvy, float pvz);

    /**
     * @brief Identifie le projectile comme un tir ennemi.
     * @return true pour ce type de projectile.
     */
    bool isEnemy() const override;

protected:

    /**
     * @brief Définit un déplacement à vitesse constante pour le projectile du canon.
     * @param dt Durée du pas de simulation fournie par la mise à jour commune, en secondes.
     * @param gravity Accélération de la pesanteur fournie par la mise à jour commune.
     */
    void applyMotion(float dt, float gravity) override;
};