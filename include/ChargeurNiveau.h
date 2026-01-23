#ifndef SOKOBAN_CHARGEURNIVEAU_H
#define SOKOBAN_CHARGEURNIVEAU_H

#include <string>
#include "Level.h"
#include "Etat.h"

namespace sokoban {

    /**
     * @class ChargeurNiveau
     * @brief Lecture d'un fichier de niveau Sokoban
     * Cette classe permet de lire un fichier texte et retourne
     * ses lignes telles quelles
     */ 
    class ChargeurNiveau {
        public:
            /**
             * @brief Analyse le fichier et remplit directement les structures de jeu.
             * 
             * @param chemin Chemin du fichier .txt
             * @param niveau L'objet Level à remplir (murs, objectifs)
             * @param etat L'objet Etat à remplir (joueur, caisses)
             */
            static void charger(const std::string& chemin, Level& niveau, Etat& etat);
    };

} // namespace sokoban

#endif // SOKOBAN_CHARGEURNIVEAU_H