#include <iostream>
#include <optional>

#include "../include/MenuScene.h"
#include "../include/ChangementScene.h"
#include "../include/AffichageGraphique.h"

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>

namespace sokoban {
    int mainGraphic(){
        sf::RenderWindow fenetreJeu(sf::VideoMode(800, 600), "SOKOBAN", sf::Style::Titlebar | sf::Style::Close);
        fenetreJeu.setFramerateLimit(60);
        ChangementScene manager; 
        std::vector<std::string> options = {"JOUER", "NIVEAUX", "REGLES", "SCORE", "QUITTER"};
        std::vector<SceneType> ordreOpt = {SceneType::Jeu, SceneType::Niveau, SceneType::Regles, SceneType::Score, SceneType::Quitter};

        sf::Event ev;

        MenuScene menu(options, ordreOpt, manager);

        /**
         * Boucle principale du jeu
         */
        while(fenetreJeu.isOpen()){
            /**
             * Gestion des évenement
             */
            while(fenetreJeu.pollEvent(ev)){
                menu.gererEvenement(ev);
                if(ev.type == sf::Event::Closed){
                    fenetreJeu.close();
                }
            }
            fenetreJeu.clear();
            menu.dessiner(fenetreJeu);
            fenetreJeu.display();
            
        }
        return 0;
    }
}
int main(){
    return sokoban::mainGraphic();
}