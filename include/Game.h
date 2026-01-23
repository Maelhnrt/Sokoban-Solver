#ifndef SOKOBAN_GAME_H
#define SOKOBAN_GAME_H

#include "Level.h"
#include "Etat.h"
#include "Position.h"
#include "Direction.h"
#include <vector>

namespace sokoban {


    /**
     * @class Game 
     * 
     * @brief Classe principale gérant les règles du jeu Sokoban
     * Cette classe centralise :
     *  - l'état courant du jeu
     *  - le niveau statique
     *  - les règles de déplacement du joueur
     *  - les poussées de caisses
     *  - la condition de victoire
     */
    class Game {
    public:
        /**
         * @brief Construit un jeu à partir d'un niveau et d'un état initial.
         *
         * @param niveau Niveau statique (murs, objectifs, diimensions)
         * @param etatInitial État de départ (joueur, caisses)
         */
        Game(const Level& niveau, const Etat& etatInitial);

        /**
         * @return Référence vers l'état courant du jeu
         */
        const Etat& getEtat() const;

        /**
         * @return Référence vers le niveau statique
         */
        const Level& getLevel() const;

        /**
         * @brief Réinitialise le jeu à l'état initial.
         */
        void reset();

        /**
         * @brief Applique un déplacement du joueur.
         *
         * @param dir Direction logique du déplacement
         * 
         * @return true si le déplacement a été effectué, false sinon
         */
        bool deplacerJoueur(Direction dir);

        /**
         * @brief Annule le dernier déplacement effectué
         *
         * @return true si une annulation a été effectuée, false sinon
         */
        bool annuler();

        /**
         * @brief Indique si le niveau est résolu.
         *
         * @return true si toutes les caisses sont sur des objectifs
         */
        bool estGagne() const;
        /**
         * @return Retourne le nombre de coup effectuer par le joueur
         */
        int getNbCoups() const { return nbCoups_; }
        /**
         * @return Retourne le nombre d'annulation par le joueur
         */
        int getNbAnnulations() const { return nbAnnulations_; }


    private:
        Level level_;
        Etat etatInitial_;
        Etat etatCourant_;
        std::vector<Etat> historique_;

        int nbCoups_ = 0;
        int nbAnnulations_ = 0; 
        /**
         * @brief Convertit une direction en déplacement (dx, dy)
         *
         * @param dir Direction logique
         * @return Vecteur de déplacement
         */
        Position delta(Direction dir) const;
        /**
         * @brief Indique si une position contient une caisse
         * 
         * @param p position a verifier
         * 
         * @return Retourne vrai si la position contient une caisse faux sinon
         */
        bool caissePresente(Position p) const;
        /**
         * @brief Indique si une case est libre
         * 
         * @param p position a vérifier
         * 
         * @return Retourne vrai si la position est libre faux sinon
         */
        bool caseLibre(Position p) const;
    };



} // namespace sokoban

#endif // SOKOBAN_GAME_H