#include "include/ChargeurNiveau.h"
#include "include/Affichage.h"
#include "include/Level.h"
#include "include/Etat.h"
#include "include/Game.h"
#include "include/Input.h"
#include "include/Joueur.h"
#include <iostream>
#include <sstream>
#include <iomanip>

static std::string nomNiveau(int index) {
    std::ostringstream oss;
    oss << "../Niveau/" << std::setw(2) << std::setfill('0') << index << ".txt";
    return oss.str();
}

int main() {
    int niveauCourant = 0;

    while (niveauCourant <= 9) {

        sokoban::Level level;
        sokoban::Etat etat;
        
        try {
            sokoban::ChargeurNiveau::charger(nomNiveau(niveauCourant), level, etat);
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
        mvprintw(y_msg, 0, "Niveau %d chargé !\n", niveauCourant);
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

        if (quitter) break;

        if (game.estGagne()) {
            niveauCourant++;
        }

        aff.afficherPlateau(game.getEtat(), game.getLevel(), 0);

        

        if (game.estGagne()) {
            aff.afficherFin(true, joueur, game.getNbCoups(), game.getNbAnnulations());    
        } else {
            aff.afficherFin(false, joueur, game.getNbCoups(), game.getNbAnnulations());
        }

        mvprintw(15, 0, "Appuyer sur une touche pour passer à la suite");
        getch();
        refresh();
        clear();
    }

    endwin();
    /**
    * Fin de ncurses
    */
    return 0;
}