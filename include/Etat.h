#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <set>
#include "Position.h"

namespace sokoban {
    class Etat {
        public:
            Position positionJoueur;
            std::set<Position> positionCaisse;


    };
}


#endif // SOKOBAN_ETAT_H