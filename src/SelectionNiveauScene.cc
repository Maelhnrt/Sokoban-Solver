#include "../include/SelectionNiveauScene.h"
#include <iostream>

namespace sokoban {

SelectionNiveauScene::SelectionNiveauScene(ChangementScene& m) : manager(m), progression("sauvegarde/progression.txt") {
    // Chargement de la police
    if (!police.loadFromFile("asset/police/Minecraft.ttf")) {
        std::cerr << "Erreur : Police introuvable dans asset/" << std::endl;
    }

    // titre
    titre.setFont(police);
    titre.setString("Selection du Niveau");
    titre.setCharacterSize(40);
    titre.setFillColor(sf::Color::White);
    titre.setPosition(450, 50);

    size_t niveauMax = progression.chargerNiveauMax(); 

    //nb de niveaux existants
    size_t nbNiveauxTotal = 15;
    for (size_t i = 0; i < nbNiveauxTotal; ++i) {
        float x = 375 + (i % 5) * 120;
        float y = 200 + (i / 5) * 120;

        // Rectangle du bouton
        sf::RectangleShape rect(sf::Vector2f(80, 80));
        rect.setPosition(x, y);

        // Si le niveau est verrouillé on  met en gris sinon en bleu
        if (i > niveauMax) {
            rect.setFillColor(sf::Color(100, 100, 100));
            rect.setOutlineColor(sf::Color::White);
            rect.setOutlineThickness(2); 
        } else {
            rect.setFillColor(sf::Color::Blue);
            rect.setOutlineColor(sf::Color::White);
            rect.setOutlineThickness(2);
        }
        boutons.push_back(rect);

        // numéro du niveau
        sf::Text txt;
        txt.setFont(police);
        txt.setString(std::to_string(i));
        txt.setCharacterSize(30);
        txt.setFillColor(sf::Color::White);
        // Centrage du texte
        txt.setPosition(x + 25, y + 20);
        textesBoutons.push_back(txt);
    }
    /**
         * Bouton Retour
         */
        float x = 150;
        float y = 600;

        // Rectangle du bouton
        sf::RectangleShape rect(sf::Vector2f(300, 40));
        rect.setPosition(x, y);
        rect.setOutlineColor(sf::Color(100, 100, 10));
        rect.setOutlineThickness(2);
        boutons.push_back(rect);
        

        // texte du bouton
        sf::Text txt;
        txt.setFont(police);
        txt.setString("Retour au Menu");
        txt.setCharacterSize(30);
        txt.setFillColor(sf::Color::Black);
        // Centrage du texte
        txt.setPosition(x + 20, y + 5);
        textesBoutons.push_back(txt);
}

void SelectionNiveauScene::gererEvenement(sf::Event& event) {
    int maxDeverrouille = progression.chargerNiveauMax();
    /**
     * Si un bouton est cliqué
     */
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
        if (event.mouseButton.button == sf::Mouse::Left) {
            for (size_t i = 0; i < boutons.size(); ++i) {
                //Si on clique sur le bouton de retour au menu
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                    if(i == boutons.size()-1){
                        std::cout << "Retour au menu\n";
                        manager.changerScene(SceneType::Menu);
                    }else
                    // Si on clique sur un bouton d'un lv qui est débloqué
                    if (static_cast<int>(i) <= maxDeverrouille) {
                        std::cout << "Lancement du niveau " << i << std::endl;
                        manager.changerScene(SceneType::Jeu, static_cast<int>(i));
                    }
                }
            }
        }
    }
    /**
     * Si echap est appuyé --> retour au menu
     */
    if (event.type == sf::Event::KeyPressed) {
        if(event.key.code == sf::Keyboard::Escape){
            manager.changerScene(SceneType::Menu);
        }
    }
    /**
     * Si un bouton est survolé
     */
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos(static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y));
        int niveauMax = progression.chargerNiveauMax();
        for (size_t i = 0; i < boutons.size(); ++i) {
            bool boutonRetour = i == boutons.size() -1;
            /**
             * Si le bouton est survolé
             */
            if (boutons[i].getGlobalBounds().contains(mousePos)) {
                if(boutonRetour){
                    boutons[i].setFillColor(sf::Color::Blue);
                    textesBoutons[i].setFillColor(sf::Color::White);
                    /**
                     * Niveau non dévérouillé
                     */
                }else if(static_cast<int>(i) > niveauMax){
                    boutons[i].setFillColor(sf::Color(140, 140, 140));
                    textesBoutons[i].setFillColor(sf::Color::White);
                }else{
                    boutons[i].setFillColor(sf::Color::White);
                    textesBoutons[i].setFillColor(sf::Color::Blue);
                }
            /**
             * Si le bouton n'est pas survolé : couleur normal
             */
            } else {
                if(boutonRetour){
                    boutons[i].setFillColor(sf::Color::White);
                    textesBoutons[i].setFillColor(sf::Color::Black);
                    /**
                     * Niveau non dévérouillé
                     */
                }else if(static_cast<int>(i) > niveauMax){
                    boutons[i].setFillColor(sf::Color(100, 100, 100));
                    textesBoutons[i].setFillColor(sf::Color::White);
                    /**
                     * Niveau dévérouillé
                     */
                }else{
                    boutons[i].setFillColor(sf::Color::Blue);
                    textesBoutons[i].setFillColor(sf::Color::White);
                }
                
            }
        }
    }
}

void SelectionNiveauScene::mettreAJour() {
}

void SelectionNiveauScene::dessiner(sf::RenderWindow& window) {
    window.draw(titre);
    for (size_t i = 0; i < boutons.size(); ++i) {
        window.draw(boutons[i]);
        window.draw(textesBoutons[i]);
    }
}

} 