#ifndef JOUEUR_H
#define JOUEUR_H

#include "Position.h"

namespace sokoban {
    class Joueur {
        public:
            /**
             * Creer un joueur à la position d'origine (x, y)
             * 
             */
            Joueur(Position p);
            /**
             * @return retourne la position du joueur
             * 
             */
            Position getPosition() const;
            /**
             * Met à jour la position du joueur
             * 
             */
            void setPostion(Position p);
        private:
            Position coordJoueur;
    };
}


#endif // JOUEUR_H