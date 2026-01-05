#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <vector>
#include "Position.h"

namespace sokoban {
    class Etat {
        public:
            Position positionJoueur;
            std::vector<Position> positionCaisse;


    };
}


#endif // SOKOBAN_ETAT_H