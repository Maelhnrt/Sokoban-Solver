#ifndef SOKOBAN_LEVEL_H
#define SOKOBAN_LEVEL_H

#include "Position.h"
#include <vector>

namespace sokoban {
        
    /**
     * @class Level
     * 
     * @brief Représentation statique d'un niveau Sokoban.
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
             * @brief Construit un niveau vide.
             */
            Level();

            /**
             * @brief Construit un niveau vide de dimensions données.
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
             * @brief Indique si une position est dans les bornes du niveau.
             *
             * @param p Position à tester
             * 
             * @return Retourne vrai si la position est dans les limites du niveaux faux sinon
             */
            bool inBounds(Position p) const;

            /**
             * @brief Indique si une case est un mur.
             *
             * @param p Position à tester
             * 
             * @return Retourne vrai si la position est un mur faux sinon
             */
            bool isWall(Position p) const;

            /**
             * @brief Indique si une case est un objectif (goal).
             *
             * @param p Position à tester
             * 
             * @return Retourne vrai si la position est un objectif faux sinon
             */
            bool isGoal(Position p) const;

            /**
             * @brief Indique si une case est un sol où le joueur peut aller
             *
             * @param p Position à tester
             * 
             * @return Retourne vrai si la case est un sol faux sinon
             */
            bool isFloor(Position p) const;

            /**
             * @brief Définit ou retire un mur sur une case.
             * 
             * @param p Position à modifier
             * @param value true pour mettre un mur, false pour l'enlever
             */
            void setWall(Position p, bool value);

            /**
             * @brief Définit ou retire un objectif sur une case
             *
             * @param p Position à modifier
             * @param value true pour mettre un objectif, false pour l'enlever
             */
            void setGoal(Position p, bool value);

            /**
             * @brief Définit ou retire un sol sur une case
             *
             * @param p Position à modifier
             * @param value true pour mettre un sol, fase pour l'enlever
             */
            void setFloor(Position p, bool value);

            /**
             * @brief Convertit une position (x, y) en indice linéaire.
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