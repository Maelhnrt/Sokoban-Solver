#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <set>
#include "Position.h"

namespace sokoban {

    struct Etat {
        Position positionJoueur;
        std::set<Position> positionCaisse;
    };
    
    inline bool operator<(const Etat& a, const Etat& b) {
        if (a.positionJoueur.x != b.positionJoueur.x) {
            return a.positionJoueur.x < b.positionJoueur.x;
        }
        
        if (a.positionJoueur.y != b.positionJoueur.y) {
            return a.positionJoueur.y < b.positionJoueur.y;
        }

        return a.positionCaisse < b.positionCaisse;
    }

}


#endif // SOKOBAN_ETAT_H