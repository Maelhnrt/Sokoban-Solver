#ifndef SOKOBAN_EDITEUR_NIVEAU_SCENE_H
#define SOKOBAN_EDITEUR_NIVEAU_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"
#include "Etat.h"
#include "Level.h"

#include <vector>
#include <map>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp> 

namespace sokoban{
    
    class EditeurNiveauScene : public Scene {
        private:
            // Type enumeré pour les bouton de l'editeur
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
                ActionAjouter,

                Aucun // par defaut lorsqu'on lance la page
            };
            //Structure des boutons de l'editeur 
            struct BoutonOutil {
                TypeOutil type;
                sf::RectangleShape rect;
                sf::Sprite sprite;
                sf::Text texte;

                bool aUnSprite; //vrai si le bouton contient une image
                bool estSelect; //vrai si l'outil est selectionné dans l'editeur
            };

            //Structure pour les cases de la grille
            struct CaseGrille {
                TypeOutil type;
                sf::Sprite sprite;
            };
            ChangementScene& manager;

            //hauteur et largeur du plateau de jeu
            int hauteur;
            int largeur;

            //Asset a charger
            sf::Font police;
            std::map<TypeOutil, sf::Texture> textures_;

            sf::Text titre;

            bool joueurPlace; //vrai si le joueur est placé sur la grille

            //PopUp des messages informatifs
            bool estAffichePopUp; //vrai si la popup de message d'erreur est affiché
            sf::RectangleShape fondPopup_;
            sf::Text titrePopup_;
            sf::Text textePopup_;
            sf::Text infoPopup_;

            TypeOutil outilCurr; //outil courant selectionné dans l'éditeur

            //boutons pour créer un niveau
            std::vector<BoutonOutil> boutonsInterface_;
            
            //Bouton option (reset, tester, charger niveau)
            std::vector<BoutonOutil> boutonsOptions_;

            //boutons plateau (chaque case de l'editeur est un bouton sur lequel on peut changer l'image)
            std::vector<CaseGrille> boutonsPlateau_;


            /**
             * @brief Met à jour l'affichage des boutons de l'éditeur (mur, caisse ...)
             * Bleu si selectionné noir sinon
             */
            void mettreAJourBoutonSprite();
            /**
             * @brief Rempli l et e avec le plateau de jeu creer 
             * 
             * @param l element statique du plateau (objectif mur sol)
             * @param e element dynamique du plateau (joueur caisse)
             */
            void creerPlateauSolver(Level &l, Etat &e);
            /**
             * @brief Reinitialise le plateau avec des sol
             */
            void actionReset();
            /**
             * @brief Teste le plateau creer
             */
            void actionTester();
            /**
             * @brief Ajoute le plateau creer au jeu
             */
            void actionAjouter();
            /**
             * @brief verifie si le plateau creer est valide
             */
            bool verifPlateau();
            /**
             * @brief Affiche un pop up avec un message d'erreur
             * 
             * @param msg message d'erreur afficher sur la popup
             */
            void afficherPopUp(std::string msg);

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