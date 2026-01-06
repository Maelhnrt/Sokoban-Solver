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
                posCurr.x = i;
                posCurr.y = j;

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
     */
    void Affichage::afficherPlateau(Etat courant, Level plateau) const{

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
                
                /**
                 * Cas ou la position courante correspond au joueur 
                 * 
                 */
                if(posCurr == posJo){
                    if(estObj){
                        os << SYM_J_SUR_OBJ;
                    }else {
                        os << SYM_JOUEUR;
                    }
                }
                /**
                 * Cas ou la position courante correspond est une caisse 
                 * 
                 */
                else if(posCaisse.count(posCurr) != 0){
                    if(estObj){
                        os << SYM_C_SUR_OBJ;
                    }else{
                        os << SYM_CAISSE;
                    }
                }
                /**
                 * Cas ou la position courante correspond est un objectif 
                 * 
                 */
                else if(estObj){
                    os << SYM_OBJECTIF;
                }
                /**
                 * Cas ou la position courante correspond est un mur 
                 * 
                 */
                else if(posMur.count(posCurr) != 0){
                    os << SYM_MUR;
                }else{
                    /**
                     * Sinon la position courante est un chemin 
                     * 
                     */
                    os << SYM_CHEMIN;
                }
            }
            os << "\n";
        }
    }
    /**
     * Affiche l'écran de fin dans l'invite de commande
     * Si estGagne est vrai affiche l'écran de victoire
     * Sinon affiche l'écran d'echec/blocage du jeu
     * 
     */
    void Affichage::afficherFin(bool estGagne, Joueur j) const{
        std::string pseudo = j.getPseudo(); 
        int nbAnnuler = 0;
        int nbCoup = 0;
        if(estGagne){
            os << "BRAVO" << pseudo << "VOUS AVEZ GAGNÉ !" << "\n" 
            << "NIVEAU RÉUSSIS EN : " << nbCoup << "coup(s) et " << nbAnnuler << "Retour(s) en arrière(s).";
        } else {
            os << "NIVEAU ECHOUÉ VOUS ÊTES BLOQUÉ\n."
            << "Pressez echap pour quitter ou backspace pour annuler votre dernier coup.\n";
        }
    }
}