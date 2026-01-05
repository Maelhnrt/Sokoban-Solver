#ifndef SOKOBAN_AFFICHAGE_H
#define SOKOBAN_AFFICHAGE_H

#include <Level.h>
#include <Etat.h>
#include <Joueur.h>

namespace sokoban {
    class Affichage {
        public:
            /**
             * Affiche l'état courant du plateau
             * 
             */
            void afficherPlateau(Etat courant, Level plateau) const;
            /**
             * Affiche l'écran de fin du jeu (nom du joueur, nombre de coup effectué, nombre de retour en arrière) 
             * 
             * @param estGagne vrai si le joueur a mis toutes les caisses à leur place faux si le joueur est coincé
             */
            void afficherFin(bool estGagne, Joueur j) const;
    };
}

#endif