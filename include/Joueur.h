#ifndef SOKOBAN_JOUEUR_H
#define SOKOBAN_JOUEUR_H

#include "Position.h"
#include <string>

namespace sokoban {
    class Joueur {
        public:
            /**
             * Creer un joueur à la position d'origine (x, y)
             *
             * @param p Position où le joueur débute
             */
            Joueur(Position p);

            /**
             * @return Position actuelle du joueur
             */
            Position getPosition() const;
            /**
             * Met à jour la position du joueur
             * 
             */
            void setPosition();
            
        private:
            Position coordJoueur;
            std::string pseudo;
    };
}


#endif // SOKOBAN_JOUEUR_H