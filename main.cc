#include "include/ChargeurNiveau.h"
#include "include/Affichage.h"
#include "include/Level.h"
#include "include/Etat.h"
#include "include/Game.h"
#include "include/Input.h"
#include <iostream>

int main() {
    sokoban::Level level;
    sokoban::Etat etat;

    try {
        sokoban::ChargeurNiveau::charger("Niveau/00.txt", level, etat);
    } catch (const std::exception& e) {
        std::cerr << "Erreur chargement : " << e.what() << '\n';
        return 1;
    }

    std::cout << "Niveau chargé !\n";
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

    sokoban::Game game(level, etat);
    sokoban::Affichage aff;
    aff.InitialiserAffichage(level);

    std::cout << "\nAppuyer sur une touche pour commencer...\n";
    std::cin.get();

    

    std::cout << "\n";
    
    bool quitter = false;
    while (!game.estGagne() && !quitter) {
        aff.afficherPlateau(game.getEtat(), game.getLevel());

        sokoban::Input::Resultat input = sokoban::Input::lire();

        switch(input.action) {
            case sokoban::Input::Action::Deplacement:
                game.deplacerJoueur(input.direction);
                break;

            case sokoban::Input::Action::Annuler:
                game.annuler();
                break;
            
            case sokoban::Input::Action::Quitter:
                quitter = true;
                break;
            
            default:
                break;
        }


    }

    return 0;
}