#include "../include/Solver.h"
#include <queue>
#include <set>
#include <map>
#include <cmath>
#include <chrono>
#include <iostream>

namespace sokoban {
     /**
      * OUTILS COMMUNS
      */
    bool Solver::isCornerDeadlock(const Level& niveau, Position p) {
        if (niveau.isGoal(p)) return false;
        bool wH = niveau.isWall({p.x, p.y - 1});
        bool wB = niveau.isWall({p.x, p.y + 1});
        bool wG = niveau.isWall({p.x - 1, p.y});
        bool wD = niveau.isWall({p.x + 1, p.y});
        return (wH && wG) || (wH && wD) || (wB && wG) || (wB && wD);
    }

    bool Solver::estBloque(const Level& niveau, const Etat& e) {
        for (const auto& c : e.positionCaisse) {
            if (isCornerDeadlock(lvl, c)) return true;
        }
        return false;
    }

    struct Node {
        Etat etat;
        int cout_g; // cout reel depuis le depart
        int cout_h; // heuristique (estimation)
        int cout_f; // f = g + h
        std::vector<Direction> chemin;

        // comparaison cout f
        bool operator(const Node& other) const {
            return cout_f > other.cout_f;
        }
    };

    // Heuristique Manhattan
    int hManhattan (const Level& niveau, const Etat& e) {
        int total = 0;
        std::vector<Position> goals;
        for (int y = 0; y < niveau.getHeight(); ++y)
            for (int x = 0; x < niveau.getWidth(); ++x)
                if (niveau.isGoal({x,y})) goals.push_back({x, y});

        for (const auto& box : e.positionCaisse) {
            int minD = 10000;
            for (const auto& g : goals) {
                int d = std::abs(box.g - g.x) + std::abs(box.y - g.y);
                if (d < minD) minD = d;
            }
            total += minD;
        }
        return total;
    }



    class SolverBFS : public Solver {
        public:
            Rapport resoudre(const Level& niveau, const Etat& etatInitial) override {

            }
    };



    class SolverAStar : public Solver {
        public:

    }



    class SolverBackTracking : public Solver {
        public:
    }
}