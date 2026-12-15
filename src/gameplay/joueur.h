#pragma once
#include "../core/vector3.h"
#include "../physics/aabb.h"
#include <vector>

using namespace std;

/**
 * @brief Classe représentant le joueur.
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
     * @brief Constructeur du joueur.
     * 
     * @param x Position initiale du joueur en X.
     * @param y Position initiale du joueur en Y.
     * @param z Position initiale du joueur en Z.
     */
    Player(float x, float y, float z);

    /**
     * @brief Set the Movement Input object
     * 
     * @param forward 
     * @param strafe 
     * @param isRunning true si le joueur cours, false s'il marche
     * @param yaw 
     */
    void setMovementInput(
        float forward,
        float strafe,
        bool isRunning,
        float yaw
    );

    /**
     * @brief Fait sauter le joueur en lui ajoutant de la vitesse verticale.
     */
    void jump();

    /**
     * @brief Met à jours à position du joueur en fonction du temps et de sa vélocité.
     * 
     * @param deltaTime delta temps écoulé depuis la dernière mise à jours. 
     * @param colliders Boîtes de collisions AABB d'objets dont il peut intéragir.
     */
    void update(
        float deltaTime,
        const vector<AABB>& colliders
    );

    /**
     * @brief Force le joueur à se téléporter à une position précise.
     * 
     * @param x Position en X.
     * @param y Position en Y.
     * @param z Position en Z.
     */
    void setPosition(float x, float y, float z);

    /**
     * @brief Renvoie les coordonées de la boîte de collision du joueur.
     * 
     * @return AABB Sommets de la boîte de collisions du joueur.
     */
    AABB getCollider() const;

    /**
     * @brief Renvoie le vercteur référençant la position actuelle du joueur.
     * 
     * @return Vector3 Position actuelle du joueur.
     */
    Vector3 getPosition() const;

    /**
     * @brief Renvoie la positions des jeux pour la caméra en première personne.
     * 
     * @return Vector3 Vecteur position des yeux.
     */
    Vector3 getEyePosition() const;

    /**
     * @brief Renvoie un booléen qui indique si le joueur se trouve sur un sol solide.
     * 
     * @return true si le joueur est sûr sol ou à une plateforme.
     * @return false si le joueur est dans les airs.
     */
    bool isGrounded() const;
};