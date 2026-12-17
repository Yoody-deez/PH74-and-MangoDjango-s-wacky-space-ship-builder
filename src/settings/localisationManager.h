#pragma once
#include <unordered_map>
#include <string>

using namespace std;

/**
 * @brief Gère la langue active du jeu et fournit les textes traduits à partir de leurs clés. Une seule instance partage les traductions entre les scènes.
 */
class LocalisationManager
{
private:
    unordered_map<string, string> translations;
    string currentLanguage;

    /**
     * @brief Sélectionne le français par défaut et tente de charger ses traductions.
     */
    LocalisationManager();

    /**
     * @brief Détruit le gestionnaire et son dictionnaire de traductions.
     */
    ~LocalisationManager();

    /**
     * @brief Interdit de créer un gestionnaire de localisation par copie.
     */
    LocalisationManager(const LocalisationManager&) = delete;

    /**
     * @brief Interdit l'affectation par copie du gestionnaire de localisation.
     */
    LocalisationManager& operator=(const LocalisationManager&) = delete;

public:

    /**
     * @brief Donne accès à l'instance unique du gestionnaire de localisation.
     * @return Référence à cette instance.
     */
    static LocalisationManager& getInstance();

    /**
     * @brief Sélectionne une langue et charge les traductions trouvées dans son fichier XML.
     * @param language Code de langue, par exemple fr ou en. Le code est converti en minuscules.
     * @return false en cas d'échec d'ouverture du fichier, true après le traitement de son contenu.
     * @note Un fichier ouvert qui contient zéro entrée reconnue donne aussi true.
     */
    bool setLanguage(const string& language);

    /**
     * @brief Recherche un texte dans les traductions de la langue active.
     * @param key Identifiant du texte à traduire.
     * @return Le texte traduit, ou la clé entre crochets si elle est absente.
     */
    string getTranslation(const string& key) const;
};