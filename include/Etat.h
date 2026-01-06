#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <set>
#include "Position.h"

namespace sokoban {

    struct Etat {
        Position positionJoueur;
        std::set<Position> positionCaisse;
    };
    
}


#endif // SOKOBAN_ETAT_H