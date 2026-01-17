#ifndef SOKOBAN_Credit_SCENE_H
#define SOKOBAN_Credit_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"

#include <vector>
#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>

namespace sokoban {

class CreditScene : public Scene {
    private:
        ChangementScene& manager;

        sf::Font police;
        sf::Text titre;

        std::vector<sf::Text> txtCredit;

    public:
        /**
         * Construit les Regles 
         */
        CreditScene(ChangementScene& m);

        /**
         * Gère la navigation dans le Regles 
         */
        void gererEvenement(sf::Event& event) override;

        /**
         * Peut servir pour des animations de texte
         */
        void mettreAJour() override;

        /**
         * Dessine les textes du Regles dans la fenêtre
         */
        void dessiner(sf::RenderWindow& window) override;
    };

} 

#endif