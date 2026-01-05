#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <vector>
#include "Position.h"

namespace sokoban {
    struct Etat {
        Position positionJoueur;
        std::vector<Position> positionCaisse;


    };
}


#endif // SOKOBAN_ETAT_H