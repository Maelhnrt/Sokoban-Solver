#ifndef ETAT_H
#define ETAT_H

#include <vector>
#include "Position.h"

namespace sokoban {
    class Etat {
        public:
            Etat();
        private:
            Position positionJoueur;
            std::vector<Position> positionCaisse;
    };
}


#endif // ETAT_H