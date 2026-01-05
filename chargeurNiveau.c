#include "chargeurNiveau.h"
#include <iostream>
#include <fstream> 

std::vector<std::string> chargeurNiveau::charger(const std::string& chemin) {
    std::vector<std::string> grille;
    std::ifstream fichier(chemin);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier " << chemin << std::endl;
        return grille;
    }

    std::string ligne;
    while (std::getline(fichier, ligne)) {
        grille.push_back(ligne);
    }

    fichier.close();
    return grille;
}