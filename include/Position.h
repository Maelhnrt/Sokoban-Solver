#ifndef SOKOBAN_POSITION_H
#define SOKOBAN_POSITION_H

namespace sokoban {

/**
 * @struct Position
 * @brief Représente une position dans la grille du niveau.
 *
 * Une position est définie par ses coordonnées (x, y) :
 *  - x : colonne
 *  - y : ligne
 */
struct Position {
    int x = 0;
    int y = 0;

    /**
     * @brief Teste l'égalité entre deux positions.
     *
     * @param other Position à comparer
     * @return true si les deux positions sont identiques, false sinon
     */
    bool operator==(const Position& other) const{
        return x == other.x && y == other.y;
    }

    
    bool operator<(const Position& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

} // namespace sokoban

#endif // SOKOBAN_POSITION_H