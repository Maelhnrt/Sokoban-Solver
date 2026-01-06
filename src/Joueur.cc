#include "../include/Joueur.h"

namespace sokoban {

    /**
     * Constructeur : Initialise la position de départ et un pseudo par défaut
     * @param p Position initiale transmise par le ChargeurNiveau
     */
    Joueur::Joueur(Position p) : coordJoueur(p), pseudo("Anonyme") {}

    /**
     * Retourne la position actuelle enregistrée dans l'objet Joueur
     */
    Position Joueur::getPosition() const {
        return coordJoueur;
    }

    /**
     * Met à jour la position
     */
    void Joueur::setPosition(Position p) {
        coordJoueur = p;
    }

    /**
     * Retourne le pseudo du joueur
     */
    std::string Joueur::getPseudo() const {
        return pseudo;
    }

    /**
     * Met à jour le pseudo
     */
    void Joueur::setPseudo(std::string p) {
        pseudo = p;
    }
} 