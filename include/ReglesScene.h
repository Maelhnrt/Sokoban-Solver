#ifndef SOKOBAN_Regles_SCENE_H
#define SOKOBAN_Regles_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"

#include <vector>
#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>

namespace sokoban {

class ReglesScene : public Scene {
    private:
        ChangementScene& manager;

        sf::Font police;
        sf::Text titre;

        std::vector<sf::Text> txtRegle;
        
        sf::Text txtBouton;
        sf::RectangleShape boutonRetour;

        /**
         * Texture du jeu
         */
        sf::Texture m_texPlayer;
        sf::Texture m_texBox;
        sf::Texture m_texGoal;
        sf::Texture m_texCrate_Goal;
        sf::Texture m_texWall;

        std::vector<sf::Sprite> spritesRegle;

    public:
        /**
         * Construit les Regles 
         */
        ReglesScene(ChangementScene& m);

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