#include "../include/Affichage.h"
#include <string>


namespace sokoban {

    Affichage::Affichage()
    :os(std::cout), posMur(),posChemin(), posObjectif() {}

    /**
     * Initialise les positions des murs, objectif et chemin de 
     * l'affichage à partir d'un plateau
     * 
     * @param plateau Plateau courant
     */
    void Affichage::InitialiserAffichage(Level plateau)
    {
        int la = plateau.getWidth();
        int lo = plateau.getHeight();
        for(int i = 0; i < lo; i++){
            for(int j = 0; j < la; j++){
                Position posCurr;
                posCurr.x = j;
                posCurr.y = i;

                if(plateau.isGoal(posCurr)){
                    ajouterObjectif(posCurr);
                }
                else if (plateau.isWall(posCurr)){
                    ajouterMur(posCurr);
                } 
                else {
                    ajouterChemin(posCurr);
                }
            }
        }
    }


    bool Affichage::ajouterMur(Position p){
        if(!posMur.insert(p).second){
            return false;
        }
        return true;
    }


    bool Affichage::ajouterObjectif(Position p){
        if(!posObjectif.insert(p).second){
            return false;
        }
        return true;
    }


    bool Affichage::ajouterChemin(Position p){
        if(!posChemin.insert(p).second){
            return false;
        }
        return true;
    }

    /**
     * Affiche le plateau courant dans la console
     * 
     * @param courant etat courant du plateau
     * @param plateau Plateau du jeu courant
     * @param hauteurAffichage Indique la hauteur y à laquelle on souhaite afficher le plateau
     * 
     */
    void Affichage::afficherPlateau(Etat courant, Level plateau, int hauteurAffichage) const{
        //position du joueur et des caisses
        Position posJo = courant.positionJoueur;
        std::set<Position> posCaisse = courant.positionCaisse;
        //dimension du plateau
        int la = plateau.getWidth();
        int lo = plateau.getHeight();

        for(int i = 0; i < lo; i++){
            for(int j = 0; j < la; j++){

                Position posCurr;
                posCurr.x = j;
                posCurr.y = i;
                bool estObj = posObjectif.count(posCurr) != 0;
                char symboleAffiche = ' ';
                
                /**
                 * Cas ou la position courante correspond au joueur 
                 * 
                 */
                if(posCurr == posJo){
                    if(estObj){
                        symboleAffiche = SYM_J_SUR_OBJ;
                    }else {
                        symboleAffiche = SYM_JOUEUR;
                    }
                }
                /**
                 * Cas ou la position courante correspond est une caisse 
                 * 
                 */
                else if(posCaisse.count(posCurr) != 0){
                    if(estObj){
                        symboleAffiche = SYM_C_SUR_OBJ;
                    }else{
                        symboleAffiche = SYM_CAISSE;
                    }
                }
                /**
                 * Cas ou la position courante correspond est un objectif 
                 * 
                 */
                else if(estObj){
                    symboleAffiche = SYM_OBJECTIF;
                }
                /**
                 * Cas ou la position courante correspond est un mur 
                 * 
                 */
                else if(posMur.count(posCurr) != 0){
                    symboleAffiche = SYM_MUR;
                }else{
                    /**
                     * Sinon la position courante est un chemin 
                     * 
                     */
                    symboleAffiche = SYM_CHEMIN;
                }
                mvaddch(i + hauteurAffichage, j, symboleAffiche);
            }
        }
    }
    /**
     * Affiche l'écran de fin dans l'invite de commande
     * Si estGagne est vrai affiche l'écran de victoire
     * Sinon affiche l'écran d'echec/blocage du jeu
     * 
     */
    void Affichage::afficherFin(bool estGagne, Joueur j, int nbCoup, int nbAnnuler) const {
        std::string pseudo = j.getPseudo(); 

        if (estGagne) {
            mvprintw(11, 0, "BRAVO %s, VOUS AVEZ GAGNE !", pseudo.c_str());
            mvprintw(12, 0, "NIVEAU REUSSI EN : %d coup(s)", nbCoup);
            mvprintw(13, 0, "ANNULATIONS : %d", nbAnnuler);
        } else {
            mvprintw(11, 0, "NIVEAU ECHOUE, VOUS ÊTES BLOQUE");
            mvprintw(12, 0, "Pressez x pour quitter");
        }

    }
}