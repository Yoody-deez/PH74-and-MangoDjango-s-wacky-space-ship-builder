#pragma once
#include <string>
#include "resource.h"
#include "stb_truetype.h"

using namespace std;

/**
 * @brief Représente une police TrueType dont les glyphes sont regroupés dans une texture OpenGL pour le rendu du texte.
 */
class Font : public Resource {
private:
    unsigned char* ttfBuffer;
    stbtt_fontinfo fontInfo;
    stbtt_bakedchar cdata[224];
    unsigned int atlasTextureID;
    int atlasWidth;
    int atlasHeight;

public:
    /**
     * @brief Charge un fichier de police et génère l'atlas de ses glyphes.
     * @param path Chemin du fichier de police TrueType.
     */
    Font(const string& path);

    /**
     * @brief Libère les données de la police et supprime la texture OpenGL de l'atlas.
     */
    ~Font() override;

    /**
     * @brief Lie la texture de l'atlas à l'unité de texture OpenGL active.
     */
    void bindAtlas() const;

    /**
     * @brief Donne accès aux métriques utilisées pour placer et dessiner les glyphes de l'atlas.
     * @return Pointeur vers le tableau interne de 224 entrées, prévues pour les codes de caractères 32 à 255.
     */
    void unbindAtlas() const;

    /**
     * @brief Donne accès aux métriques utilisées pour placer et dessiner les glyphes de l'atlas.
     * @return Pointeur vers le tableau interne de 224 entrées, prévues pour les codes de caractères 32 à 255.
     */
    const stbtt_bakedchar* getBakedChars() const;

    /**
     * @brief Vérifie si les données de la police ont été chargées et initialisées.
     * @return true si les données sont disponibles, false sinon.
     * @note Un atlas partiellement rempli peut aussi donner true.
     */
    bool isLoaded() const;
};