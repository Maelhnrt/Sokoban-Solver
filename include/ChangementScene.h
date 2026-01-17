
#ifndef SOKOBAN_CHANGEMENT_SCENE_H
#define SOKOBAN_CHANGEMENT_SCENE_H

#include "../include/Scene.h"

namespace sokoban {
    enum class SceneType {Menu, Jeu, Victoire, Regles, Score, Editeur, Credit, Niveau, Quitter};

    class ChangementScene {
        public:
            ChangementScene();
            /**
             * Change la scene courante et dessine la nouvelle scene dans la fenêtre
             * @param fenetre fenetre courante du jeu 
             * 
             */
            void changerScene(SceneType s, int niveau = 0);

            /**
             * Permet de récuperer la scène courante
             * 
             */
            SceneType getSceneCurr() const;

            // récupérer le niveau sélectionné
            int getNiveauSelect() const;

        private:
            SceneType sceneCurr = SceneType::Menu;
            int niveauSelect = 0;
    };
}

#endif