#pragma once
#include "projectile.h"

/**
 * @brief Classe représentant un projectile lancé par le joueur. Ils sont affectés par la gravité et disparaissent après un certain temps ou lorsqu'ils touchent le sol.
 */
class PlayerProjectile : public Projectile {
public:
    /**
     * @brief Constructeur de la classe PlayerProjectile.
     * @param px La position X du projectile.
     * @param py La position Y du projectile.
     * @param pz La position Z du projectile.
     * @param pvx La vitesse X du projectile.
     * @param pvy La vitesse Y du projectile.
     * @param pvz La vitesse Z du projectile.
     */
    PlayerProjectile(float px, float py, float pz, float pvx, float pvy, float pvz);

    /**
     * @brief Vérifie si le projectile est ennemi.
     * @return false, car c'est un projectile du joueur.
     */
    bool isEnemy() const override;

protected:
    /**
     * @brief Applique la gravité au projectile.
     * @param dt Le delta time depuis la dernière mise à jour.
     * @param gravity La force de gravité à appliquer.
     */
    void applyMotion(float dt, float gravity) override;
};