#include "../include/chargeurNiveau.h"
#include <fstream> 

std::vector<std::string> sokoban::chargeurNiveau::charger(const std::string& chemin) {
    std::vector<std::string> grille;
    std::ifstream fichier(chemin);

    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
        return grille;
    }

    std::string ligne;
    while (std::getline(fichier, ligne)) {
        grille.push_back(ligne);
    }

    fichier.close();
    return grille;
}