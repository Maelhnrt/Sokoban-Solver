#ifndef SOKOBAN_EDITEUR_NIVEAU_SCENE_H
#define SOKOBAN_EDITEUR_NIVEAU_SCENE_H

#include "Scene.h"
#include "ChangementScene.h"
#include "Etat.h"
#include "Level.h"
#include "Solver.h"

#include <vector>
#include <map>
#include <string>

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

                ActionGenererNiveau,
                ActionGestionnaireNiveau,
                ActionReset,
                ActionTester,
                ActionAjouter,

                ActionSupprimer,
                ActionAperçu,
                ActionCharger,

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
            //structure speciale pour les boutons du gestionnaire
            struct BoutonGestionnaire{
                TypeOutil type;
                sf::RectangleShape rect;
                sf::Text texte;
                int numLvl;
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
            bool estAfficheGestionnaire; //vrai si la popup du gestionnaire est affiché
            sf::RectangleShape fondPopup_;
            sf::Text titrePopup_;
            sf::Text textePopup_;
            sf::Text infoPopup_;

            sf::Text infoRetourMenu;

            TypeOutil outilCurr; //outil courant selectionné dans l'éditeur

            //boutons pour créer un niveau
            std::vector<BoutonOutil> boutonsInterface_;
            
            //Bouton option (reset, tester, charger niveau)
            std::vector<BoutonOutil> boutonsOptions_;

            //boutons plateau (chaque case de l'editeur est un bouton sur lequel on peut changer l'image)
            std::vector<CaseGrille> boutonsPlateau_;

            //boutons du gestionnaire : supprimer, afficher aperçu, charger
            std::vector<BoutonGestionnaire> boutonGestio_;

            //memorise les niveau bonus creer
            std::vector<int> nomLvlBonus_;
            //indique si la liste des niveau bonus est à jour
            bool estAJourLvlBonus;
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
             * @brief genere un niveau aleatoirement
             */
            void actionGenerer();
            /**
             * @brief affiche le gestionnaire de niveau
             */
            void actionGestionnaire();
            /**
             * @brief verifie si le plateau creer est valide
             * 
             * @return Retourne vrai si le plateau est valide faux sinon
             */
            bool verifPlateau();
            /**
             * @brief Teste si un plateau est solvable ou non
             * 
             * @param l information statique du plateau (mur sol objectif)
             * @param e information dynamique du plateau (joueur caisse)
             * 
             * @return Retourne true si le plateau est solvable faux sinon
             */
            bool testerPlateau(Level &l, Etat &e);
            /**
             * @brief Affiche un pop up avec un message d'erreur
             * 
             * @param msg message d'erreur afficher sur la popup
             * @param estErr indique si le message est une erreur ou une info pour le joueur
             */
            void afficherPopUp(std::string msg, bool estErr);
            /**
             * @brief Ecrit le plateau creer dans l'editeur dans un fichier texte
             * 
             * @param l information statique du plateau (mur sol objectif)
             * @param e information dynamique du plateau (joueur caisse)
             * @param name nom du niveau a créer
             * 
             * @return Retourne vrai si l'écriture a fonctionné faux sinon
             */
            bool ecrireFichierNiveau(Level &l, Etat &e, std::string name);
            /**
             * @return Retourne le premier numero libre entre 1 et 10 pour la creation d'un niveau
             */
            int getProchainLvlCreer();
            /**
             * @brief Creer les 3 boutons pour chaque niveau du gestionnaire
             * 
             */
            void creerBoutonGestio();

            /**
             * Affiche le plateau sur la console pour debugging
             * 
             * @param l element statique du plateau
             * @param e elements dynamique du plateau
             */
            void affichageDebugging(Level &l, Etat &e) const;

            /**
             * Affiche la solution que le solver trouve
             */
            void afficheSolution(Rapport r);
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

            /**
             * 
             * @return Retourne nomLvlBonus_ si il est à jour sinon il est reacalculé avant d'être retourné 
             */
            std::vector<int>& getNbNiveauEd();
    };
}

#endif