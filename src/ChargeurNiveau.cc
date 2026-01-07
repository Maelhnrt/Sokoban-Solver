#include "../include/ChargeurNiveau.h"
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>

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

    /**
     * À partir d'ici on fait un parcours en largeur
     * pour pouvoir faire la distinction entre le sol
     * qui se trouve dans les murs et le vide qui se trouve
     * à l'extérieur.
     *
     * Comment ça marche ?
     *
     * 1. D'abord on crée une grille extérieure donc plus grande
     * pour ne pas avoir de contrainte et éviter certains cas compliqués
     * 2. On commence à (0, 0) sur la version grande et on ne se déplace
     * que sur les cases non-murs
     * 3. tout ce qu'on atteint fait partie de l'extérieur et tout
     * ce qu'on atteint pas fait partie de l'intérieur
     * Sachant qu'on copie les murs donc on les connaît déjà
     * 4. On met true pour toutes les cases non atteintes donc
     * tout ce qu'on a pas atteint est un sol donc plus qu'à faire
     * setFloor pour toutes les positions non atteintes.
     *
     * Note : Le parcours en largeur est efficace pour ce cas ci
     * mais je le déconseille dans le cas du solver.
     */

    const int W = niveau.getWidth();
    const int H = niveau.getHeight();

    std::vector<std::vector<bool>> wall(H+2, std::vector<bool>(W+2, false));
    std::vector<std::vector<bool>> ext(H + 2, std::vector<bool>(W + 2, false));

    // Copier les murs dans la grille étendue
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            Position p{x, y};
            if (niveau.isWall(p)) {
                wall[y + 1][x + 1] = true;
            }
        }
    }

    // BFS depuis l'extérieur (0,0)
    std::queue<std::pair<int,int>> q;
    q.push({0, 0});
    ext[0][0] = true;

    auto tryPush = [&](int yy, int xx) {
        if (yy < 0 || yy >= H + 2 || xx < 0 || xx >= W + 2) return;
        if (ext[yy][xx]) return;
        if (wall[yy][xx]) return;
        ext[yy][xx] = true;
        q.push({yy, xx});
    };

    while (!q.empty()) {
        auto [yy, xx] = q.front();
        q.pop();

        tryPush(yy - 1, xx);
        tryPush(yy + 1, xx);
        tryPush(yy, xx - 1);
        tryPush(yy, xx + 1);
    }

    // Toute case non-mur NON atteignable depuis l'extérieur = sol
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            Position p{x, y};
            if (niveau.isWall(p)) continue;

            bool estExterieur = ext[y + 1][x + 1];
            if (!estExterieur) {
                niveau.setFloor(p, true);
            }
        }
    }

}