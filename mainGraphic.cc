#include <iostream>
#include <vector>
#include <string>

#include "include/MenuScene.h"
#include "include/ChangementScene.h"
#include "include/AffichageGraphique.h"
#include "include/ChargeurNiveau.h"
#include "include/Level.h"
#include "include/Etat.h"
#include "include/SelectionNiveauScene.h"
#include "include/ReglesScene.h"

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>

namespace sokoban {
    int mainGraphic(){
        Level level;
        Etat etat;
        ChangementScene changeurScene;
        /**
         * Menu
         */
        std::vector<SceneType> typeOption = {SceneType::Jeu, SceneType::Niveau, SceneType::Regles, SceneType::Score, SceneType::Quitter};
        std::vector<std::string> nomOption = {"Jouer", "Niveaux", "Regles", "Score", "Quitter"};
        MenuScene menu(nomOption, typeOption, changeurScene); 
        SelectionNiveauScene selection(changeurScene);
        /**
         * Regles
         */
        ReglesScene regles(changeurScene);

        try {
            ChargeurNiveau::charger("./Niveau/00.txt", level, etat);
        } catch (const std::exception& e) {
            std::cerr << "Erreur chargement niveau : " << e.what() << "\n";
            return 1;
        }
        
        const int tileSize = 32;
        const unsigned int widthPx = static_cast<unsigned int>(level.getWidth() * tileSize);
        const unsigned int heightPx = static_cast<unsigned int>(level.getHeight() * tileSize);

        sf::RenderWindow fenetreJeu(
            sf::VideoMode(800, 600),
            "SOKOBAN - Test Niveau",
            sf::Style::Titlebar | sf::Style::Close
        );
        fenetreJeu.setFramerateLimit(60);

        AffichageGraphique gfx;
        gfx.setWindow(&fenetreJeu);
        gfx.setTileSize(tileSize);

        if (!gfx.chargerRessources("./asset/graphics")) {
            std::cerr << "Erreur : impossible de charger les textures SFML.\n";
            return 1;
        }

        sf::Event ev;
        /**
         * Boucle principale du jeu
         */
        while(fenetreJeu.isOpen()){
            /**
             * Récuperer scène actuelle
             */
            SceneType typeCourant = changeurScene.getSceneCurr();

            /**
             * Gestion des évenements
             */
            while(fenetreJeu.pollEvent(ev)){

                if(ev.type == sf::Event::Closed){
                    fenetreJeu.close();
                }
                if (typeCourant == SceneType::Menu) {
                    menu.gererEvenement(ev);
                } else if (typeCourant == SceneType::Niveau) {
                    selection.gererEvenement(ev);
                } else if(typeCourant == SceneType::Regles){
                    regles.gererEvenement(ev);
                }
               if (typeCourant == SceneType::Quitter) {
                    fenetreJeu.close();
                }
            }
            
            fenetreJeu.clear();
            
            // On dessine la scène active
            if (typeCourant == SceneType::Menu) {
                menu.dessiner(fenetreJeu);
            } else if (s == SceneType::Niveau) {
                selection.mettreAJour();
                selection.dessiner(fenetreJeu);
            } else if (s == SceneType::Score) { 
                score.mettreAJour();
                score.dessiner(fenetreJeu);
            } else if (s == SceneType::Jeu) {
                if (jeu) jeu->dessiner(fenetreJeu);
            }

            fenetreJeu.display();
        }
        return 0;
    }
}


int main(){
    return sokoban::mainGraphic();
}