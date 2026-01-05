#ifndef JOUEUR_H
#define JOUEUR_H

#include <cstddef>
#include <iosfwd>
#include <algorithm>
#include <cassert>
#include 'Position.h'

namespace sokoban {
    class Joueur {
        public:
            Joueur(int x, int y);

            /**
             * Met à jour les coordonnées du joueur en fonction de direction
             * 
             * Si le déplacement est autorisé retourne vrai et met à jour les coordonnées
             * sinon retourne faux
             * 
             */
            bool deplacerJoueur(char direction);
        private:
            Position coordJoueur;
            char symbole;
    };
}


#endif // JOUEUR_H