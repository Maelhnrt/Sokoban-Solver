#ifndef CAISSE_H
#define CAISSE_H

#include "Position.h"

namespace sokoban {
    class Caisse {
        public:
            /**
             * Creer une caisse à la position d'origine
             * 
             * @param p position d'origine de la caisse
             * 
             */
            Caisse(Position p);
            /**
             * Met à jour la position de la caisse
             */
            void setPosition(Position p);
            /**
             * @return retourne la position de la caisse
             */
            Position getPositon() const;
            
        private:
            Position coordCaisse;
    };
}


#endif // CAISSE_H