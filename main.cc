#include "include/ChargeurNiveau.h"
#include "include/Affichage.h"
#include "include/Level.h"
#include "include/Etat.h"
#include "include/Game.h"
#include "include/Input.h"
#include "include/Joueur.h"
#include <iostream>

int main() {
    sokoban::Level level;
    sokoban::Etat etat;

    try {
        sokoban::ChargeurNiveau::charger("../Niveau/00.txt", level, etat);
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

    sokoban::Joueur joueur(etat.positionJoueur);
    joueur.setPseudo("Le Renard");
    sokoban::Game game(level, etat);
    sokoban::Affichage aff;
    aff.InitialiserAffichage(level);

    std::cout << "zqsd bouger | u annuler | x quitter\n";
    std::cout << "\nAppuyer sur une touche pour commencer...\n";
    std::cin.get();
    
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

    aff.afficherPlateau(game.getEtat(), game.getLevel());
    endwin();
    if (game.estGagne()) {
        aff.afficherFin(true, joueur);
    } else {
        aff.afficherFin(false, joueur);
    }

    return 0;
}