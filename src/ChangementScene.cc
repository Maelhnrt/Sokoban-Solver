#include "../include/ChangementScene.h"

#include <string>
#include <SFML/Window.hpp>

namespace sokoban {
    
     // Constructeur de changementScene
     // Par defaut la scene courante est Menu au demarage du jeu
    ChangementScene::ChangementScene() : sceneCurr(SceneType::Menu){}

    void ChangementScene::changerScene(SceneType s, int niveau, bool estBonus){
        sceneCurr = s;
        estBonus_ = estBonus;
        niveauSelect = niveau; // Mémorise le niveau choisi
    }

    SceneType ChangementScene::getSceneCurr() const{
        return sceneCurr;
    }


    int ChangementScene::getNiveauSelect() const {
        return niveauSelect;
    }

    bool ChangementScene::getEstBonus() const{
        return estBonus_;
    }
}