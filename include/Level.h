#ifndef SOKOBAN_LEVEL_H
#define SOKOBAN_LEVEL_H

#include "Position.h"
#include <vector>

namespace sokoban {
        
    /**
     * Représentation statique d'un niveau Sokoban.
     *
     * Cette classe contient toutes les informations qui ne changent
     * jamais au cours d'une partie :
     *  - dimensions de la grille
     *  - murs
     *  - objectifs (goals)
     *
     * La grille est stockée sous forme linéaire (1D) :
     *  index = y * width + x
     */    
    class Level {
        public:
            /**
             * Construit un niveau vide.
             */
            Level();

            /**
             * Construit un niveau vide de dimensions données.
             *
             * @param width Largeur du niveau
             * @param height Hauteur du niveau
             */
            Level(int width, int height);

            /**
             * @return Largeur du niveau
             */
            int getWidth() const;

            /**
             * @return Hauteur du niveau
             */
            int getHeight() const;

            /**
             * Indique si une position est dans les bornes du niveau.
             *
             * @param p Position à tester
             */
            bool inBounds(Position p) const;

            /**
             * Indique si une case est un mur.
             *
             * @param p Position à tester
             */
            bool isWall(Position p) const;

            /**
             * Indique si une case est un objectif (goal).
             *
             * @param p Position à tester
             */
            bool isGoal(Position p) const;

            /**
             * Indique si une case est un sol où le joueur peut aller
             *
             * @param p Position à tester
             */
            bool isFloor(Position p) const;

            /**
             * Définit ou retire un mur sur une case.
             * 
             * @param p Position à modifier
             * @param value true pour mettre un mur, false pour l'enlever
             */
            void setWall(Position p, bool value);

            /**
             * Définit ou retire un objectif sur une case
             *
             * @param p Position à modifier
             * @param value true pour mettre un objectif, false pour l'enlever
             */
            void setGoal(Position p, bool value);

            /**
             * Définit ou retire un sol sur une case
             *
             * @param p Position à modifier
             * @param value true pour mettre un sol, fase pour l'enlever
             */
            void setFloor(Position p, bool value);

            /**
             * Convertit une position (x, y) en indice linéaire.
             *
             * @param p Position à convertir
             * @return Indice = y * width + x
             */
            int index(Position p) const;

        private:
            int w_ = 0;
            int h_ = 0;

            std::vector<bool> walls_;
            std::vector<bool> goals_;
            std::vector<bool> floor_;
};


} // namespace sokoban

#endif // SOKOBAN_LEVEL_H