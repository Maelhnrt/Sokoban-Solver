#include <iostream>
#include <vector>
#include <string>
#include <memory>

#include "include/MenuScene.h"
#include "include/ChangementScene.h"
#include "include/AffichageGraphique.h"
#include "include/SelectionNiveauScene.h"
#include "include/ScoreScene.h"
#include "include/JeuScene.h"
#include "include/ReglesScene.h"
#include "include/EditeurNiveauScene.h"
#include "include/CreditScene.h"

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

namespace sokoban {
    int mainGraphic(){
        ChangementScene changeurScene;

        std::vector<SceneType> typeOption = {
            SceneType::Jeu, SceneType::Niveau, SceneType::Regles, SceneType::Score, SceneType::Editeur, SceneType::Credit, SceneType::Quitter
        };
        std::vector<std::string> nomOption = {"Jouer", "Niveaux", "Regles", "Score", "Editeur", "Credit", "Quitter"};

        sf::RenderWindow fenetreJeu(
            sf::VideoMode(1280, 720),
            "SOKOBAN",
            sf::Style::Titlebar | sf::Style::Close 
        );

        fenetreJeu.setFramerateLimit(60);
        MenuScene menu(nomOption, typeOption, changeurScene); 
        ScoreScene score(changeurScene);
        ReglesScene regles(changeurScene);
        EditeurNiveauScene editeur(changeurScene);
        CreditScene credit(changeurScene);
        SelectionNiveauScene selection(changeurScene, editeur);

        const int tileSize = 128;


        AffichageGraphique gfx;
        gfx.setWindow(&fenetreJeu);
        gfx.setTileSize(tileSize);

        if (!gfx.chargerRessources("./asset/graphics")) {
            std::cerr << "Erreur : impossible de charger les textures SFML.\n";
            return 1;
        }

        std::unique_ptr<JeuScene> jeu = nullptr;
        SceneType scenePrecedente = changeurScene.getSceneCurr();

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
                    break;
                }
                if (typeCourant == SceneType::Menu) {
                    menu.gererEvenement(ev);
                } else if (typeCourant == SceneType::Niveau) {
                    selection.gererEvenement(ev);
                } else if (typeCourant == SceneType::Score) { 
                    score.gererEvenement(ev);
                } else if (typeCourant == SceneType::Jeu) {
                    if (jeu) jeu->gererEvenement(ev);
                }else if (typeCourant == SceneType::Regles){
                    regles.gererEvenement(ev);
                }else if(typeCourant == SceneType::Editeur){
                    editeur.gererEvenement(ev);
                }else if(typeCourant == SceneType::Credit){
                    credit.gererEvenement(ev);
                }
                if (typeCourant == SceneType::Quitter) {
                    fenetreJeu.close();
                    return 0;
                }

                typeCourant = changeurScene.getSceneCurr();
            }

            if (scenePrecedente != SceneType::Jeu && changeurScene.getSceneCurr() == SceneType::Jeu) {
                int niveauChoisi = changeurScene.getNiveauSelect();
                bool estBonus = changeurScene.getEstBonus();
                std::string msg = estBonus ? " Bonus" : " Classique";
                std::cout << "CHARGEMENT DU NIVEAU : " << niveauChoisi << msg << "\n";
                jeu = std::make_unique<JeuScene>(niveauChoisi, changeurScene, gfx, fenetreJeu, estBonus);
            }

            if (scenePrecedente == SceneType::Jeu && changeurScene.getSceneCurr() != SceneType::Jeu) {
                jeu.reset();
            }

            scenePrecedente = changeurScene.getSceneCurr();
            
            if (changeurScene.getSceneCurr() == SceneType::Jeu && jeu) {
                jeu->mettreAJour();
            }

            fenetreJeu.clear();

            SceneType s = changeurScene.getSceneCurr();
            // On dessine la scène active
            if (s == SceneType::Menu) {
                menu.dessiner(fenetreJeu);
            } else if (s == SceneType::Niveau) {
                selection.mettreAJour();
                selection.dessiner(fenetreJeu);
            } else if (s == SceneType::Score) { 
                score.mettreAJour();
                score.dessiner(fenetreJeu);
            } else if (s == SceneType::Jeu) {
                if (jeu) jeu->dessiner(fenetreJeu);
            } else if (s == SceneType::Regles){
                regles.dessiner(fenetreJeu);
            } else if(s == SceneType::Editeur){
                editeur.dessiner(fenetreJeu);
            }else if(typeCourant == SceneType::Credit){
                credit.dessiner(fenetreJeu);
            }

            fenetreJeu.display();
        }
        return 0;
    }
}


int main(){
    return sokoban::mainGraphic();
}