#include "include/chargeurNiveau.h"
#include <iostream>

int main() {
    try {
        auto lignes = sokoban::chargeurNiveau::charger("Niveau/Facile.txt");
        std::cout << "Lignes lues : " << lignes.size() << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}