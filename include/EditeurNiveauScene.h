#ifndef SOKOBAN_EDITEUR_NIVEAU_SCENE_H
#define SOKOBAN_EDITEUR_NIVEAU_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"

#include <vector>
#include <map>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp> 

namespace sokoban{
    
    class EditeurNiveauScene : public Scene {
        private:
            enum class TypeOutil {
                Sol,
                Mur,
                Caisse,
                Objectif,
                Joueur,
                CaisseSurObj,
                JoueurSurObj,

                ActionReset,
                ActionTester,
                ActionAjouter
            };

            struct BoutonOutil {
                TypeOutil type;
                sf::RectangleShape rect;
                sf::Sprite sprite;
                sf::Text texte;

                bool aUnSprite;
            };

            ChangementScene& manager;

            sf::Font police;
            sf::Text titre;

            int hauteur;
            int largeur;

            /**
             * Bouton pour l'editeur de niveau
             */
            //boutons avec image
            std::vector<BoutonOutil> boutonsInterface_;
            std::map<TypeOutil, sf::Texture> textures_;
            //boutons options
            
            struct CaseGrille {
                TypeOutil type;
                sf::Sprite sprite;
            };
            
            //boutons plateau (chaque case de l'editeur est un bouton sur lequel on peut changer l'image)
            std::vector<CaseGrille> boutonsPlateau_;

            bool joueurPlace;
            /**
             * Boutons sans image
             */


        public:
            /**
             * Construit un l'interface de l'editeur avec les differentes options en paramètre
             */
            EditeurNiveauScene(ChangementScene& m);

            /**
             * Gère les boutons de l'editeur
             */
            void gererEvenement(sf::Event& event) override;

            /**
             * 
             */
            void mettreAJour() override;

            /**
             * Dessine les textes de l'editeur dans la fenêtre
             */
            void dessiner(sf::RenderWindow& window) override;
    };
}

#endif