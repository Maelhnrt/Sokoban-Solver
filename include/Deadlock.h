#ifndef SOKOBAN_DEADLOCK_H
#define SOKOBAN_DEADLOCK_H

#include "Level.h"
#include "Solver.h"
#include <vector>

namespace sokoban {

    class Deadlock {
    public:
        /**
         * @brief Construit la SafeMap (Carte de sécurité).
         * Utilise un BFS inversé (Tirage) depuis les buts.
         * Si une case est 'false' dans ce vecteur, aucune caisse ne doit jamais y aller.
         */
        static std::vector<bool> construireSafeMap(const Level& niveau);

        /**
         * @brief Construit la carte des Deadlocks Statiques (Coins).
         * Utilisé par BFS et Greedy pour une vérification rapide O(1).
         */
        static std::vector<std::vector<bool>> construireDeadlockMap(const Level& niveau);

        /**
         * @brief Détecte les coins
         */
        static bool isCornerDeadlock(const Level& niveau, Position p);

        /**
         * @brief Détecte si une caisse poussée vers un mur est un deadlock
         */
        static bool isWallDeadlock(const Level& niveau, const Etat& e, Position p);

        /**
         * @brief Détection de Deadlock Dynamique 2x2.
         * Vérifie si le déplacement d'une caisse vers 'p' a créé un carré de 4 bloqué.
         * C'est la méthode précise utilisée par A*.
         */
        static bool estDeadlock2x2(const Level& niveau, const Etat& e, Position p);

        /**
         * @brief Vérification générique de blocage.
         * Scanne toutes les caisses pour voir si l'une d'elles est bloquée contre un mur
         * ou dans un coin. Plus lent, utilisé par BFS/Greedy/Backtracking.
         */
        static bool estBloque(const Level& niveau, const Etat& e);

        /**
         * @brief Vérifie si une caisse est bloquée par des murs et des caisses environnant
         * tout en s'assurant que toutes les caisses ne soient pas bloquées.
         */
        static bool freezeDeadlockGlobal(const Level& niveau, const Etat& e);

        /**
         * @brief Vérifie si une caisse poussée n'entre pas dans un couloir condamné
         */
        static bool isCorridorDeadlock(const Level& niveau, const Etat& e, Position p);





    };
}

#endif