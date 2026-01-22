#ifndef SCORE_SCENE_H
#define SCORE_SCENE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Scene.h"
#include "ChangementScene.h"

namespace sokoban {

class ScoreScene : public Scene {
public:
    ScoreScene(ChangementScene& m);

    void gererEvenement(sf::Event& event) override;
    void mettreAJour() override;
    void dessiner(sf::RenderWindow& window) override;

private:
    void chargerMeilleursScores();

    ChangementScene& manager;
    sf::Font police;
    sf::Text titre;
    std::vector<sf::Text> lignesScores;
    
    sf::RectangleShape fondTitre;

    sf::RectangleShape rectBoutonReset_;
    sf::Text texteBoutonReset_;
};

} 

#endif