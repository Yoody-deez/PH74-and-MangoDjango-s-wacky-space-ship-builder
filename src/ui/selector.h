#pragma once
#include <vector>
#include <string>
#include "../system/event.h"
#include "visualControl.h"
#include "label.h"
#include "../graphics/font.h"

using namespace std;

/**
 * @brief Représente un sélecteur qui affiche une option et permet de parcourir une liste dans les deux sens.
 */
class Selector : public VisualControl {
private:
    vector<string> options;
    int currentIndex;
    Vector2 posRef;
    Vector2 sizeRef;
    Label optionLabel;

public:
    /**
     * @brief Initialise le sélecteur et affiche la première option lorsque la liste contient des éléments.
     * @param optionTexts Textes des options, dans leur ordre de navigation.
     * @param f Pointeur vers la police du libellé.
     * @param pos Position initiale du libellé et de la zone de clic.
     * @param s Largeur et hauteur de la zone de clic.
     */
    Selector(const vector<string>& optionTexts, Font* f, Vector2 pos, Vector2 s);

    /**
     * @brief Détruit le sélecteur et son libellé.
     */
    ~Selector();

    /**
     * @brief Renvoie l'indice mémorisé par le sélecteur.
     * @return L'indice courant, à partir de 0 pour une option sélectionnée.
     * @note Un clic dans la moitié gauche d'un sélecteur sans options peut produire l'indice -1.
     */
    int getCurrentIndex() const;

    /**
     * @brief Sélectionne l'option demandée et actualise le libellé lorsque la liste contient des éléments.
     * @param index Indice de l'option à sélectionner. Un indice hors limites sélectionne la première option lorsque la liste est non vide.
     */
    void setCurrentIndex(int index);

    /**
     * @brief Remplace la liste des options et actualise le libellé si la nouvelle liste contient des éléments.
     * @param newItems Nouveaux textes d'options, dans leur ordre de navigation.
     * @note Pour une liste non vide, un indice supérieur ou égal à sa taille ramène la sélection à la première option.
     */
    void setItems(const vector<string>& newItems);

    /**
     * @brief Passe à l'option précédente lors d'un clic à gauche ou à la suivante lors d'un clic à droite, avec retour à l'autre extrémité de la liste.
     * @param e Événement de souris à vérifier.
     * @note La zone de clic utilise la position et les dimensions passées au constructeur.
     */
    void onEvent(Event e);

    /**
     * @brief Dessine le libellé de l'option lorsque la liste contient des éléments.
     */
    void render() override;
};