#include "include/ChargeurNiveau.h"
#include "include/Affichage.h"
#include "include/Level.h"
#include "include/Etat.h"
#include <iostream>

int main() {
    sokoban::Level level;
    sokoban::Etat etat;

    try {
        sokoban::ChargeurNiveau::charger("Niveau/Facile.txt", level, etat);
    } catch (const std::exception& e) {
        std::cerr << "Erreur chargement : " << e.what() << '\n';
        return 1;
    }

    std::cout << "Niveau charge !\n";
    std::cout << "Dimensions : "
              << level.getWidth() << " x " << level.getHeight() << '\n';

    std::cout << "Position joueur : ("
              << etat.positionJoueur.x << ", "
              << etat.positionJoueur.y << ")\n";

    std::cout << "Nombre de caisses : "
              << etat.positionCaisse.size() << '\n';

    for (const auto& c : etat.positionCaisse) {
        std::cout << "- caisse en (" << c.x << ", " << c.y << ")\n";
    }

    sokoban::Affichage aff;
    aff.InitialiserAffichage(level);
    aff.afficherPlateau(etat, level);

    return 0;
}