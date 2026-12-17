#pragma once
#include <glad/gl.h>
#include "../core/vector3.h"
#include "../physics/aabb.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

/**
 * @brief Représente la plateforme de sortie du niveau. Une fois déverrouillée, elle devient visible et permet de détecter l'arrivée du joueur.
 */
class EndPlatform {
private:
    Vector3 position;
    Vector3 size;
    bool unlocked; // Indique si la plateforme est déverrouillée et peut être utilisée par le joueur. La plateforme reste invisible et non interactive tant qu'elle n'est pas déverrouillée.

public:
    /**
     * @brief Crée une plateforme de sortie à l'état verrouillé.
     * @param pos Coordonnées du centre de la plateforme.
     * @param sz Dimensions complètes sur les axes X, Y et Z.
     */
    EndPlatform(const Vector3& pos, const Vector3& sz);

    /**
     * @brief Définit l'état de déverrouillage de la plateforme.
     * @param value true pour déverrouiller la plateforme, false pour la verrouiller.
     */
    void setUnlocked(bool value);

    /**
     * @brief Indique si la plateforme est accessible au joueur.
     * @return true si la plateforme est déverrouillée, false sinon.
     */
    bool isUnlocked() const;

    /**
     * @brief Renvoie la position de la plateforme de sortie.
     * @return Les coordonnées de son centre.
     */
    Vector3 getPosition() const;
    
    /**
     * @brief Renvoie les dimensions de la plateforme de sortie.
     * @return Le vecteur des dimensions complètes sur les axes X, Y et Z.
     */
    Vector3 getSize() const;

    /**
     * @brief Construit la boîte de collision à partir du centre et des dimensions de la plateforme.
     * @return La boîte de collision de la plateforme, alignée sur les axes.
     */
    AABB getCollider() const;

    /**
     * @brief Détecte si le joueur atteint la plateforme déverrouillée.
     * @param playerBox Boîte de collision du joueur.
     * @return true si la plateforme est déverrouillée et que la boîte du joueur touche ou chevauche son volume de détection, false sinon.
     * @note Le volume de détection s'étend de 0,15 unité au-dessus de la plateforme.
     */
    bool playerSteppedOn(const AABB& playerBox) const;

    /**
     * @brief Dessine la plateforme lorsqu'elle est déverrouillée.
     * @param shader Programme de shaders utilisé pour le rendu.
     * @param modelLoc Emplacement de l'uniforme de la matrice de modèle.
     * @param colorLoc Emplacement de l'uniforme de couleur.
     * @param useTexLoc Emplacement de l'uniforme qui active l'utilisation d'une texture.
     * @param blackTex Pointeur vers la texture noire, ou nullptr pour un rendu de couleur unie.
     * @param mesh Maillage de la plateforme à dessiner.
     * @param modelMatrix Pointeur vers la matrice de modèle de la plateforme.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture* blackTex, Mesh& mesh, const float* modelMatrix) const;
};