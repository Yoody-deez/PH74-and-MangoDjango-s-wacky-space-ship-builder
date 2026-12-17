#pragma once

/**
 * @brief Classe représentant une matrice 4x4.
 */
class Matrix4x4 {
public:
    float m[16]; // Tableau représentant les éléments de la matrice en mémoire contiguë.
    
    /**
     * @brief Constructeur de matrice 4x4. Initialise la matrice à l'identité.
     */
    Matrix4x4();

    /**
     * @brief Donne accès aux éléments de la matrice en lecture seule.
     * @return Pointeur vers le premier des 16 éléments du tableau interne.
     */
    operator const float* () const;

    /**
     * @brief Crée une matrice de projection orthographique à partir des limites du volume visible.
     * @param left Coordonnée X de la limite gauche.
     * @param right Coordonnée X de la limite droite.
     * @param bottom Coordonnée Y de la limite inférieure.
     * @param top Coordonnée Y de la limite supérieure.
     * @param zNear Distance du plan de coupe proche.
     * @param zFar Distance du plan de coupe lointain.
     * @return La matrice de projection orthographique.
     */
    static Matrix4x4 ortho(float left, float right, float bottom, float top, float zNear, float zFar);
};
