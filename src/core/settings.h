#pragma once
#include <string>
#include <map>

using namespace std;

/**
 * @brief Classe représentant les paramètres de configuration du moteur.
 */
class Settings {
public:
    map<string, string> data; // Dictionnaire pour stocker les paramètres sous forme de paires clé-valeur.

    /**
     * @brief Charge les paramètres depuis un fichier.
     * @param filePath Chemin vers le fichier de configuration.
     * @return true si le chargement a réussi, false sinon.
     */
    bool load(const string& filePath);

    /**
     * @brief Sauvegarde les paramètres dans un fichier.
     * @param filePath Chemin vers le fichier de sauvegarde.
     * @return true si la sauvegarde a réussi, false sinon.
     */
    bool save(const string& filePath);

    /**
     * @brief Récupère la valeur d'un paramètre à partir d'une clé.
     * @param key Clé du paramètre.
     * @param defaultValue Valeur par défaut si la clé n'existe pas.
     * @return La valeur du paramètre ou la valeur par défaut.
     */
    string get(const string& key, const string& defaultValue = "") const;

    /**
     * @brief Définit la valeur d'un paramètre à partir d'une clé.
     * @param key Clé du paramètre.
     * @param value Valeur à définir.
     */
    void set(const string& key, const string& value);
};