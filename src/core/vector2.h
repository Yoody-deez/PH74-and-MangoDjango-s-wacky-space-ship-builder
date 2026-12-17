#pragma once

/**
 * @brief Représente un vecteur à deux composantes, sur les axes X et Y.
 */
struct Vector2 {
    float x;
    float y;

    /**
     * @brief Initialise les deux composantes du vecteur.
     * @param xCoord Composante X initiale, égale à 0 par défaut.
     * @param yCoord Composante Y initiale, égale à 0 par défaut.
     */
    Vector2(float xCoord = 0.0f, float yCoord = 0.0f);
};