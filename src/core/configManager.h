#pragma once
#include <string>

using namespace std;

/**
 * @brief Centralise les réglages du jeu et permet de les charger ou de les sauvegarder dans un fichier XML.
 */
class ConfigManager {
private:
    int languageIndex;
    int resolutionIndex;
    bool fullscreen;
    bool vsync;
    float mouseSensitivity;
    float fov;

    /**
     * @brief Initialise les réglages du jeu à leurs valeurs par défaut.
     */
    ConfigManager();

    /**
     * @brief Extrait le texte compris entre les balises d'ouverture et de fermeture.
     * @param line Ligne dans laquelle chercher les balises.
     * @param tag Nom de la balise, sans les chevrons.
     * @return Le texte extrait, ou une chaîne vide si l'une des balises est absente.
     */
    string extractTagValue(const string& line, const string& tag);

public:
    /**
     * @brief Donne accès à l'instance partagée du gestionnaire de configuration.
     * @return Référence à cette instance.
     */
    static ConfigManager& getInstance();

    /**
     * @brief Met à jour les réglages à partir d'un fichier XML.
     * @param filepath Chemin du fichier de configuration à lire.
     * @return true après le chargement, false en cas d'échec d'ouverture.
     * @note Les réglages absents ou vides conservent leur valeur actuelle. Une valeur numérique invalide ou hors plage peut provoquer une exception.
     */

    bool loadFromFile(const string& filepath);
    
    /**
     * @brief Écrit les réglages actuels dans un fichier XML.
     * @param filepath Chemin du fichier de configuration à écrire.
     */
    void saveToFile(const string& filepath);

    /**
     * @brief Indique la langue sélectionnée dans les réglages.
     * @return L'indice de la langue sélectionnée.
     */
    int getLanguageIndex() const;

    /**
     * @brief Enregistre le choix de langue dans les réglages.
     * @param val Indice de la langue à sélectionner.
     */
    void setLanguageIndex(int val);

    /**
     * @brief Indique la résolution sélectionnée dans les réglages.
     * @return L'indice de la résolution sélectionnée.
     */
    int getResolutionIndex() const;

    /**
     * @brief Enregistre le choix de résolution dans les réglages.
     * @param val Indice de la résolution à sélectionner.
     */
    void setResolutionIndex(int val);

    /**
     * @brief Indique si le mode plein écran est activé dans les réglages.
     * @return true pour le plein écran, false pour le mode fenêtré.
     */
    bool isFullscreen() const;

    /**
     * @brief Définit le mode d'affichage dans les réglages.
     * @param val true pour le plein écran, false pour le mode fenêtré.
     */
    void setFullscreen(bool val);

    /**
     * @brief Indique si la synchronisation verticale est activée dans les réglages.
     * @return true si la synchronisation verticale est activée, false sinon.
     */
    bool isVsync() const;

    /**
     * @brief Définit l'état de la synchronisation verticale dans les réglages.
     * @param val true pour l'activer, false pour la désactiver.
     */
    void setVsync(bool val);

    /**
     * @brief Renvoie le réglage de sensibilité de la souris.
     * @return La valeur de sensibilité enregistrée.
     */
    float getMouseSensitivity() const;

    /**
     * @brief Met à jour le réglage de sensibilité de la souris.
     * @param val Nouvelle valeur de sensibilité.
     */
    void setMouseSensitivity(float val);

    /**
     * @brief Renvoie l'angle du champ de vision vertical utilisé pour la projection 3D.
     * @return L'angle en degrés.
     */
    float getFov() const;

    /**
     * @brief Définit l'angle du champ de vision vertical dans les réglages.
     * @param val Nouvel angle en degrés.
     */
    void setFov(float val);
};