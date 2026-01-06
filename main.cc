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
    /**
     * Debut de l'affichage initialisation de ncurses
     */
    initscr();
    mousemask(ALL_MOUSE_EVENTS, NULL);

    /**
     * Affichage information début de partie
     */
    int y_msg = 0;
    mvprintw(y_msg, 0, "Niveau chargé !\n");
    y_msg++;
    mvprintw(y_msg, 0, "Dimensions : %d x %d", level.getWidth(), level.getHeight());
    y_msg++;
    mvprintw(y_msg, 0, "Position joueur : (%d, %d)", etat.positionJoueur.x, etat.positionJoueur.y);
    y_msg++;
    mvprintw(y_msg, 0, "Nombre de caisses : %ld", etat.positionCaisse.size());
    y_msg++;
    for (const auto& c : etat.positionCaisse) {
        mvprintw(y_msg, 0, "- caisse en (%d, %d)", c.x, c.y );
        y_msg++;
    }

    /**
     * Initialisation du joueur et de la game
     */
    sokoban::Joueur joueur(etat.positionJoueur);
    joueur.setPseudo("Le Renard");
    sokoban::Game game(level, etat);

    /**
     * Affichage du premier apperçu du niveau
     */
    sokoban::Affichage aff;
    aff.InitialiserAffichage(level);
    aff.afficherPlateau(game.getEtat(), game.getLevel(), y_msg);
    y_msg += level.getHeight() + 2;
    mvprintw(y_msg, 0, "zqsd ou les flèches du clavier : bouger | backspace : annuler | echap : quitter");
    mvprintw(y_msg + 1, 0, "Appuyer sur une touche pour commencer...");
    
    //envoie tout l'écran
    refresh();
    //attends qu'on presse une touche
    getch();
    //on efface tout les messages et on commence la partie
    clear();

    /**
     * Debut de la partie
     */
    bool quitter = false;
    while (!game.estGagne() && !quitter) {
        aff.afficherPlateau(game.getEtat(), game.getLevel(), 0);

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

    aff.afficherPlateau(game.getEtat(), game.getLevel(), 0);
    endwin();
    /**
     * Fin de ncurses
     */

    if (game.estGagne()) {
        aff.afficherFin(true, joueur, game.getNbCoups(), game.getNbAnnulations());    
    } else {
        aff.afficherFin(false, joueur, game.getNbCoups(), game.getNbAnnulations());
    }

    return 0;
}