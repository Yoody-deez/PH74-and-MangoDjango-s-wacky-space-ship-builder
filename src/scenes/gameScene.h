#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <memory>

#include "../system/scene.h"
#include "../graphics/mesh.h"
#include "../graphics/texture.h"
#include "../graphics/font.h"
#include "../ui/label.h"
#include "../../build/shaders/shader.h"
#include "../../build/shaders/shaderProgram.h"
#include "../gameplay/camera.h"
#include "../gameplay/joueur.h"
#include "../gameplay/platform.h"
#include "../gameplay/projectile.h"
#include "../gameplay/cannon.h"
#include "../gameplay/target.h"
#include "../gameplay/endPlatform.h"
#include "../levels/levelData.h"

using namespace std;

/**
 * @brief Gère le déroulement d'une partie en 3D, des commandes du joueur et des collisions jusqu'à l'affichage du niveau et de son interface.
 */
class GameScene : public Scene {
private:
    SDL_Window* m_sdlWin;
    ShaderProgram* shader2D;
    ShaderProgram shader3D;
    Shader vs3D;
    Shader fs3D;

    Player player;
    Camera camera;
    vector<Platform> platforms;
    vector<AABB> colliders;

    bool isRunning;
    bool sprintWasDown;
    bool jumpWasDown;
    Mesh groundMesh;
    Texture groundTexture;
    Mesh skyDomeMesh;
    Texture skyTexture;
    Mesh cubeMesh;

    Texture redTexture;
    Texture yellowTexture;
    Texture blueTexture;
    Texture purpleTexture;

    Mesh projectileMesh;
    Mesh cannonMesh;
    Mesh targetMesh;

    Texture blackTexture;
    EndPlatform endPlatform;

    vector<unique_ptr<Projectile>> projectiles;
    vector<Cannon> cannons;
    vector<Target> targets;

    float gravity;
    float fireCooldown;

    Label lblHp;
    Label lblAmmo;
    Label lblCrosshair;
    Label lblFps;

    int hp;
    int ammo;
    float fpsTimer;
    int frameCount;

    /**
     * @brief Initialise une matrice 4 × 4 à l'identité.
     * @param m Tableau de 16 valeurs qui reçoit la matrice.
     */
    void identity(float* m);

    /**
     * @brief Construit une matrice de translation 4 × 4.
     * @param m Tableau de 16 valeurs qui reçoit la matrice.
     * @param x Déplacement sur l'axe X.
     * @param y Déplacement sur l'axe Y.
     * @param z Déplacement sur l'axe Z.
     */
    void translation(float* m, float x, float y, float z);

    /**
     * @brief Construit une matrice de mise à l'échelle 4 × 4.
     * @param m Tableau de 16 valeurs qui reçoit la matrice.
     * @param sx Facteur d'échelle sur l'axe X.
     * @param sy Facteur d'échelle sur l'axe Y.
     * @param sz Facteur d'échelle sur l'axe Z.
     */
    void scale(float* m, float sx, float sy, float sz);

    /**
     * @brief Construit une matrice de rotation 4 × 4 autour de l'axe Y.
     * @param m Tableau de 16 valeurs qui reçoit la matrice.
     * @param angleRad Angle de rotation en radians.
     */
    void rotationY(float* m, float angleRad);

    /**
     * @brief Calcule le produit a × b de deux matrices 4 × 4 stockées par colonnes.
     * @param a Matrice de gauche du produit.
     * @param b Matrice de droite du produit.
     * @param result Tableau de 16 valeurs qui reçoit le produit.
     */
    void multiply(const float* a, const float* b, float* result);

    /**
     * @brief Construit la matrice de projection perspective utilisée pour le rendu 3D.
     * @param m Tableau de 16 valeurs qui reçoit la matrice.
     * @param fovDegrees Angle du champ de vision vertical, en degrés.
     * @param aspect Rapport entre la largeur et la hauteur de la zone d'affichage.
     * @param nearPlane Distance du plan de coupe proche.
     * @param farPlane Distance du plan de coupe lointain.
     */
    void perspective(float* m, float fovDegrees, float aspect, float nearPlane, float farPlane);

    /**
     * @brief Installe les éléments du niveau, replace le joueur et sa caméra, puis reconstruit les boîtes de collision du sol et des plateformes.
     * @param level Données du parcours, dont le point de départ, les plateformes, les cibles, les canons et la sortie.
     * @note Le chargement efface les projectiles en cours et verrouille la plateforme de sortie.
     */
    void loadLevel(LevelData level);
public:

    /**
     * @brief Initialise le joueur, la caméra, les ressources de rendu et les éléments de l'interface de jeu.
     * @param sdlWin Pointeur vers la fenêtre SDL utilisée pour le mode relatif de la souris et les dimensions du rendu.
     * @param uiShader Pointeur vers le programme de shaders de l'interface 2D.
     * @param gameFont Pointeur vers la police utilisée pour les textes de l'interface de jeu.
     */
    GameScene(SDL_Window* sdlWin, ShaderProgram* uiShader, Font* gameFont);

    /**
     * @brief Active le mode relatif de la souris et charge le premier niveau.
     */
    void load() override;

    /**
     * @brief Désactive le mode relatif de la souris à la sortie de la scène.
     */
    void unload() override;

    /**
     * @brief Lance un projectile dans la direction du regard lorsque le délai de tir est écoulé.
     * @note Le délai entre deux tirs du joueur est de 0,15 seconde.
     */
    void firePlayerShot();

    /**
     * @brief Déclenche une tentative de tir lors d'un appui sur le bouton gauche.
     * @param leftDown true si le bouton gauche vient d'être pressé, false sinon.
     */
    void onMouseClick(bool leftDown);

    /**
     * @brief Traite les commandes du joueur, met à jour les entités et vérifie les collisions et les conditions de fin du niveau.
     * @param dt Temps écoulé depuis la dernière mise à jour, en secondes.
     */
    void update(float dt) override;

    /**
     * @brief Oriente la caméra à partir du déplacement relatif de la souris.
     * @param xrel Composante horizontale du déplacement de la souris.
     * @param yrel Composante verticale du déplacement de la souris.
     */
    void onMouseMove(float xrel, float yrel);

    /**
     * @brief Dessine le monde en 3D depuis la caméra, puis superpose l'interface de jeu en 2D.
     */
    void render() override;
};