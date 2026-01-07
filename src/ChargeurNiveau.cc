#include "../include/ChargeurNiveau.h"
#include <fstream>
#include <vector>
#include <algorithm>

void sokoban::ChargeurNiveau::charger(const std::string& chemin, Level& niveau, Etat& etat) {
    std::ifstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }

    //Savoir la taille max
    std::vector<std::string> lignes;
    std::string ligne;
    int largeurMax = 0;
    while (std::getline(fichier, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        lignes.push_back(ligne);
        largeurMax = std::max(largeurMax, (int)ligne.size());
    }
    
    //Pour avoir les bonnes dimensions
    niveau = Level(largeurMax, lignes.size());

    // Analyse des caractères du fichier texte pour remplir les données
    for (int y = 0; y < (int)lignes.size(); ++y) {
        for (int x = 0; x < (int)lignes[y].size(); ++x) {
            Position p{x, y}; 
            char c = lignes[y][x];

            switch (c) {
                case '#': 
                    niveau.setWall(p, true);
                    break;
                case ' ': 
                    niveau.setFloor(p, true); 
                    break;
                case '.': 
                    niveau.setGoal(p, true);
                    niveau.setFloor(p, true);
                    break;
                case '$': 
                    etat.positionCaisse.insert(p);
                    niveau.setFloor(p, true);
                    break;
                case '@': 
                    etat.positionJoueur = p;
                    niveau.setFloor(p, true);
                    break;
                case '*': 
                    niveau.setGoal(p, true);
                    etat.positionCaisse.insert(p);
                    niveau.setFloor(p, true);
                    break;
                case '+': 
                    niveau.setGoal(p, true);
                    etat.positionJoueur = p;
                    niveau.setFloor(p, true);
                    break;
                default: 
                    break; 
            }
        }
    }
}