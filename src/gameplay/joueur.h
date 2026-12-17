#pragma once
#include "../core/vector3.h"
#include "../physics/aabb.h"
#include <vector>

using namespace std;

/**
 * @brief Représente le joueur dans le monde 3D et gère ses déplacements, ses sauts et ses collisions.
 */
class Player {
private:
    Vector3 position;
    Vector3 horizontalVelocity;
    float walkSpeed;
    float runSpeed;
    float verticalSpeed;
    float jumpSpeed;
    float gravity;
    float eyeHeight;
    float width;
    float height;
    bool grounded;

public:
    /**
     * @brief Initialise le joueur à la position donnée.
     * @param x Coordonnée X initiale des pieds.
     * @param y Coordonnée Y initiale des pieds.
     * @param z Coordonnée Z initiale des pieds.
     */
    Player(float x, float y, float z);

    /**
     * @brief Calcule la vitesse horizontale à partir des commandes de déplacement et de l'orientation de la caméra.
     * @param forward Commande longitudinale, positive vers l'avant et négative vers l'arrière.
     * @param strafe Commande latérale, positive vers la droite et négative vers la gauche.
     * @param isRunning true pour utiliser la vitesse de course, false pour la vitesse de marche.
     * @param yaw Angle de rotation de la caméra autour de l'axe Y, en degrés.
     * @note Les commandes combinées sont limitées pour éviter une vitesse plus élevée en diagonale.
     */
    void setMovementInput(
        float forward,
        float strafe,
        bool isRunning,
        float yaw
    );

    /**
     * @brief Donne une vitesse verticale ascendante au joueur lorsqu'il est au sol.
     */
    void jump();

    /**
     * @brief Déplace le joueur en tenant compte de la gravité et des collisions, puis actualise son état au sol.
     * @param deltaTime Temps écoulé depuis la dernière mise à jour, en secondes.
     * @param colliders Boîtes de collision des obstacles à prendre en compte.
     */
    void update(
        float deltaTime,
        const vector<AABB>& colliders
    );

    /**
     * @brief Place directement les pieds du joueur aux coordonnées données.
     * @param x Nouvelle coordonnée X.
     * @param y Nouvelle coordonnée Y.
     * @param z Nouvelle coordonnée Z.
     */
    void setPosition(float x, float y, float z);

    /**
     * @brief Construit la boîte de collision à partir de la position des pieds et des dimensions du joueur.
     * @return La boîte de collision du joueur, alignée sur les axes.
     */
    AABB getCollider() const;

    /**
     * @brief Renvoie la position actuelle du joueur.
     * @return Le vecteur de position au niveau des pieds.
     */
    Vector3 getPosition() const;

    /**
     * @brief Calcule la position utilisée par la caméra à la première personne.
     * @return La position des yeux dans le monde 3D.
     */
    Vector3 getEyePosition() const;

    /**
     * @brief Indique si le joueur est en appui sur une surface.
     * @return true si le joueur est au sol, false sinon.
     */
    bool isGrounded() const;
};