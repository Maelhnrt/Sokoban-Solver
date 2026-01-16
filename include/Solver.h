#ifndef SOKOBAN_SOLVER_H
#define SOKOBAN_SOLVER_H

#include <vector>
#include <string>
#include <map>
#include <list>
#include <queue>
#include <set>
#include <cmath>
#include <chrono>
#include <iostream>
#include <memory>
#include <algorithm>
#include <array>
#include <unordered_set>
#include <unordered_map>
#include <atomic> //pour arreter les solvers
#include <mutex>//pour la synchronisaton 

#include "../include/Solver.h"
#include "../include/Zobrist.h"
#include "Level.h"      
#include "Etat.h"      
#include "Direction.h"  


namespace sokoban {
    /**
    * OUTILS COMMUNS
    */
   static Zobrist g_zobrist;

    // g_zobrist est une variable globale partagée par les solveurs.
    // Si BFS et A* essaient de l'initialiser en même temps -> Crash donc utilisation de mutex
    static std::mutex zobristMutex;
    
    struct EtatHash {
        std::size_t operator()(const Etat& e) const {
            return g_zobrist.hash(e);
        }
    };

    struct Node {
        Etat etat;
        int cout_g; // cout reel depuis le depart
        int cout_h; // heuristique (estimation)
        int cout_f; // f = g + h

        std::shared_ptr<Node> parent;
        std::vector<Direction> sequenceActions;
        std::vector<Direction> chemin;

        // comparaison cout f
        bool operator>(const Node& other) const {
            return cout_f > other.cout_f;
        }
    };
    /**
     * On utilise une structure plus légère que Node pour stocker nos états avec l'heuristique 
     * (évite les insertions inutiles dans un vecteur)
     */
    struct Candidat{
        Etat etat;
        Direction dir;
        bool aPousse;
        int heuristique;
        bool operator<(const Candidat& autre) const {
            if (heuristique != autre.heuristique) {
                return heuristique < autre.heuristique;
            }
          
            return aPousse > autre.aPousse;
        }
        bool operator>(const Candidat& autre) const {
        if (heuristique != autre.heuristique) {
            return heuristique > autre.heuristique;
            }
            return aPousse < autre.aPousse;
        }
    };

    using NodePtr = std::shared_ptr<Node>;

    struct CompareNodePtr {
        bool operator()(const NodePtr& a, const NodePtr& b) const {
            return a->cout_f > b->cout_f;
        }
    };
    struct WalkResult {
        bool possible;
        std::vector<Direction> chemin;
    };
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
        
        /**
         * Permet de simuler un mouvement en générant un etat voisin
         * Si le personnage avance sans faire de réel changement
         * C'est à dire pas de poussée de caisse ou pas d'objectif sur sa route
         * Alors on ne retient pas ses états
         */
        static MoveResult simulerMouvement(const Level& niveau, const Etat& courant, Direction dir);

        static std::atomic<bool> arretDemande;
        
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
            bool backTrackRec(const Level& niveau, const Etat& etatCurr, 
                std::unordered_set<Etat, EtatHash> &etatVisite, 
                std::vector<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap);
    };

    class SolverIDAStar : public Solver {
        public:
            Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
        private:
            int idaStarRec(const Level& niveau, const Etat& etatCurr, 
                std::unordered_map<Etat, int, EtatHash> &etatVisite, 
                std::vector<Direction> &cheminCurr, int& noeudExplore, 
                const DistanceMap& dMap, int profondeurCurr, int limite);
    };


    class SolverGreedy : public Solver {
    public:
        Rapport resoudre(const Level& niveau, const Etat& etatInitial) override;
    };

#
}

#endif