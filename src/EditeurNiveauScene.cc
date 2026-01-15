#include "../include/EditeurNiveauScene.h"

#include <iostream>
#include <map>
#include <string>

namespace sokoban {
    EditeurNiveauScene::EditeurNiveauScene(ChangementScene& m)
    : manager(m), 
    joueurPlace(false)
    {
        /**
         * Chargement des assets
         */
        //police
        if(!police.loadFromFile("asset/police/Minecraft.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        //textures
        std::string cheminAsset = "asset/graphics/";
        if(!textures_[TypeOutil::Mur].loadFromFile(cheminAsset + "SOKOBAN_WALL.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::Caisse].loadFromFile(cheminAsset + "SOKOBAN_CRATE.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::Objectif].loadFromFile(cheminAsset + "SOKOBAN_GROUND_GOAL.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::Joueur].loadFromFile(cheminAsset + "SOKOBAN_PLAYER.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::Sol].loadFromFile(cheminAsset + "SOKOBAN_GROUND.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::CaisseSurObj].loadFromFile(cheminAsset + "SOKOBAN_CRATE_GOAL.png"))std::cerr << "Err texture player\n";
        if(!textures_[TypeOutil::JoueurSurObj].loadFromFile(cheminAsset + "SOKOBAN_GROUND_PLAYER_GOAL.png"))std::cerr << "Err texture player\n";
        
        titre.setFont(police);
        titre.setString("EDITEUR DE NIVEAU");
        titre.setCharacterSize(50);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(350, 10);
        /**
         * Création des boutons
         */
        std::map<std::string, TypeOutil> textesBoutonsOutils = {
            {"Caisse", TypeOutil::Caisse}, 
            {"Objectif", TypeOutil::Objectif}, 
            {"Mur", TypeOutil::Mur}, 
            {"Joueur", TypeOutil::Joueur}, 
            {"Joueur Sur Objectif", TypeOutil::JoueurSurObj}, 
            {"Caisse Sur Objectif", TypeOutil::CaisseSurObj}, 
            {"Sol", TypeOutil::Sol}};
            struct ConfigBtn { std::string label; TypeOutil type; };

            std::vector<ConfigBtn> configBoutons = {
                {"Mur", TypeOutil::Mur},
                {"Caisse", TypeOutil::Caisse},
                {"Objectif", TypeOutil::Objectif},
                
                {"Joueur", TypeOutil::Joueur},
                {"Sol", TypeOutil::Sol},
                {"Caisse Obj", TypeOutil::CaisseSurObj},
                {"Joueur Obj", TypeOutil::JoueurSurObj}
            };

            float tailleCarre = 100.0f;
            float espace = 10.0f;
            float startX = 10.0f;
            float startY = 600.0f;
            float startY_2 = 0.0f;
            int index = 0;
            /**
             * Affichage des boutons de l'editeur avec image
             */
            for(const auto& config : configBoutons) {
                BoutonOutil b;
                b.type = config.type;
                b.aUnSprite = true;

                float x, y;
                if(index < 5){
                    x = startX;
                    y = startY - index * (tailleCarre + espace);
                    startY_2 = y;
                } else {
                    x = startX + espace + tailleCarre;
                    y = startY_2 + (index-5) * (tailleCarre + espace);
                }
                

                b.rect.setSize(sf::Vector2f(tailleCarre, tailleCarre));
                b.rect.setPosition(x, y);
                b.rect.setFillColor(sf::Color(50, 50, 50));
                b.rect.setOutlineColor(sf::Color::White);
                b.rect.setOutlineThickness(2);
                b.sprite.setTexture(textures_[config.type]); 
                
                float scale = (tailleCarre * 0.6f) / b.sprite.getLocalBounds().width;
                b.sprite.setScale(scale, scale);

                float spriteX = x + (tailleCarre - b.sprite.getGlobalBounds().width) / 2;
                float spriteY = y + 10;
                b.sprite.setPosition(spriteX, spriteY);

                b.texte.setFont(police);
                b.texte.setString(config.label);
                b.texte.setCharacterSize(14);
                b.texte.setFillColor(sf::Color::White);

                sf::FloatRect boundsTexte = b.texte.getLocalBounds();
                float textX = x + (tailleCarre - boundsTexte.width) / 2;

                float textY = y + tailleCarre - boundsTexte.height - 10; 
                b.texte.setPosition(textX, textY);

                boutonsInterface_.push_back(b);
                
                index++;
            }
            /**
             * Affichage de la grille initiale
             */
            int nbColonnes = 10;
            int nbLignes = 10;
            float tailleCase = 64.0f; // Taille d'une tuile (ex: 64x64 pixels)
            float decalageX = 300.0f;  // Marge à gauche de l'écran
            float decalageY = 75.0f;
            for(int x = 0; x < nbColonnes; x++){
                for(int y = 0; y < nbLignes; y++){
                    CaseGrille cg;
                    sf::Sprite spr;
                    spr.setTexture(textures_[TypeOutil::Sol]);
                    spr.setPosition(decalageX + x * tailleCase, decalageY + y * tailleCase);
                    float scale = 64 / spr.getLocalBounds().width;
                    spr.setScale(scale, scale);
                    cg.sprite = spr;
                    cg.type = TypeOutil::Sol;
                    boutonsPlateau_.push_back(cg);
                }
            }
            //bouton ajouter caisse
            //bouton ajouter objectif
            //bouton ajouter mur
            //bouton ajouter joueur
            //bouton reset
            //tester
            //ajouter au jeu
    }
    
    void EditeurNiveauScene::gererEvenement(sf::Event& event) {
        /**
         * Retour au menu
         */
        if(event.type == sf::Event::KeyPressed){
            if(event.key.code == sf::Keyboard::Escape){
                manager.changerScene(SceneType::Menu);
            }
        }
        /**
         * Bouton survolé
         */
        if(event.type == sf::Event::MouseMoved){
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            for(auto& i : boutonsInterface_){
                if(i.rect.getGlobalBounds().contains(mousePos)){
                    i.rect.setFillColor(sf::Color(80, 80, 80));
                }else{
                    i.rect.setFillColor(sf::Color(50, 50, 50));
                }
            }
            for(auto& i : boutonsPlateau_){
                if(i.sprite.getGlobalBounds().contains(mousePos)){
                    i.sprite.setColor(sf::Color(255, 255, 255));
                }else{
                    i.sprite.setColor(sf::Color(225, 225, 225));
                }
            }
        }
    }

    void EditeurNiveauScene::mettreAJour() {
    }

    void EditeurNiveauScene::dessiner(sf::RenderWindow& window) {
        window.draw(titre);
        for(const auto& b : boutonsInterface_){
            window.draw(b.rect);
            window.draw(b.texte);
            if(b.aUnSprite){
                window.draw(b.sprite);
            }
        }
        for(const auto& b : boutonsPlateau_){
            window.draw(b.sprite);
        }
        
    }
}