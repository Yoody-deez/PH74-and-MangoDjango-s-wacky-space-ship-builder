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

    operator const float* () const;

    /**
     * @brief Crée une matrice de projection orthographique.
     * @param left Coordonnée gauche de la zone de vue.
     * @param right Coordonnée droite de la zone de vue.
     * @param bottom Coordonnée basse de la zone de vue.
     * @param top Coordonnée haute de la zone de vue.
     * @param zNear Distance vers l'avant du plan de troncation.
     * @param zFar Distance vers l'arrière du plan de troncation.
     * @return La matrice de projection orthographique.
     */
    static Matrix4x4 ortho(float left, float right, float bottom, float top, float zNear, float zFar);
};
