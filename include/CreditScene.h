#ifndef SOKOBAN_Credit_SCENE_H
#define SOKOBAN_Credit_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"

#include <vector>
#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>

namespace sokoban {
/**
 * @class CreditScene
 * @brief Classe de l'affichage de la scene des credits
 */
class CreditScene : public Scene {
    private:
        ChangementScene& manager;

        sf::Font police;
        sf::Text titre;

        std::vector<sf::Text> txtCredit;

    public:
        /**
         * @brief construit les credits
         */
        CreditScene(ChangementScene& m);

        /**
         * @brief gere les evenement dans les credit (retour au menu)
         */
        void gererEvenement(sf::Event& event) override;

        /**
         * @brief non utile ici
         */
        void mettreAJour() override;

        /**
         * @brief Dessine les credit dans la fenetre du jeu
         */
        void dessiner(sf::RenderWindow& window) override;
    };

} 

#endif