
#ifndef SOKOBAN_CHANGEMENT_SCENE_H
#define SOKOBAN_CHANGEMENT_SCENE_H

#include "../include/Scene.h"
#include "Game.h"

namespace sokoban {
    enum class SceneType {Menu, Jeu, Victoire, Regles, Score, Editeur, Credit, Niveau, Quitter};
    /**
     * @class ChangementScene
     * @brief Classe qui permet de gerer les changement de scene et d'indiquer la scene courante 
     */
    class ChangementScene {
        public:
            ChangementScene();
            /**
             * @brief Change la scene courante et dessine la nouvelle scene dans la fenêtre
             * 
             * @param s scene courante du jeu
             * @param niveau niveau vers lequel on veut aller
             * @param estBonus vrai si le niveau est un niveau bonus faux sinon 
             * 
             */
            void changerScene(SceneType s, int niveau = 0, bool estBonus = false);

            /**
             * @return Retourne la scene courante
             */
            SceneType getSceneCurr() const;

            /**
             * @return Retourne le niveau courant
             */
            int getNiveauSelect() const;
            /**
             * @return retourne vrai si le niveaux est bonus faux sinon
             */
            bool getEstBonus() const;

        private:
            SceneType sceneCurr = SceneType::Menu;
            int niveauSelect = 0;
            bool estBonus_ = false;
    };
}

#endif