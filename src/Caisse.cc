#include "../include/Caisse.h"

namespace sokoban {

    /**
     * Constructeur : Place une caisse à une position donnée
     * @param p Position initiale
     */
    Caisse::Caisse(Position p) : coordCaisse(p) {}

    /**
     * Retourne la position actuelle de la caisse
     */
    Position Caisse::getPosition() const {
        return coordCaisse;
    }

    /**
     * Met à jour la position de la caisse
     */
    void Caisse::setPosition(Position p) {
        coordCaisse = p;
    }

} // namespace sokoban