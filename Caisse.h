#ifndef CAISSE_H
#define CAISSE_H

#include "Position.h"

namespace sokoban {
    class Caisse {
        public:
            /**
             * Creer une caisse à la position d'origine (x, y)
             * 
             */
            Caisse(int x, int y);

            /**
             * Met à jour les coordonnées de la caisse en fonction de direction 
             * 
             * Si le déplacement est autorisé retourne vrai et met à jour les coordonnées
             * sinon retourne faux
             * 
             */
            bool deplacerCaisse(char direction);
        private:
            Position coordCaisse;
            char symbole;
    };
}


#endif // CAISSE_H