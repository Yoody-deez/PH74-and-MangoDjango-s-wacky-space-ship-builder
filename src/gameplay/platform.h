#pragma once
#include "../core/vector3.h"
#include "../physics/aabb.h"

/**
 * @brief Classe représentant une plateforme dans le jeu. Une plateforme est un objet statique qui peut être utilisé pour que le joueur se tienne dessus ou interagisse avec elle.
 */
class Platform {
private:
    Vector3 position;
    Vector3 size;

public:
    /**
     * @brief Constructeur de la classe Platform.
     * @param position La position de la plateforme.
     * @param size La taille de la plateforme.
     */
    Platform(const Vector3& position, const Vector3& size);

    /**
     * @brief Récupère le collider de la plateforme.
     * @return boîte de collision de la plateforme.
     */
    AABB getCollider() const;

    /**
     * @brief Récupère la position de la plateforme.
     * @return La position de la plateforme.
     */
    Vector3 getPosition() const;
    
    /**
     * @brief Récupère la taille de la plateforme.
     * @return La taille de la plateforme.
     */
    Vector3 getSize() const;
};