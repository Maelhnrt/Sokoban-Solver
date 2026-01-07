#ifndef SOKOBAN_MENU_SCENE_H
#define SOKOBAN_MENU_SCENE_H

#include "Scene.h"
#include <vector>
#include <SFML/Graphics.hpp>


namespace sokoban {

class MenuScene : public Scene {
private:
    sf::Font police;
    sf::Text titre;
    std::vector<sf::Text> options;
    int optionSelectionnee = 0; // 0: Jouer, 1: Instructions, 2: Quitter

public:
    MenuScene();

    /**
     * Gère la navigation dans le menu 
     */
    void gererEvenement(sf::Event& event) override;

    /**
     * Peut servir pour des animations de texte
     */
    void mettreAJour() override;

    /**
     * Dessine les textes du menu dans la fenêtre
     */
    void dessiner(sf::RenderWindow& window) override;
};

} 

#endif