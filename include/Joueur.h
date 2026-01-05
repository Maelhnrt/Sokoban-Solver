#ifndef SOKOBAN_JOUEUR_H
#define SOKOBAN_JOUEUR_H

#include "Position.h"

namespace sokoban {
    class Joueur {
        public:
            /**
             * Creer un joueur à la position d'origine (x, y)
             *
             * @param p Position où le joueur débute
             */
            Joueur(Position p);

            
        private:
            Position coordJoueur;
    };
}


#endif // SOKOBAN_JOUEUR_H