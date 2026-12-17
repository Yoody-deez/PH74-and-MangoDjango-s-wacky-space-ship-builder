#pragma once
#include "../core/vector3.h"
#include "../physics/aabb.h"

/**
 * @brief Représente une plateforme statique sur laquelle le joueur peut se tenir.
 */
class Platform {
private:
    Vector3 position;
    Vector3 size;

public:
    /**
     * @brief Crée une plateforme à partir de son centre et de ses dimensions.
     * @param position Coordonnées du centre de la plateforme.
     * @param size Dimensions complètes sur les axes X, Y et Z.
     */
    Platform(const Vector3& position, const Vector3& size);

    /**
     * @brief Construit la boîte de collision à partir du centre et des dimensions de la plateforme.
     * @return La boîte de collision de la plateforme, alignée sur les axes.
     */
    AABB getCollider() const;

    /**
     * @brief Renvoie la position de la plateforme.
     * @return Les coordonnées de son centre.
     */
    Vector3 getPosition() const;
    
    /**
     * @brief Renvoie les dimensions de la plateforme.
     * @return Le vecteur des dimensions complètes sur les axes X, Y et Z.
     */
    Vector3 getSize() const;
};