#pragma once
#include "../core/vector3.h"

/**
 * @brief Représente une boîte de collision alignée sur les axes X, Y et Z. Les vecteurs min et max contiennent ses bornes sur chaque axe.
 */
struct AABB {
    Vector3 min;
    Vector3 max;

    /**
     * @brief Vérifie si deux boîtes se chevauchent sur les trois axes.
     * @param other Boîte avec laquelle vérifier le chevauchement.
     * @return true si les boîtes se chevauchent sur les trois axes, false sinon.
     * @note Un simple contact par une face, une arête ou un coin donne false.
     */
    bool intersects(const AABB& other) const;

    /**
     * @brief Construit les bornes d'une boîte à partir de son centre et de ses dimensions.
     * @param center Coordonnées du centre de la boîte.
     * @param size Dimensions complètes de la boîte sur les axes X, Y et Z.
     * @return La boîte de collision correspondant au centre et aux dimensions donnés.
     */
    static AABB fromCenterSize(
        const Vector3& center,
        const Vector3& size
    );
};