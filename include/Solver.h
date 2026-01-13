#ifndef SOKOBAN_SOLVER_H
#define SOKOBAN_SOLVER_H

#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <list>
#include "Level.h"      
#include "Etat.h"      
#include "Direction.h"  

namespace sokoban {
    /**
    * OUTILS COMMUNS
    */
    using DistanceMap = std::vector<std::vector<int>>;
    /**
     * Structure pour stocker les etats de chaque algo
     */
    struct Rapport {
        std::string nomAlgo;
        bool resolu;
        int nbActions; // longueur de la solution
        int noeudsExplores; // complexite
        double tempsExecution; // en secondes
        std::vector<Direction> chemin;
    };

     struct MoveResult {
        bool valide;
        Etat nouvelEtat;
        bool aPousse;
        int cout;
    };

    class Solver {
    public:
        virtual ~Solver() = default; // destructeur 
        /**
        * Tente de résoudre le niveau donné
        * @return un vecteur de directions à prendre Ou un vecteur vide si aucune solution
        */
        virtual Rapport resoudre(const Level& niveau, const Etat& etatInitial) = 0;
        
        static MoveResult simulerMouvement(const Level& niveau, const Etat& courant, Direction dir);

        protected:
            /**
            * pour tous
            */
            bool estBloque(const Level& niveau, const Etat& e);
            bool isCornerDeadlock(const Level& niveau, Position p);
    };

    
    class SolverAStar : public Solver {
    public:
        Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
    };

    class SolverBFS : public Solver {
    public:
        Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
    };

    class SolverBackTracking : public Solver {
        public:
            Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
            Rapport resoudreLim(const Level& niveau, const Etat& etatInitial);
        private:
            bool backTrackRec(const Level& niveau, const Etat& etatCurr, std::set<Etat> &etatVisite, std::list<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap);
    };

    class SolverIDAStar : public Solver {
        public:
            Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
        private:
            bool idaStarRec(const Level& niveau, const Etat& etatCurr, std::map<Etat, int> &etatVisite, std::list<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap, int profondeurCurr, int limite);
    };


    class SolverGreedy : public Solver {
    public:
        Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
    };

#
}

#endif