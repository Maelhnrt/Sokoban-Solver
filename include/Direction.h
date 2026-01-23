#ifndef SOKOBAN_DIRECTION_H
#define SOKOBAN_DIRECTION_H

namespace sokoban {

    /**
     * @enum Direction
     * @brief Directions logiques de déplacement dans le jeu.
     * Ces directions sont indépendantes :
     *  - du clavier
     *  - de l'affichage
     *  - de la plateforme
     */
    enum class Direction {
        Haut,
        Bas,
        Gauche,
        Droite
    };

} // namespace sokoban

#endif // SOKOBAN_DIRECTION_H