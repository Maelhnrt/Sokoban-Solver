#ifndef SOKOBAN_ZOBRIST_H
#define SOKOBAN_ZOBRIST_H

#include <vector>
#include <cstdint>
#include "Etat.h"

namespace sokoban {
    /**
     * @class Zorbist
     * 
     * @brief Classe permettant de hasher nos etat
     */
    class Zobrist {
        public:
            /**
            * @brief Initialise avec des nombres aléatoires tableJoueur et tableCaisse
            * Utilise mt19937_64 (meilleur que rand())
            *
            * @param width largeur
            * @param height hauteur
            */
            void init(int width, int height);

            /**
            * @brief Calcul le hash d'un état
            *
            * @param e etat actuel
            * @return uint64_t le resultat de hachage d'un etat
            */
            uint64_t hash(const Etat& e) const;
        private:
            /**
            * Les tableaux de nombres aléatoires
            * et les dimensions de l'etat
            */
            std::vector<std::vector<uint64_t>> tableJoueur;
            std::vector<std::vector<uint64_t>> tableCaisse;

            int width_;
            int height_;
    };
}

#endif // SOKOBAN_ZOBRIST_H