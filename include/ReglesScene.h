#ifndef SOKOBAN_Regles_SCENE_H
#define SOKOBAN_Regles_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"

#include <vector>
#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>

namespace sokoban {
/**
 * @class ReglesScene
 * 
 * @brief page contenant les regles du jeu
 */
class ReglesScene : public Scene {
    private:
        ChangementScene& manager;

        sf::Font police;
        sf::Text titre;

        std::vector<sf::Text> txtRegle;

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
         * @brief Construit les Regles 
         * 
         * @param m changeur de scene
         */
        ReglesScene(ChangementScene& m);

        /**
         * @brief Gère la navigation dans le Regles 
         * 
         * @param event evenement détecté sur la page
         */
        void gererEvenement(sf::Event& event) override;

        /**
         * @brief Peut servir pour des animations de texte
         */
        void mettreAJour() override;

        /**
         * @brief Dessine les textes du Regles dans la fenêtre
         * 
         * @param window fenetre du jeu
         */
        void dessiner(sf::RenderWindow& window) override;
    };

} 

#endif