#pragma once
#include <string>

using namespace std;

/**
 * @brief Classe de base des ressources graphiques. Elle conserve le titre associé à la ressource.
 */
class Resource {
protected:
    string title;

public:
    /**
     * @brief Initialise le titre de la ressource.
     * @param t Titre à associer à la ressource.
     */
    Resource(const string& t);

    /**
     * @brief Permet de détruire une ressource dérivée à partir d'un pointeur vers Resource.
     */
    virtual ~Resource();

    /**
     * @brief Renvoie le titre associé à la ressource.
     * @return Une copie du titre.
     */
    string getTitle() const;
};