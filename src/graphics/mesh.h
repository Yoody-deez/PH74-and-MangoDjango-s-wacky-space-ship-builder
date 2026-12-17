#pragma once
#include <glad/gl.h>
#include <vector>
#include <string>

using namespace std;

/**
 * @brief Représente un sommet avec sa position 3D, ses coordonnées de texture UV et son vecteur normal.
 */
struct Vertex {
    float position[3];
    float texCoords[2];
    float normal[3];
};

/**
 * @brief Représente un maillage triangulaire. Il conserve ses sommets en mémoire et gère les objets OpenGL utilisés pour les dessiner.
 */
class Mesh {
private:
    GLuint VAO = 0, VBO = 0;
    int vertexCount = 0;
    vector<Vertex> rawVertices;

    /**
     * @brief Conserve les sommets en mémoire, les transfère au GPU et configure leurs attributs OpenGL.
     * @param vertices Sommets à transférer, dans l'ordre où ils seront dessinés.
     */
    void uploadToGPU(const vector<Vertex>& vertices);

public:

    /**
     * @brief Crée un maillage vide.
     */
    Mesh();

    /**
     * @brief Charge les sommets d'un fichier OBJ et prépare le maillage pour le rendu.
     * @param path Chemin du fichier OBJ à charger.
     * @note Le chargeur attend des faces triangulaires avec des indices positifs.
     */
    explicit Mesh(const string& path);

    /**
     * @brief Crée un carré centré à l'origine dans le plan XZ et composé de deux triangles.
     * @param halfSize Demi-longueur d'un côté du carré.
     * @param uvRepeat Borne supérieure des coordonnées U et V. Avec une texture en mode répétition, cette valeur donne le nombre de répétitions sur chaque axe.
     * @return Le maillage du carré, prêt à être dessiné.
     */
    static Mesh makeQuad(float halfSize, float uvRepeat);

    /**
     * @brief Construit le maillage en récupérant les sommets et les ressources OpenGL d'un autre maillage.
     * @param other Maillage source dont les données et les ressources sont transférées.
     */
    Mesh(Mesh&& other) noexcept;

    /**
     * @brief Remplace les données et les ressources OpenGL du maillage par celles d'un autre maillage.
     * @param other Maillage source dont les données et les ressources sont transférées.
     * @return Référence au maillage qui reçoit les ressources.
     */
    Mesh& operator=(Mesh&& other) noexcept;

    /**
     * @brief Donne accès aux sommets conservés en mémoire.
     * @return Référence constante au tableau de sommets du maillage.
     */
    const vector<Vertex>& getVertices() const;

    /**
     * @brief Dessine les sommets par groupes de trois lorsque le maillage dispose d'un tableau de sommets OpenGL.
     */
    void draw() const;

    /**
     * @brief Supprime le tampon de sommets et le tableau de sommets OpenGL du maillage.
     */
    ~Mesh();
};