#pragma once
#include <vector>
#include "Event.h"

using namespace std;

/**
 * @brief Gère les abonnements des observateurs et leur transmet les événements dans l'ordre d'inscription.
 */
class EventManager {
private:
    vector<EventObserver*> observers;

public:
    /**
     * @brief Inscrit un observateur si son pointeur est non nul et qu'il est absent de la liste.
     * @param obs Pointeur vers l'observateur à inscrire. L'appelant gère la durée de vie de l'observateur.
     */
    void attach(EventObserver* obs);

    /**
     * @brief Retire un observateur de la liste des abonnés.
     * @param obs Pointeur vers l'observateur à désinscrire.
     */
    void detach(EventObserver* obs);

    /**
     * @brief Appelle onEvent sur les observateurs inscrits au début de la notification.
     * @param e Événement à transmettre à chaque observateur.
     * @note Les inscriptions et désinscriptions effectuées pendant un appel à onEvent prennent effet pour les prochaines notifications.
     */
    void notify(Event e);
};