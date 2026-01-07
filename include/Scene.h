#ifndef SOKOBAN_SCENE_H
#define SOKOBAN_SCENE_H

#include <SFML/Graphics.hpp>

namespace sokoban {

/**
 * classe abstraite pour tous les écrans du jeu
 */
class Scene {
public:
    /**
     * Destructeur : pour  que la mémoire des classes enfants 
     * soitf correctement libérée lors d'un changement de scène
     */
    virtual ~Scene() {}

    /**
     * Reçoit les événements de SFML
     */
    virtual void gererEvenement(sf::Event& event) = 0;

    /**
     * Gère l'évolution de la scène 
     */
    virtual void mettreAJour() = 0;

    /**
     * Dessine les éléments à l'écran. 
     */
    virtual void dessiner(sf::RenderWindow& window) = 0;
};

} 

#endif