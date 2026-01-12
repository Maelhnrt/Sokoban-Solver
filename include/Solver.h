#ifndef SOKOBAN_SOLVER_H
#define SOKOBAN_SOLVER_H

#include <vector>
#include <string>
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


    class Solver {
    public:
        virtual ~Solver() = default; // destructeur 

        /**
        * Tente de résoudre le niveau donné
        * @return un vecteur de directions à prendre Ou un vecteur vide si aucune solution
        */
        virtual Rapport resoudre(const Level& niveau, const Etat& etatInitial) = 0;
        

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
        private:
            /**
             * Structure interne : 
             * Associe un etat a son heuristique (pour la file de priorité)
             */
            struct HeuristiqueConf{
                Etat conf;
                int heuristique;
                Direction dir;
                
                bool operator>(const HeuristiqueConf& autre) const{
                    return heuristique > autre.heuristique;
                }
            };

            bool backTrackRec(const Level& niveau, const Etat& etatCurr, std::set<Etat> &etatVisite, std::list<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap);
    };
}

#endif