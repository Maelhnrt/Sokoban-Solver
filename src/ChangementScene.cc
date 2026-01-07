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
    void ChangementScene::changerScene(SceneType s){
        sceneCurr = s;
    }
    /**
     * Récupère la scène courante
     */
    SceneType ChangementScene::getSceneCurr() const{
        return sceneCurr;
    }
}