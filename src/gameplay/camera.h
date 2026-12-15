#pragma once

using namespace std;

/** 
 * @brief Gère la position et l'orientation de la caméra dans le monde 3D. La matrice de vue exprime les coordonnées du monde du point de vue de la caméra, pour que la scène soit affichée depuis sa position.
 */
class Camera {
private:
    float posX, posY, posZ;
    float yaw, pitch; // yaw tourne le regard à gauche ou à droite autour de l'axe Y. pitch incline le regard vers le haut ou le bas. Les deux sont en degrés.
    
    float sensitivity;

    float viewMatrix[16];
    bool isDirty; // Vrai si la position ou l'orientation a changé depuis le dernier calcul. getViewMatrix recalcule alors la matrice au moment où le rendu la demande.

    /** 
     * @brief Remplit une matrice 4 × 4 avec la matrice identité.
     * @param m Pointeur vers la matrice à initialiser.
     */
    void identity(float* m);

    /** 
     * @brief Calcule la matrice de vue en fonction de la position et de l'orientation de la caméra.
     */
    void computeViewMatrix();

    /** 
     * @brief Observe le triangle ABC et le point P de dessus, dans le plan XZ.
     * @param px Coordonnée X du point P.
     * @param pz Coordonnée Z du point P.
     * @param ax Coordonnée X du sommet A.
     * @param az Coordonnée Z du sommet A.
     * @param bx Coordonnée X du sommet B.
     * @param bz Coordonnée Z du sommet B.
     * @param cx Coordonnée X du sommet C.
     * @param cz Coordonnée Z du sommet C.
     * @param u Référence au poids associé au sommet A.
     * @param v Référence au poids associé au sommet B.
     * @param w Référence au poids associé au sommet C.
     * @return true si le point est à l'intérieur du triangle ou sur un bord.
     * @note Si le triangle projeté est presque aplati, renvoie false avant la division.
     */
    bool getBarycentric(float px, float pz, float ax, float az, float bx, float bz, float cx, float cz, float& u, float& v, float& w);

public:
    /** 
     * @brief Constructeur de la classe Camera.
     * @param startX Coordonnée X de la position initiale.
     * @param startY Coordonnée Y de la position initiale.
     * @param startZ Coordonnée Z de la position initiale.
     */
    Camera(float startX, float startY, float startZ)
        : posX(startX), posY(startY), posZ(startZ), yaw(-90.0f), pitch(0.0f),
          sensitivity(0.1f), isDirty(true) {
        identity(viewMatrix);
    }

    /** 
     * @brief Convertit le déplacement relatif de la souris en rotation du regard.
     * @param xOffset Déplacement horizontal de la souris.
     * @param yOffset Déplacement vertical de la souris.
     * @note Limite l'inclinaison à ±89° pour éviter un regard parfaitement vertical,
     *       où le calcul de la direction droite deviendrait instable.
     */
    void processMouse(float xOffset, float yOffset);

    /** 
     * @brief Définit la position de la caméra.
     * @param x Coordonnée X de la nouvelle position.
     * @param y Coordonnée Y de la nouvelle position.
     * @param z Coordonnée Z de la nouvelle position.
     */
    void setPosition(float x, float y, float z);

    /** 
     * @brief Renvoie l'angle de rotation autour de l'axe Y.
     * @return L'angle de rotation en degrés.
     */
    float getYaw() const;

    /** 
     * @brief Renvoie la matrice de vue.
     * @return Pointeur vers la matrice de vue.
     */
    const float* getViewMatrix();

    /** 
     * @brief Renvoie la composante X de la direction du regard.
     * @return La composante X de la direction du regard.
     */
    float getFrontX() const;

    /** 
     * @brief Renvoie la composante Y de la direction du regard.
     * @return La composante Y de la direction du regard.
     */
    float getFrontY() const ;

    /** 
     * @brief Renvoie la composante Z de la direction du regard.
     * @return La composante Z de la direction du regard.
     */
    float getFrontZ() const;

    /** 
     * @brief Renvoie la coordonnée X de la position de la caméra.
     * @return La coordonnée X de la position de la caméra.
     */
    float getX() const;

    /** 
     * @brief Renvoie la coordonnée Y de la position de la caméra.
     * @return La coordonnée Y de la position de la caméra.
     */
    float getY() const;

    /** 
     * @brief Renvoie la coordonnée Z de la position de la caméra.
     * @return La coordonnée Z de la position de la caméra.
     */
    float getZ() const;
};