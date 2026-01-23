#ifndef SOKOBAN_INPUT_H
#define SOKOBAN_INPUT_H

#include "Direction.h"

namespace sokoban {
    /**
     * @class Input
     * @brief Lecture des entrées clavier en mode console.
     * Cette classe lit une touche sans attendre la touche Entrée et
     * traduit les flèches du clavier en Direction
     */
    class Input {
    public:
            /**
             * @enum Action
             * @brief Type d'action retournée par la lecture clavier.
             */
            enum class Action {
                Deplacement, // flèches
                Annuler, // retour arrière (backspace)
                Quitter, // quitter (ex : echap)
                Aucun // entrée non reconnue / ignorée / attente
            };

            /**
             * @struct Resultat
             * @brief Résultat de lecture : une action + éventuellement une direction
             */
            struct Resultat {
                Action action = Action::Aucun;
                Direction direction = Direction::Haut; // valeur par défaut
            };

            /**
             * @brief Lit une touche du clavier.
             * Flèches : haut/bas/gauche/droite + z/q/s/d
             * Autres touches :
             *  - 'backspace' : annuler
             *  - 'echap' : quitter
             *
             * @return Resultat contenant l'action et la direction si applicable
             */
            static Resultat lire();
    };

} // namespace sokoban

#endif // SOKOBAN_INPUT_H