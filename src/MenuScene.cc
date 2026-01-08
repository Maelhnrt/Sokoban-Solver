#include "../include/MenuScene.h"

#include <iostream>
#include <vector>

namespace sokoban {
    MenuScene::MenuScene(std::vector<std::string> opt, std::vector<SceneType> ordre, ChangementScene& m)
    : manager(m), progression("sauvegarde/progression.txt")
    {
        if(!police.loadFromFile("asset/police/Minecraft.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        optOrdre = ordre;
        /**
         * Titre
         */
        titre.setFont(police);
        titre.setString("SOKOBAN");
        titre.setCharacterSize(80);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(200, 50);
        /**
         * Menu
         */
        // Rectangle des boutons
        for (size_t i = 0; i < opt.size(); i++) {
            float x = 200;
            float y = 200 + (i  * 65);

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
                for (size_t i = 0; i < boutons.size(); i++) {
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                   if (optOrdre[i] == SceneType::Jeu) {
                        // On récupère le niveau max depuis progression.txt
                        int niveauACharger = progression.chargerNiveauMax();
                        
                        std::cout << "Bouton Jouer pressé. Chargement du niveau : " << niveauACharger << "\n";
                        
                        // On envoie ce niveau au manager
                        manager.changerScene(SceneType::Jeu, niveauACharger);
                    } else {
                        // Pour les autres boutons comportement normal
                        manager.changerScene(optOrdre[i]);
                    }
                    break;
                }
            }
        }
        }

        /**
         * Si un bouton du menu est survolé
         */
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            for (size_t i = 0; i < boutons.size(); i++) {
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                    boutons[i].setFillColor(sf::Color::Blue);
                    options[i].setFillColor(sf::Color::White);
                    //bool surUnBouton = true;
                } else {
                    boutons[i].setFillColor(sf::Color::White);
                    options[i].setFillColor(sf::Color::Black);
                }
                //sf::Cursor curseur;
                /*if (surUnBouton) {
                    // Charge le curseur "Main" (système)
                    if (curseur.loadFromSystem(sf::Cursor::Hand)) {
                        window.setMouseCursor(curseur);
                    }
                } else {
                    // Remet le curseur flèche classique
                    if (curseur.loadFromSystem(sf::Cursor::Arrow)) {
                        window.setMouseCursor(curseur);
                    }
                }*/
            }
        }
    }

    void MenuScene::mettreAJour() {
    }

    void MenuScene::dessiner(sf::RenderWindow& window) {
        window.draw(titre);
        for (size_t i = 0; i < boutons.size(); i++) {
            window.draw(boutons[i]);
            window.draw(options[i]);
        }
    }
}