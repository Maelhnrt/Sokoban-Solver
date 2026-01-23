#ifndef SOKOBAN_DEADLOCK_H
#define SOKOBAN_DEADLOCK_H

#include "Level.h"
#include "Solver.h"
#include <vector>

namespace sokoban {

    class Deadlock {
    public:
        /**
         * @class Deadlock
         * @brief Construit la SafeMap (Carte de sécurité).
         * Utilise un BFS inversé (Tirage) depuis les buts.
         * Si une case est 'false' dans ce vecteur, aucune caisse ne doit jamais y aller.
         * 
         * @param niveau parametre statique d'un plateau
         * 
         * @return Retourne un tableau de bolean indiquant les cases valides et non valides
         */
        static std::vector<bool> construireSafeMap(const Level& niveau);

        /**
         * @brief Construit la carte des Deadlocks Statiques (Coins).
         * Utilisé par BFS et Greedy pour une vérification rapide O(1).
         * 
         * @param niveau parametre statique d'un plateau
         * 
         * @return Retourne un tableau indiquant les cases deadlock et non deadlock 
         */
        static std::vector<std::vector<bool>> construireDeadlockMap(const Level& niveau);

        /**
         * @brief Détecte les coins
         * 
         * @param niveau parametre statique du niveau
         * @param p position a verifier
         * 
         * @return Retourne vrai si la position est un coin faux sinon
         */
        static bool isCornerDeadlock(const Level& niveau, Position p);

        /**
         * @brief Détecte si une caisse poussée vers un mur est un deadlock
         * 
         * @param niveau parametre statique d'un plateau
         * @param e parametre dynamique d'un niveau
         * @param p position a verifier
         * 
         * @return retourne vrai si la position est un deadlock faux sinon
         */
        static bool isWallDeadlock(const Level& niveau, const Etat& e, Position p);

        /**
         * @brief Détection de Deadlock Dynamique 2x2.
         * Vérifie si le déplacement d'une caisse vers 'p' a créé un carré de 4 bloqué.
         * C'est la méthode précise utilisée par A*.
         * 
         * @param niveau parametre statique d'un niveau
         * @param e parametre dynamique d'un niveau
         * @param p position a verifier
         * 
         * @return Retourne vrai si la position est un deadlock faux sinon
         */
        static bool estDeadlock2x2(const Level& niveau, const Etat& e, Position p);

        /**
         * @brief Vérification générique de blocage.
         * Scanne toutes les caisses pour voir si l'une d'elles est bloquée contre un mur
         * ou dans un coin. Plus lent, utilisé par BFS/Greedy/Backtracking.
         * 
         * @param niveau parametre statique d'un niveau
         * @param e parametre dynamique d'un niveau
         * 
         * @return Retourne vrai si l'état est bloquant faux sinon
         */
        static bool estBloque(const Level& niveau, const Etat& e);

        /**
         * @brief Vérifie si une caisse est bloquée par des murs et des caisses environnant
         * tout en s'assurant que toutes les caisses ne soient pas bloquées.
         * 
         * @param niveau parametre statique d'un niveau
         * @param e parametre dynamique d'un niveau
         * 
         * @return Retourne vrai si l'etat esy bloquant faux sinon
         */
        static bool freezeDeadlockGlobal(const Level& niveau, const Etat& e);

        /**
         * @brief Vérifie si une caisse poussée n'entre pas dans un couloir condamné
         * 
         * @param niveau parametre statique d'un plateau
         * @param e parametre dynamique d'un niveau
         * @param p position a verfié
         * 
         * @return Retourne vrai si la position est bloquante faux sinon
         */
        static bool isCorridorDeadlock(const Level& niveau, const Etat& e, Position p);





    };
}

#endif