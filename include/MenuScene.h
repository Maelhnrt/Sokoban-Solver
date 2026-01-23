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
     * @brief Construit un menu avec les differentes options en paramètre
     * 
     * @param opt tableau indiquant les nom a afficher sur les boutons du menu
     * @param optOrdre indique le nom des scenes vers lesquels les boutons pointent
     * @param m changeur de scene
     */
    MenuScene(std::vector<std::string> opt, std::vector<SceneType> optOrdre, ChangementScene& m);

    /**
     * @brief Gère la navigation dans le menu 
     */
    void gererEvenement(sf::Event& event) override;

    /**
     * @brief Peut servir pour des animations de texte
     */
    void mettreAJour() override;

    /**
     * @brief Dessine les textes du menu dans la fenêtre
     */
    void dessiner(sf::RenderWindow& window) override;
};

} 

#endif