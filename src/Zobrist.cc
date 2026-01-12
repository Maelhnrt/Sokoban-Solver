#include "../include/Zobrist.h"
#include <random>

namespace sokoban {

    void Zobrist::init(int width, int height) {
        width_ = width;
        height_ = height;

        // rand() stable qui génère un nombre aléatoire sur 64 bits
        std::mt19937_64 rng(12345);
        std::uniform_int_distribution<uint64_t> dist;

        tableJoueur.assign(height, std::vector<uint64_t>(width));
        tableCaisse.assign(height, std::vector<uint64_t>(width));

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                tableJoueur[y][x] = dist(rng);
                tableCaisse[y][x] = dist(rng);
            }
        }
    }

    uint64_t Zobrist::hash(const Etat& e) const {
        uint64_t h = 0;

        if (e.positionJoueur.x >= 0 && e.positionJoueur.x < width_ &&
            e.positionJoueur.y >= 0 && e.positionJoueur.y < height_) {
                h ^= tableJoueur[e.positionJoueur.y][e.positionJoueur.x];
        }

        for (const auto& c : e.positionCaisse) {
            if (c.x >= 0 && c.x < width_ && c.y >= 0 && c.y < height_) {
                h ^= tableCaisse[c.y][c.x];
            }
        }

        return h;
    }

}