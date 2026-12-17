#pragma once
#include <string>
#include <unordered_map>
#include "resource.h"

using namespace std;

/**
 * @brief Associe des titres à des ressources et gère la destruction des ressources enregistrées.
 */
class ResourceManager {
private:
    unordered_map<string, Resource*> resources;

public:
    /**
     * @brief Détruit toutes les ressources encore enregistrées dans le gestionnaire.
     */
    ~ResourceManager();

    /**
     * @brief Enregistre une ressource si le titre est libre.
     * @param title Titre sous lequel enregistrer la ressource.
     * @param res Pointeur vers la ressource. Le gestionnaire en prend la responsabilité si elle est ajoutée.
     */
    void add(const string& title, Resource* res);

    /**
     * @brief Recherche une ressource par son titre et tente de la convertir vers le type demandé.
     * @tparam T Type de pointeur attendu, par exemple Texture* ou Font*.
     * @param title Titre sous lequel la ressource est enregistrée.
     * @return Pointeur de type T vers la ressource, ou nullptr si le titre est absent ou que la conversion échoue.
     */
    template<typename T>
    T get(const string& title);

    /**
     * @brief Détruit la ressource associée au titre et retire son entrée si elle existe.
     * @param title Titre de la ressource à retirer.
     */
    void remove(const string& title);
};