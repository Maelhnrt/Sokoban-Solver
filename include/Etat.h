#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <set>
#include "Position.h"

namespace sokoban {
    /**
     * @struct Etat
     * 
     * @brief Structure permettant de stocker les éléments dynamique d'un plateau (caisses, joueur)
     */
    struct Etat {
        Position positionJoueur;
        std::set<Position> positionCaisse;
    
    
        bool operator==(const Etat& other) const {
            return positionJoueur.x == other.positionJoueur.x &&
                positionJoueur.y == other.positionJoueur.y &&
                positionCaisse == other.positionCaisse;
        }

        bool operator<(const Etat& other) const {
            if (positionJoueur.x != other.positionJoueur.x) {
                return positionJoueur.x < other.positionJoueur.x;
            }
            
            if (positionJoueur.y != other.positionJoueur.y) {
                return positionJoueur.y < other.positionJoueur.y;
            }

            return positionCaisse < other.positionCaisse;
        }
    };

}


#endif // SOKOBAN_ETAT_H