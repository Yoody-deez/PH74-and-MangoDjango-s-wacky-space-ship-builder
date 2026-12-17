#pragma once

/**
 * @brief Représente un vecteur à trois composantes, sur les axes X, Y et Z.
 */
struct Vector3 {
    float x;
    float y;
    float z;

    /**
     * @brief Initialise les trois composantes du vecteur.
     * @param xCoord Composante X initiale, égale à 0 par défaut.
     * @param yCoord Composante Y initiale, égale à 0 par défaut.
     * @param zCoord Composante Z initiale, égale à 0 par défaut.
     */
    Vector3(float xCoord = 0.0f, float yCoord = 0.0f, float zCoord = 0.0f);
};