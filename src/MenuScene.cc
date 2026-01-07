#include "../include/MenuScene.h"

#include <iostream>
#include <vector>

namespace sokoban {
    MenuScene::MenuScene(std::vector<std::string> opt, ChangementScene& m)
    : manager(m)
    {
        if(!police.loadFromFile("asset/police/Minecraft.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        /**
         * Titre
         */
        titre.setFont(police);
        titre.setString("SOKOBAN");
        titre.setCharacterSize(80);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(100, 50);

        //std::vector<std::string> tabTexteMenu = {"Jouer", "Selection du Niveau", "Regles", "Score", "Quitter"};
        /**
         * Menu
         */
        // Rectangle des boutons
        for (int i = 0; i < opt.size(); ++i) {
            float x = 100;
            float y = 200 + (i  * 120);

            // Rectangle du bouton
            sf::RectangleShape rect(sf::Vector2f(400, 60));
            rect.setPosition(x, y);
            boutons.push_back(rect);

            // numéro du niveau
            sf::Text txt;
            txt.setFont(police);
            txt.setString(opt[i]);
            txt.setCharacterSize(30);
            txt.setFillColor(sf::Color::Black);
            // Centrage du texte
            txt.setPosition(x + 150, y + 20);
            options.push_back(txt);
        }
    }
    
    void MenuScene::gererEvenement(sf::Event& event) {
        /**
         * Si un bouton du menu est cliqué
         */
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
                for (int i = 0; i < boutons.size(); ++i) {
                    // Si on clique sur un bouton d'une option
                    if (boutons[i].getGlobalBounds().contains(mousePos)) {
                        std::cout << "" << std::endl;
                        switch(i){
                            case 0:
                                manager.changerScene(SceneType::Jeu);
                                break;
                            case 1:
                                manager.changerScene(SceneType::Niveau);
                                break;
                            case 2:
                                manager.changerScene(SceneType::Regles);
                                break;
                            case 3:
                                manager.changerScene(SceneType::Score);
                                break;
                            case 4:
                                manager.changerScene(SceneType::Quitter);
                                break;
                        }
                    }
                }
            }
        }
        /**
         * Si un bouton du menu est survolé
         */
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            for (int i = 0; i < boutons.size(); ++i) {
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                    boutons[i].setFillColor(sf::Color(150, 150, 150)); 
                } else {
                    boutons[i].setFillColor(sf::Color::White);
                }
            }
        }
    }

    void MenuScene::mettreAJour() {
    }

    void MenuScene::dessiner(sf::RenderWindow& window) {
        window.draw(titre);
        for (int i = 0; i < boutons.size(); ++i) {
            window.draw(boutons[i]);
            window.draw(options[i]);
        }
    }
}