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
    titre.setPosition(350, 40);

    chargerMeilleursScores();
}
/**
 * Lit le fichier scores.txt et génère le textes pour l'affichage
 */
void ScoreScene::chargerMeilleursScores() {
    lignesScores.clear();
    // On suppose un fichier comme ca : niveau coups temps
    std::ifstream fichier("sauvegarde/scores.txt");
    if (!fichier.is_open()) {
        sf::Text vide;
        vide.setFont(police);
        vide.setString("Aucun score enregistre");
        vide.setCharacterSize(20);
        vide.setPosition(450, 250);
        lignesScores.push_back(vide);
        return;
    }

    int niveau, coups;
    float temps;
    int i = 0;

    const int MAX_PAR_COLONNE = 10;
    const float X_COL1 = 250.f;
    const float X_COL2=  750.f;
    const float Y_DEPART = 130.f;
    const float ESPACE_Y = 35.f;

    // On lit les scores ligne par ligne
    while (fichier >> niveau >> coups >> temps) {
        sf::Text txtNiveau;
        txtNiveau.setFont(police);
        txtNiveau.setCharacterSize(24);
        txtNiveau.setString("Niveau " + std::to_string(niveau));

        if (niveau <= 4){
            txtNiveau.setFillColor(sf::Color::Green); //Facile=Vert
        }   
        else if (niveau <= 9){
             txtNiveau.setFillColor(sf::Color(255, 165, 0)); //moyen=Orange
        }
        else{
            txtNiveau.setFillColor(sf::Color::Red);//difficile=Orange
        }

        sf::Text txtInfos;
        txtInfos.setFont(police);
        txtInfos.setCharacterSize(24);
        txtInfos.setFillColor(sf::Color::White);

        // Formatage des scores (ex: "Niveau 1 : 12 coups | 45 sec")
        std::string infoStr = " : " + std::to_string(coups) + " coups | " +
                                     std::to_string(static_cast<int>(temps)) + " s";
        
        txtInfos.setString(infoStr);

        float posX, posY;

        if (i < MAX_PAR_COLONNE) {
            //colonne1
            posX= X_COL1;
            posY= Y_DEPART + (i* ESPACE_Y);
        }else{
            //colonne2
            posX= X_COL2;
            posY= Y_DEPART + ((i-MAX_PAR_COLONNE)* ESPACE_Y);
        }
        
        txtNiveau.setPosition(posX, posY);
        float largeurNiveau = txtNiveau.getLocalBounds().width;
        txtInfos.setPosition(posX + largeurNiveau, posY);
        lignesScores.push_back(txtNiveau);
        lignesScores.push_back(txtInfos);

        i++;
    }

    // cas où le fichier est vide ou inexistant
    if (lignesScores.empty()) {
        sf::Text vide;
        vide.setFont(police);
        vide.setString("Aucun score enregistre");
        vide.setCharacterSize(20);
        vide.setPosition(450, 250);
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
        manager.changerScene(SceneType::Menu); //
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
    info.setPosition(500, 650);
    window.draw(info);
}

} 