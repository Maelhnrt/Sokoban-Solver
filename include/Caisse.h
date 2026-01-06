#ifndef SOKOBAN_CAISSE_H
#define SOKOBAN_CAISSE_H

#include "Position.h"

namespace sokoban {
    class Caisse {
        public:
            /**
             * Creer une caisse à la position d'origine (x, y)
             *
             * @param p Position où la caisse va être 
             */
            Caisse(Position p);

            /**
             * @return Position actuelle de la caisse
             */
            Position getPosition() const;
            
            /**
             * Met à jour la position de la caisse
             * 
             */
            void setPosition(Position p);
        private:
            Position coordCaisse;
    };
}


#endif // SOKOBAN_CAISSE_H