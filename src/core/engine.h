#pragma once
#include <string>
#include "settings.h"

using namespace std;

struct SDL_Window;
class ShaderProgram;

/**
 * @brief Représente le moteur du jeu. Son instance unique conserve les paramètres du moteur et son état d'exécution.
 */
class Engine {
private:
    bool isRunning;
    Settings settings;

    /**
     * @brief Construit le moteur à l'état arrêté.
     */
    Engine();

    /**
     * @brief Arrête le moteur lors de sa destruction.
     */
    ~Engine();

    /**
     * @brief Interdit la création d'un moteur par copie.
     */
    Engine(const Engine&) = delete;

    /**
     * @brief Interdit l'affectation d'un moteur par copie.
     */
    Engine& operator=(const Engine&) = delete;

public:
    /**
     * @brief Donne accès à l'instance unique du moteur de jeu.
     * @return Référence à cette instance.
     */
    static Engine& getInstance();

    /**
     * @brief Tente de charger les paramètres de configuration, puis marque le moteur comme actif.
     * @param configPath Chemin du fichier de configuration à lire.
     */
    void init(const string& configPath);

    /**
     * @brief Exécute la boucle principale du moteur. À chaque itération, traite les événements SDL, met à jour la scène active et affiche son rendu.
     * @param sdlWin Pointeur vers la fenêtre SDL dans laquelle afficher le rendu.
     * @param shaderProgram Programme de shaders auquel transmettre la projection orthographique de l'interface.
     * @param logicalWidth Largeur logique de l'interface, strictement positive.
     * @param logicalHeight Hauteur logique de l'interface, strictement positive.
     * @note Les dimensions logiques restent fixes lorsque la fenêtre change de taille. Les positions de la souris transmises à l'interface sont converties dans ce repère.
     * @note Un pointeur de fenêtre nul ou une dimension logique inférieure ou égale à zéro provoque l'arrêt du moteur avant l'entrée dans la boucle.
     */
    void run(SDL_Window* sdlWin, ShaderProgram& shaderProgram, int logicalWidth, int logicalHeight);

    /**
     * @brief Demande l'arrêt de la boucle principale en marquant le moteur comme arrêté.
     * @note La boucle se termine au prochain contrôle de l'état du moteur. Le message d'arrêt est affiché uniquement si le moteur était actif.
     */
    void stop();

    /**
     * @brief Donne accès aux paramètres du moteur pour les consulter ou les modifier.
     * @return Référence modifiable aux paramètres du moteur.
     */
    Settings& getSettings();

    /**
     * @brief Demande la sauvegarde des paramètres actuels du moteur.
     * @param configPath Chemin du fichier de configuration à écrire.
     */
    void saveSettings(const string& configPath);

    /**
     * @brief Indique l'état d'exécution enregistré par le moteur.
     * @return true si le moteur est marqué comme actif, false sinon.
     */
    bool getIsRunning() const;
};