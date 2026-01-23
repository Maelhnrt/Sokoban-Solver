#ifndef SOKOBAN_AFFICHAGE_H
#define SOKOBAN_AFFICHAGE_H

#include "Level.h"
#include "Etat.h"
#include "Position.h"
#include <set>
#include <iostream>
#include <ncurses.h>

namespace sokoban {
    /**
     * @class Affichage
     * @brief Classe de l'affichage du jeu au format console
     */
    class Affichage {
        public:

            Affichage();
            /**
             * @brief Initilise un Affichage avec un plateau l
             * 
             * @param plateau parametre statique du plateau (mur obj)
             */
            void InitialiserAffichage(Level plateau);


            /**
             *@brief Affiche l'état courant du plateau
             * 
             * @param courant parametre dynamique du plateau
             * @param plateau parametre statique du plateau
             * @param hauteur afffichage hauteur de l'affichage dans l'invite de commande
             */
            void afficherPlateau(Etat courant, Level plateau, int hauteurAffichage) const;


            /**
             * @brief Affiche l'écran de fin du jeu (nom du joueur, nombre de coup effectué, nombre de retour en arrière) 
             * 
             * @param estGagne vrai si le joueur a mis toutes les caisses à leur place faux si le joueur est coincé
             * @param nbCoup nombre de coup du joueur
             * @param nbAnnuler nombre d'annulation du joueur
             */
            void afficherFin(bool estGagne, int nbCoup, int nbAnnuler) const;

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
             * @brief Ajoute la position d'un mur à l'affichage
             * 
             * @param p position du mur a ajouté
             * 
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterMur(Position p);


            /**
             * @brief Ajoute la position d'un Chemin à l'affichage
             * 
             * @param p position du chemin a ajouté
             * 
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterChemin(Position p);


            /**
             * @brief Ajoute la position d'un objectif à l'affichage
             * 
             * @param p position de l'objectif a ajouter
             * 
             * @return Retourne vrai si la position est ajouté faux sinon
             */
            bool ajouterObjectif(Position p);
    };
}

#endif