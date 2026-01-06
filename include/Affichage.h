#ifndef SOKOBAN_AFFICHAGE_H
#define SOKOBAN_AFFICHAGE_H

#include "Level.h"
#include "Etat.h"
#include "Joueur.h"
#include "Position.h"
#include <set>
#include <iostream>
#include <ncurses.h>

namespace sokoban {
    class Affichage {
        public:

            Affichage();
            /**
             * Initilise un Affichage avec un plateau l
             * 
             */
            void InitialiserAffichage(Level plateau);


            /**
             * Affiche l'état courant du plateau
             * 
             */
            void afficherPlateau(Etat courant, Level plateau, int hauteurAffichage) const;


            /**
             * Affiche l'écran de fin du jeu (nom du joueur, nombre de coup effectué, nombre de retour en arrière) 
             * 
             * @param estGagne vrai si le joueur a mis toutes les caisses à leur place faux si le joueur est coincé
             */
            void afficherFin(bool estGagne, Joueur j, int nbCoup, int nbAnnuler) const;

        private:

            //flux de sortie
            std::ostream& os = std::cout;

            std::set<Position> posMur;
            std::set<Position> posChemin;
            std::set<Position> posObjectif;


            const char SYM_JOUEUR = '@';
            const char SYM_OBJECTIF = '.';
            const char SYM_CHEMIN = ' ';
            const char SYM_MUR = '#';
            const char SYM_CAISSE = '$';
            const char SYM_J_SUR_OBJ = '+';
            const char SYM_C_SUR_OBJ = '*';

                        /**
             * Ajoute la position d'un mur à l'affichage
             * 
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterMur(Position p);


            /**
             * Ajoute la position d'un Chemin à l'affichage
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterChemin(Position p);


            /**
             * Ajoute la position d'un objectif à l'affichage
             * 
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterObjectif(Position p);
    };
}

#endif