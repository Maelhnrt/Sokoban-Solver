#include "../include/InputGraphique.h"

namespace sokoban {

    Input::Resultat InputGraphique::lire(const sf::Event& event) {
        Input::Resultat res;
        res.action = Input::Action::Aucun; 

        if (event.type == sf::Event::KeyPressed) {
            res.action = Input::Action::Deplacement;

            switch (event.key.code) {
                // Touches ZQSD et Flèches
                case sf::Keyboard::Z:
                case sf::Keyboard::Up:
                    res.direction = Direction::Haut;
                    break;
                case sf::Keyboard::S:
                case sf::Keyboard::Down:
                    res.direction = Direction::Bas;
                    break;
                case sf::Keyboard::Q:
                case sf::Keyboard::Left:
                    res.direction = Direction::Gauche;
                    break;
                case sf::Keyboard::D:
                case sf::Keyboard::Right:
                    res.direction = Direction::Droite;
                    break;

                // Autres actions
                case sf::Keyboard::BackSpace:
                    res.action = Input::Action::Annuler;
                    break;
                case sf::Keyboard::Escape:
                    res.action = Input::Action::Quitter;
                    break;
                default:
                    res.action = Input::Action::Aucun;
                    break;
            }
        }
        return res;
    }

} 