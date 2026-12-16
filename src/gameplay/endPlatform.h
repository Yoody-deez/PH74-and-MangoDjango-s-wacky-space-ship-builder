#pragma once
#include <glad/gl.h>
#include "../core/vector3.h"
#include "../physics/aabb.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../../build/shaders/shaderProgram.h"

/**
 * @brief Classe représentant une plateforme de fin dans le jeu. La plateforme peut être déverrouillée et permet au joueur de terminer le niveau.
 */
class EndPlatform {
private:
    Vector3 position;
    Vector3 size;
    bool unlocked; // Indique si la plateforme est déverrouillée et peut être utilisée par le joueur. La plateforme reste invisible et non interactive tant qu'elle n'est pas déverrouillée.

public:
    /** 
     * @brief Constructeur de la plateforme de fin.
     *  @param pos La position de la plateforme.
     *  @param sz La taille de la plateforme.
     */
    EndPlatform(const Vector3& pos, const Vector3& sz);

    /** 
     *  @brief Définit si la plateforme est déverrouillée.
     *  @param value La valeur booléenne pour définir l'état de déverrouillage.
     */
    void setUnlocked(bool value);

    /** 
     *  @brief Vérifie si la plateforme est déverrouillée.
     *  @return true si la plateforme est déverrouillée, false sinon.
     */
    bool isUnlocked() const;

    /** 
     *  @brief Récupère la position de la plateforme.
     *  @return La position de la plateforme.
     */
    Vector3 getPosition() const;
    
    /** 
     *  @brief Récupère la taille de la plateforme.
     *  @return La taille de la plateforme.
     */
    Vector3 getSize() const;

    /** 
     *  @brief Récupère le collider de la plateforme sous forme d'AABB.
     *  @return L'AABB représentant le collider de la plateforme.
     */
    AABB getCollider() const;

    /** 
     *  @brief Vérifie si le joueur est sur la plateforme.
     *  @param playerBox L'AABB représentant le joueur.
     *  @return true si le joueur est sur la plateforme, false sinon.
     */
    bool playerSteppedOn(const AABB& playerBox) const;

    /** 
     *  @brief Dessine la plateforme de fin si elle est déverrouillée.
     *  @param shader Le programme shader à utiliser pour le rendu.
     *  @param modelLoc L'emplacement de la matrice modèle dans le shader.
     *  @param colorLoc L'emplacement de la couleur dans le shader.
     *  @param useTexLoc L'emplacement de l'indicateur d'utilisation de texture dans le shader.
     *  @param blackTex La texture noire à appliquer à la plateforme.
     *  @param mesh Le maillage représentant la plateforme.
     *  @param modelMatrix La matrice modèle pour positionner et orienter la plateforme.
     */
    void draw(ShaderProgram& shader, GLint modelLoc, GLint colorLoc, GLint useTexLoc, Texture* blackTex, Mesh& mesh, const float* modelMatrix) const;
};