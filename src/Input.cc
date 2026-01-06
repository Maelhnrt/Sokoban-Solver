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
        initscr();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);

        Resultat res;
        res.action = Action::Aucun;

        int touchePresse = getch();

        switch (touchePresse){
            case KEY_UP:
            case 'z':
                endwin();
                res.direction = Direction::Haut;
                return res;
                break;


            case KEY_LEFT:
            case 'q':
                endwin();
                res.direction = Direction::Gauche;
                return res;
                break;


            case KEY_RIGHT:
            case 'd':
                endwin();
                res.direction = Direction::Droite;
                return res;
                break;


            case KEY_DOWN:
            case 's':
                endwin();
                res.direction = Direction::Bas;
                return res;
                break;

            /**
             * 27 = numero ASCII de Echap pour quitter le jeu
             */
            case 27:
                endwin();
                res.action = Action::Quitter;
                return res;
                break;


            case KEY_BACKSPACE:
                endwin();
                res.action = Action::Annuler;
                return res;
                break;


            case ERR:
                endwin();
                res.action = Action::Aucun;
                return res;
                break;
        }
        endwin();
        return res;
    }
}