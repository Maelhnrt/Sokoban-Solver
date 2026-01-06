#include "../include/Input.h"
#include <ncurses.h>


namespace sokoban {

    /**
     * Lit une touche préssé sur le clavier et retourne l'action qui en résulte
     * 
     */
    Input::Resultat Input::lire(){

        /**
         * Initialisation de ncurses
         * Activation des flèches 
         * Désactivation de la touche entrée pour getch
         */
        static bool init = false;
        if (!init) {
            initscr();
            keypad(stdscr, TRUE);
            //nodelay(stdscr, TRUE);
            noecho();
            init = true;
        }

        Resultat res;
        res.action = Action::Aucun;

        int touchePresse = getch();

        switch (touchePresse){
            case KEY_UP:
            case 'z':
                res.action = Action::Deplacement;
                res.direction = Direction::Haut;
                break;


            case KEY_LEFT:
            case 'q':
                res.action = Action::Deplacement;
                res.direction = Direction::Gauche;
                break;


            case KEY_RIGHT:
            case 'd':
                res.action = Action::Deplacement;
                res.direction = Direction::Droite;
                break;


            case KEY_DOWN:
            case 's':
                res.action = Action::Deplacement;
                res.direction = Direction::Bas;
                break;

            /**
             * 27 = numero ASCII de Echap pour quitter le jeu
             */
            case 27:
                res.action = Action::Quitter;
                break;


            case KEY_BACKSPACE:
                res.action = Action::Annuler;
                break;


            case ERR:
            default:
                res.action = Action::Aucun;
                break;
        }
        endwin();
        return res;
    }
}