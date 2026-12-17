#pragma once
#include <glad/gl.h>
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"
#include "../core/vector3.h"

/**
 * @brief Classe de base des projectiles. Elle gère leur position, leur durée de vie et leur affichage.
 */
class Projectile {
public:
    float x, y, z;
    float vx, vy, vz; // Vitesse du projectile sur les axes X, Y et Z
    float radius;
    float life;
    bool alive;

    /**
     * @brief Initialise un projectile actif avec la position, la vitesse, le rayon et la durée de vie donnés.
     * @param px Coordonnée X initiale.
     * @param py Coordonnée Y initiale.
     * @param pz Coordonnée Z initiale.
     * @param pvx Composante X de la vitesse initiale.
     * @param pvy Composante Y de la vitesse initiale.
     * @param pvz Composante Z de la vitesse initiale.
     * @param r Rayon du projectile, égal à 0,3 unité par défaut.
     * @param l Durée de vie initiale, égale à 4 secondes par défaut.
     */
    Projectile(float px, float py, float pz, float pvx, float pvy, float pvz, float r = 0.3f, float l = 4.0f);

    /**
     * @brief Permet de détruire un projectile dérivé à partir d'un pointeur vers Projectile.
     */
    virtual ~Projectile();

    /**
     * @brief Indique si le projectile provient d'un ennemi.
     * @return true pour un projectile ennemi, false pour un projectile du joueur.
     */
    virtual bool isEnemy() const = 0;

    /**
     * @brief Actualise la durée de vie et le déplacement d'un projectile actif.
     * @param dt Temps écoulé depuis la dernière mise à jour, en secondes.
     * @param gravity Accélération de la pesanteur transmise au comportement de déplacement.
     * @note Le projectile est désactivé lorsque sa durée de vie expire ou que sa hauteur atteint son rayon ou moins.
     */
    virtual void update(float dt, float gravity);

    /**
     * @brief Renvoie la position actuelle du projectile.
     * @return Le vecteur des coordonnées X, Y et Z du projectile.
     */
    Vector3 getPosition() const;

    /**
     * @brief Dessine le projectile s'il est actif.
     * @param shader Programme de shaders utilisé pour le rendu.
     * @param modelLoc Emplacement de l'uniforme de la matrice de modèle.
     * @param colorLoc Emplacement de l'uniforme de couleur.
     * @param useTexLoc Emplacement de l'uniforme qui active l'utilisation d'une texture.
     * @param tex Texture à appliquer au projectile.
     * @param mesh Maillage du projectile à dessiner.
     * @param modelMatrix Pointeur vers la matrice de modèle du projectile.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture& tex, Mesh& mesh, const float* modelMatrix) const;

protected:

    /**
     * @brief Applique le comportement propre au type de projectile avant le calcul de sa nouvelle position.
     * @param dt Durée du pas de simulation, en secondes.
     * @param gravity Accélération de la pesanteur fournie au projectile.
     */
    virtual void applyMotion(float dt, float gravity) = 0;
};