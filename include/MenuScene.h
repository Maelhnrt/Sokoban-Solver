#ifndef SOKOBAN_MENU_SCENE_H
#define SOKOBAN_MENU_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"
#include "Progression.h"

#include <vector>
#include <SFML/Graphics.hpp>


namespace sokoban {

class MenuScene : public Scene {
private:
    ChangementScene& manager;
    Progression progression;

    sf::Font police;
    sf::Text titre;

    //boutons pour les options
    std::vector<sf::RectangleShape> boutons;
    std::vector<sf::Text> options;
    
    //indique l'ordre pour le changeur de scene
    std::vector<SceneType> optOrdre;
public:
    /**
     * Construit un menu avec les differentes options en paramètre
     */
    MenuScene(std::vector<std::string> opt, std::vector<SceneType> optOrdre, ChangementScene& m);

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