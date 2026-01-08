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
    titre.setPosition(200, 50);

    size_t niveauMax = progression.chargerNiveauMax(); 

    //nb de niveaux existants
    size_t nbNiveauxTotal = 12;
    for (size_t i = 0; i < nbNiveauxTotal; ++i) {
        float x = 100 + (i % 5) * 120;
        float y = 200 + (i / 5) * 120;

        // Rectangle du bouton
        sf::RectangleShape rect(sf::Vector2f(80, 80));
        rect.setPosition(x, y);

        // Si le niveau est verrouillé on  met en gris sinon en bleu
        if (i > niveauMax) {
            rect.setFillColor(sf::Color(100, 100, 100)); 
        } else {
            rect.setFillColor(sf::Color::Blue);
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
}

void SelectionNiveauScene::gererEvenement(sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);

            int maxDeverrouille = progression.chargerNiveauMax();

            for (size_t i = 0; i < boutons.size(); ++i) {
                // Si on clique sur un bouton d'un lv qui est débloqué
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                    if (static_cast<int>(i) <= maxDeverrouille) {
                        std::cout << "Lancement du niveau " << i << std::endl;
                        manager.changerScene(SceneType::Jeu, static_cast<int>(i));                    }
                }
            }
        }
    }
}

void SelectionNiveauScene::mettreAJour() {
    size_t niveauMax = progression.chargerNiveauMax(); 

    for (size_t i = 0; i < boutons.size(); ++i) {
        if (i > niveauMax) {
            boutons[i].setFillColor(sf::Color(100, 100, 100)); // Gris si verrouillé
        } else {
            boutons[i].setFillColor(sf::Color::Blue); // Bleu si débloqué
        }
    }
}
void SelectionNiveauScene::dessiner(sf::RenderWindow& window) {
    window.draw(titre);
    for (size_t i = 0; i < boutons.size(); ++i) {
        window.draw(boutons[i]);
        window.draw(textesBoutons[i]);
    }
}

} 