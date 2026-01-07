
#ifndef CHANGEMENT_SCENE_H
#define CHANGEMENT_SCENE_H

namespace sokoban {
    enum class SceneType {Menu, Jeu, Victoire, Regles, Score, Niveau, Quitter};

    class ChangementScene {
        public:
            ChangementScene();
            /**
             * Change la scene courante en s
             * 
             */
            void changerScene(SceneType s);

            /**
             * Permet de récuperer la scène courante
             * 
             */
            SceneType getSceneCurr() const;
        private:
            SceneType sceneCurr = SceneType::Menu;
    };
}

#endif