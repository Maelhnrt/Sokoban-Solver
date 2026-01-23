#ifndef SOKOBAN_SCENE_H
#define SOKOBAN_SCENE_H

#include <SFML/Graphics.hpp>

namespace sokoban {

/**
 * @class Scene
 * 
 * @brief classe abstraite pour tous les écrans du jeu
 */
class Scene {
    public:
        /**
         * @brief Destructeur : pour  que la mémoire des classes enfants 
         * soitf correctement libérée lors d'un changement de scène
         */
        virtual ~Scene() {}

        /**
         * @brief Reçoit les événements de SFML
         * 
         * @param event evenement détecté sur la page
         */
        virtual void gererEvenement(sf::Event& event) = 0;

        /**
         * @brief Gère l'évolution de la scène 
         */
        virtual void mettreAJour() = 0;

        /**
         * @brief Dessine les éléments à l'écran.
         * 
         * @param window fenetre du jeu
         */
        virtual void dessiner(sf::RenderWindow& window) = 0;
    };

} 

#endif