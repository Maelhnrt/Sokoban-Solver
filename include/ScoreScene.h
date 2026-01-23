#ifndef SCORE_SCENE_H
#define SCORE_SCENE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Scene.h"
#include "ChangementScene.h"

namespace sokoban {
/**
 * @class ScoreScene
 * 
 * @brief Scene sur laquelle figure les meilleurs scores du joueur
 * le joueur peut remettre a 0 ses scores sur cette page
 */
class ScoreScene : public Scene {
    public:
        /**
         * @brief Creer la scene des scores
         * 
         * @param m changeur de scene
         */
        ScoreScene(ChangementScene& m);
        /**
         * @brief Gere les evenements sur la page
         * 
         * @param event evenement detecté sur la page
         */
        void gererEvenement(sf::Event& event) override;
        /**
         * @brief met à jour l'affichage sur la page 
         */
        void mettreAJour() override;
        /**
         * @brief dessine les éléments a afficher sur la page
         * 
         * @param window fenetre du jeu
         */
        void dessiner(sf::RenderWindow& window) override;

    private:
        /**
         * @brief charge les meilleurs scores du joueur
         */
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