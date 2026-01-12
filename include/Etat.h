#ifndef SOKOBAN_ETAT_H
#define SOKOBAN_ETAT_H

#include <set>
#include "Position.h"

namespace sokoban {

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

    // --- STRUCTURE DE HASH ---
    // On la met ici pour qu'elle soit dispo partout où on inclut Etat.h
    struct EtatHash {
        std::size_t operator()(const Etat& e) const {
            std::size_t seed = 0;
            
            // Hash du joueur
            // On combine X et Y
            auto hashInt = std::hash<int>{};
            seed ^= hashInt(e.positionJoueur.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
            seed ^= hashInt(e.positionJoueur.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
            
            // Hash des caisses
            // Comme c'est un std::set, l'ordre est garanti -> Hash stable !
            for (const auto& c : e.positionCaisse) {
                seed ^= hashInt(c.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
                seed ^= hashInt(c.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
            }
            return seed;
        }
    };

}


#endif // SOKOBAN_ETAT_H