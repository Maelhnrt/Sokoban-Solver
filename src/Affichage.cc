#include "../include/Affichage.h"

namespace sokoban {

    /**
     * Affiche le plateau courant dans la console
     * 
     */
    void Affichage::afficherPlateau(Etat courant, Level plateau) const{


        std::ostream& os = std::cout;

        //position du joueur et des caisses
        Position posJo = courant.positionJoueur;
        std::set<Position> posCaisse = courant.positionCaisse;
        //dimension du plateau
        int la = plateau.getWidth();
        int lo = plateau.getHeight();

        for(int i = 0; i < lo; i++){
            for(int j = 0; j < la; j++){

                Position posCurr;
                posCurr.x = i;
                posCurr.y = j;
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
     * 
     */
    void Affichage::afficherFin(bool estGagne, Joueur j) const{
        
    }
}