
#ifndef CHANGEMENT_SCENE_H
#define CHANGEMENT_SCENE_H

#include "../include/Scene.h"

namespace sokoban {
    enum class SceneType {Menu, Jeu, Victoire, Regles, Score, Niveau, Quitter};

    class ChangementScene {
        public:
            ChangementScene();
            /**
             * Change la scene courante et dessine la nouvelle scene dans la fenêtre
             * 
             * @param s type de la nouvelle scene
             * @param sc Nouvelle scene du jeu
             * @param fenetre fenetre courante du jeu 
             * 
             */
            void changerScene(SceneType s, Scene &sc, sf::RenderWindow fenetre, int niveau = 0);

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