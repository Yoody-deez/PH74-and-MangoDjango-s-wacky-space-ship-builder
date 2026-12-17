#pragma once
#include <string>
#include <map>

using namespace std;

/**
 * @brief Représente les paramètres du moteur sous forme de paires clé-valeur. Les clés et les valeurs sont des chaînes de caractères.
 */
class Settings {
public:
    map<string, string> data; // Dictionnaire pour stocker les paramètres sous forme de paires clé-valeur.

    /**
     * @brief Charge les paramètres d'un fichier texte au format clé=valeur.
     * @param filePath Chemin du fichier de configuration à lire.
     * @return false en cas d'échec d'ouverture, true à la fin de la lecture.
     * @note Les clés lues remplacent les valeurs correspondantes. Les autres clés en mémoire sont conservées.
     */
    bool load(const string& filePath);

    /**
     * @brief Écrit les paramètres dans un fichier texte, à raison d'une paire clé=valeur par ligne.
     * @param filePath Chemin du fichier à créer ou à remplacer.
     * @return false en cas d'échec d'ouverture, true après la tentative d'écriture.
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