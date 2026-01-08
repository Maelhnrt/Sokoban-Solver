#include "../include/ScoreScene.h"
#include <iostream>
#include <fstream>
#include <iomanip>

namespace sokoban {

 /**
 * Constructeur  scène des scores
 * @param m Référence au gestionnaire de changement de scène.
 */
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
/**
 * Lit le fichier scores.txt et génère le textes pour l'affichage
 */
void ScoreScene::chargerMeilleursScores() {
    lignesScores.clear();
    // On suppose un fichier comme ca : niveau coups temps
    std::ifstream fichier("sauvegarde/scores.txt");
    if (!fichier.is_open()) return;    
    int niveau, coups;
    float temps;

    int i = 0;
    // On lit les scores ligne par ligne
    while (fichier >> niveau >> coups >> temps) {
        sf::Text txt;
        txt.setFont(police);
        
        // Formatage des scores (ex: "Niveau 1 : 12 coups | 45 sec")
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

    // cas où le fichier est vide ou inexistant
    if (lignesScores.empty()) {
        sf::Text vide;
        vide.setFont(police);
        vide.setString("Aucun score enregistre");
        vide.setCharacterSize(20);
        vide.setPosition(250, 250);
        lignesScores.push_back(vide);
    }
}

/**
 * Gère les entrées utilisateur pour quitter la scène des scores
 * @param event L'événement SFML 
 */
void ScoreScene::gererEvenement(sf::Event& event) {
    // Retour au menu si on appuie sur Echap ou si on clique n'importe où
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            manager.changerScene(SceneType::Menu); //
        }
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
         manager.changerScene(SceneType::Menu);
    }
}

void ScoreScene::mettreAJour() {
    chargerMeilleursScores();
}

/**
 * @param window La fenêtre de rendu SFML.
 */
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

} 