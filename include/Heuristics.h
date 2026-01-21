#ifndef SOKOBAN_HEURISTICS_H
#define SOKOBAN_HEURISTICS_H

#include "Level.h"
#include "Solver.h"
#include <vector>

namespace sokoban {

    /**
     * @class Hungarian
     * @brief Implémentation de l'Algorithme Hongrois (Kuhn-Munkres).
     * Cette classe est purement mathématique, il m'a fallu voir pas mal de sources de personne
     * pour comprendre comment elle fonctionnait.
     * Elle résout le problème d'assignement en temps polynomial O(n^3)
     *
     * Dans le contexte du Sokoban :
     * Elle répond à la question : "Quelle caisse doit aller sur quel objectif pour
     * que la somme total des distances soit minimale ?"
     * Cela évite que toutes les caisses se dirigent vers le même objectif (Heuristique Manhattan)
     */
    class Hungarian {
        public:
            /**
             * @brief Résout la matrice de coûts pour trouver l'assignation optimale.
             * @param costMatrix Une matrice NxM où costMatrix[i][j] est la distance
             * entre la caisse 'i' et l'objectif 'j'.
             * @return int Le coût total minimum de l'assignation parfaite.
             */
            static int solve(const std::vector<std::vector<int>>& costMatrix);
    };


    /**
     * @class Heuristics
     * @brief Gestionnaire des heuristiques et des pré-calculs de distances.
     * Cette classe fait le pont entre l'état du jeu (Etat) et les algorithmes d'heuristiques
     */
    class Heuristics {
        public:
            using DistanceMap = std::vector<std::vector<int>>;

            /**
             * @brief Lance un BFS depuis tous les objectifs pour connaitre les distances avec
             * les caisses
             */
            static DistanceMap precalculerDistances(const Level& niveau);


            /**
             * @brief Pré-calcul des distances réelles (BFS) pour chaque objectif.
             * Contrairement à la distance de Manhattan (qui ignore les murs), cette fonction
             * lance un BFS depuis chaque objectif pour connaître la vraie distance de marche
             * nécessaire pour l'atteindre depuis n'importe quelle case du niveau.
             * C'est coûteux mais l'avantage c'est qu'on doit le faire qu'une fois au début
             * @param niveau Le niveau du jeu (murs, dimensions)
             * @return std::vector<DistanceMap> Un vecteur contenant une carte de distance pour chaque objectif.
             */
            static std::vector<DistanceMap> precalculerDistancesVersButs(const Level& niveau);

            /**
             * @brief Calcule le score heuristique H avec l'Algorithme Hongrois.
             * C'est l'heuristique la plus précise (et admissible)
             * 1. Elle récupère les positions des caisses de l'état 'e'.
             * 2. Elle construit une matrice de coûts en utilisant les distances pré-calculées
             * dans 'distToGoals'.
             * 3. Elle demande à la classe Hugarian de résoudre le couplage optimal.
             * @param e L'état actuel (position des caisses)
             * @param distToGoals les cartes de distances pré-calculées.
             * @return int La somme minimale des distances Caisses <-> Objectifs.
             */
            static int scoreHungarian(const Etat& e, const std::vector<DistanceMap>& distToGoals);

            /**
             * @brief Calcule le score heuristique H simple (Manhattan).
             * Heuristique rapide mais naïve. Elle somme simplement les distances de chaque caisse
             * vers l'objectif le plus proche, sans se soucier si deux caisses visent le même but.
             * Utile pour les petits niveaux.
             * @param e L'état actuel
             * @param dMap Une carte de distance globale (généralement vers le but le plus proche)
             * @return int Estimation de la distance restante.
             */
            static int hManhattanWall(const Etat& e, const DistanceMap& dMap);

            /**
             * @brief Prends en compte le joueur en plus
             */
            static int hManhattanWallPlayer(const Etat& e, const DistanceMap& dMap);

            /**
             * @brief Classe les objectifs dans un tas vector et renvoie le tas
             * @param niveau le niveau du sokoban (murs et objectifs)
             * @return std::vector<Position> tas de Position (y, x)
             */
            static std::vector<Position> getGoalPositionsInMapsOrder(const Level& niveau);


            /**
             * @brief renvoie la distance minimum jusqu'au premier objectif
             */
            static int minDistToAnyGoal(const std::vector<sokoban::Heuristics::DistanceMap>& maps, const sokoban::Position& p);

            /**
             * @brief renvoie un score heuristique de pénalité pour le désordre des caisses
             * @param niveau le niveau du sokoban (murs et les objectifs)
             * @param e l'etat actuel du sokoban (position du joueur et des caisses)
             * @return un entier qui obligera le A* à organiser les caisses
             */
            static int getOrganisePenalty(const Level& niveau, const Etat& e);
    };

}

#endif