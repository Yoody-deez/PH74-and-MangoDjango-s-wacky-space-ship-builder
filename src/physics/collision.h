#pragma once

#include "aabb.h"
#include <vector>

/**
 * @brief Regroupe les fonctions qui limitent le déplacement des boîtes de collision et détectent les impacts sur des cibles cylindriques.
 */
namespace Collision {

    /**
     * @brief Désigne une composante de Vector3 par un pointeur vers un membre, par exemple &Vector3::x.
     */
    using Component = float Vector3::*;

    /**
     * @brief Contient la distance signée autorisée sur un axe et indique si un obstacle a été atteint.
     */
    struct AxisMovement {
        float distance;
        bool blocked;
    };

    /**
     * @brief Limite le déplacement d'une boîte sur un axe au premier obstacle rencontré.
     * @param body Boîte de collision à sa position de départ.
     * @param colliders Boîtes des obstacles à prendre en compte.
     * @param delta Déplacement demandé sur l'axe, avec son signe.
     * @param axis Composante de Vector3 correspondant à l'axe du déplacement.
     * @param side1 Composante correspondant au premier axe perpendiculaire, sur lequel vérifier le chevauchement.
     * @param side2 Composante correspondant au second axe perpendiculaire, sur lequel vérifier le chevauchement.
     * @return La distance autorisée et un indicateur qui vaut true si un obstacle est atteint, même à la fin exacte du déplacement demandé.
     */
    AxisMovement clipAxis(
        const AABB& body,
        const std::vector<AABB>& colliders,
        float delta,
        Component axis,
        Component side1,
        Component side2
    );

    /**
     * @brief Estime si un projectile touche un cylindre au cours de son déplacement.
     * @param start Position initiale du centre du projectile.
     * @param end Position finale du centre du projectile.
     * @param projectileRadius Rayon du projectile, ajouté au rayon et à la demi-hauteur du cylindre pour le test.
     * @param cylinderCenter Centre du cylindre.
     * @param cylinderRadius Rayon du cylindre.
     * @param cylinderHalfHeight Demi-hauteur du cylindre le long de son axe.
     * @param axis Composante de Vector3 correspondant à l'axe du cylindre.
     * @param side1 Composante correspondant au premier axe du plan radial.
     * @param side2 Composante correspondant au second axe du plan radial.
     * @return true si le point testé se trouve dans le volume élargi du cylindre, false sinon.
     * @note Le test évalue le point du segment le plus proche du centre du cylindre. Pour un déplacement quasi nul, il utilise le point de départ.
     */
    bool segmentHitsCylinderApprox(
        const Vector3& start,
        const Vector3& end,
        float projectileRadius,
        const Vector3& cylinderCenter,
        float cylinderRadius,
        float cylinderHalfHeight,
        Component axis,
        Component side1,
        Component side2
    );
}