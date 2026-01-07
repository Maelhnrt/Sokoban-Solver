#include "../include/MenuScene.h"
#include <iostream>

namespace sokoban {
    MenuScene::MenuScene(){
        if(!police.loadFromFile("../asset/police/Minecraft.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        titre.setFont(police);
        titre.setString("SOKOBAN");
        titre.setCharacterSize(80);
        titre.setFillColor(sf::Color::White);
    }
}