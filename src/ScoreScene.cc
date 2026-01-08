#include "../include/ScoreScene.h"
#include <iostream>
#include <fstream>
#include <iomanip>

namespace sokoban {

ScoreScene::ScoreScene(ChangementScene& m) : manager(m) {
    if (!police.loadFromFile("asset/police/Minecraft.ttf")) {
        std::cerr << "Erreur : Police introuvable dans asset/" << std::endl;
    }

    titre.setFont(police);
    titre.setString("TABLEAU DES SCORES");
    titre.setCharacterSize(50);
    titre.setFillColor(sf::Color::Yellow);
    titre.setPosition(150, 40);

    chargerMeilleursScores();
}

void ScoreScene::chargerMeilleursScores() {
    // On suppose un fichier formaté ainsi : niveau coups temps
    std::ifstream fichier("sauvegarde/scores.txt");
    int niveau, coups;
    float temps;

    int i = 0;
    // On lit les scores ligne par ligne
    while (fichier >> niveau >> coups >> temps) {
        sf::Text txt;
        txt.setFont(police);
        
        // Formatage de la ligne de score
        std::string scoreStr = "Niveau " + std::to_string(niveau) + " : " +
                               std::to_string(coups) + " coups | " +
                               std::to_string(static_cast<int>(temps)) + " sec";
        
        txt.setString(scoreStr);
        txt.setCharacterSize(24);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(150, 130 + (i * 35));
        
        lignesScores.push_back(txt);
        i++;
    }

    if (lignesScores.empty()) {
        sf::Text vide;
        vide.setFont(police);
        vide.setString("Aucun score enregistre");
        vide.setCharacterSize(20);
        vide.setPosition(250, 250);
        lignesScores.push_back(vide);
    }
}

void ScoreScene::gererEvenement(sf::Event& event) {
    // Retour au menu si on appuie sur Echap ou si on clique n'importe où
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            manager.changerScene(SceneType::Menu); //
        }
    }
    
    // Optionnel : clic pour retour
    if (event.type == sf::Event::MouseButtonPressed) {
         manager.changerScene(SceneType::Menu);
    }
}

void ScoreScene::mettreAJour() {}

void ScoreScene::dessiner(sf::RenderWindow& window) {
    window.draw(titre);
    for (const auto& ligne : lignesScores) {
        window.draw(ligne);
    }
    
    // Instruction de retour
    sf::Text info;
    info.setFont(police);
    info.setString("Appuyez sur n'importe quelle touche pour revenir");
    info.setCharacterSize(15);
    info.setPosition(200, 550);
    window.draw(info);
}

} // namespace sokoban