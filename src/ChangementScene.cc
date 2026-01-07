#include "../include/ChangementScene.h"
#include <string>


namespace sokoban {
    /**
     * Constructeur de changementScene
     * 
     * Par defaut la scene courante est Menu au demarage du jeu
     */
    ChangementScene::ChangementScene() : sceneCurr(SceneType::Menu){}
    /**
     * Change la scene courante
     */
    void ChangementScene::changerScene(SceneType s, int niveau) { 
    sceneCurr = s;
    niveauSelect = niveau; // Mémorise le niveau choisi
}
    /**
     * Récupère la scène courante
     */
    SceneType ChangementScene::getSceneCurr() const{
        return sceneCurr;
    }

    // Retourne le niveau sélectionné
    int ChangementScene::getNiveauSelect() const {
        return niveauSelect;
    }
}