#ifndef SOKOBAN_SOLVER_H
#define SOKOBAN_SOLVER_H

#include <vector>
#include "Level.h"      
#include "Etat.h"      
#include "Direction.h"  

namespace sokoban {

class Solver {
public:
    virtual ~Solver() = default; // destrcuteur 

    /**
     * Tente de résoudre le niveau donné
     * @return un vecteur de directions à prendre Ou un vecteur vide si aucune solution
     */
    virtual std::vector<Direction> resoudre(const Level& niveau, const Etat& depart) = 0;
};

}

#endif