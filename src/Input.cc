#include "../include/Input.h"
#include <iostream>
#include <ncurses.h>


namespace sokoban {

    /**
     * Lit une touche préssé sur le clavier et retourne l'action qui en résulte
     * 
     */
    Input::Resultat Input::lire(){
        //bloque le scroll de la souris pour éviter les bug d'affichage
        /**
        * Initialisation de ncurses
        * Activation des flèches 
        * Désactivation de la touche entrée pour getch
        */
        keypad(stdscr, TRUE);
        noecho();
        
        Resultat res;
        res.action = Action::Deplacement;

        int c = getch();

        switch (c){
            case KEY_UP:
            case 'z':
                res.direction = Direction::Haut;
                break;


            case KEY_LEFT:
            case 'q':
                res.direction = Direction::Gauche;
                break;


            case KEY_RIGHT:
            case 'd':
                res.direction = Direction::Droite;
                break;


            case KEY_DOWN:
            case 's':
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


            //case ERR:
            default:
                res.action = Action::Aucun;
                break;
        }
        return res;
    }
}