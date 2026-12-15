#pragma once
#include <string>
#include "settings.h"

using namespace std;

/**
 * @brief Classe singleton représentant le moteur du jeu.
 */
class Engine {
private:
    bool isRunning;
    Settings settings;

    /**
     * @brief Crée une instance unique de la classe Engine.
     */
    Engine();

    /**
     * @brief Détruit l'instance unique de la classe Engine.
     */
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

public:
    /**
     * @brief Renvoie l'instance unique de la classe Engine.
     * 
     * @return Instance unique du moteur de jeu.
     */
    static Engine& getInstance();

    /**
     * @brief Initialise le moteur avec les paramètres spécifiés.
     * 
     * @param configPath Chemin vers le fichier de configuration.
     */
    void init(const string& configPath);

    /**
     * @brief Démarre la boucle principale du moteur.
     */
    void run();

    /**
     * @brief Arrête le moteur et la boucle principale.
     */
    void stop();

    /**
     * @brief Récupère les paramètres du moteur.
     * 
     * @return Référence aux paramètres du moteur.
     */
    Settings& getSettings();

    /**
     * @brief Sauvegarde les paramètres du moteur dans un fichier.
     * 
     * @param configPath Chemin vers le fichier de configuration.
     */
    void saveSettings(const string& configPath);

    /**
     * @brief Vérifie si le moteur est en cours d'exécution.
     * 
     * @return true si le moteur est en cours d'exécution, false sinon.
     */
    bool getIsRunning() const;
};