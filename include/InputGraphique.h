#ifndef SOKOBAN_INPUT_GRAPHIQUE_H
#define SOKOBAN_INPUT_GRAPHIQUE_H

#include "Input.h"              // pour action et Resultat
#include <SFML/Window/Event.hpp> 

namespace sokoban {
    /**
     * @class InputGraphique
     * 
     * @brief Classe permettant de lire les deplacement du joueur avec les fleche ou avec zqsd
     */
    class InputGraphique {
    public:
        /**
         * @brief Verifie si l'evenement est une touche pressé par le joueur 
         * Si la touche préssé est z,q,s,d ou une fleche 
         * indique la direction qui résulte de cette touche
         * 
         * @param event evenement detecté
         */
        static Input::Resultat lire(const sf::Event& event);
    };

}

#endif