#ifndef SOKOBAN_INPUT_GRAPHIQUE_H
#define SOKOBAN_INPUT_GRAPHIQUE_H

#include "Input.h"              // pour action et Resultat
#include <SFML/Window/Event.hpp> 

namespace sokoban {

    class InputGraphique {
    public:
       
        static Input::Resultat lire(const sf::Event& event);
    };

}

#endif