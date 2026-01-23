#include "../include/SelectionNiveauScene.h"
#include "../include/EditeurNiveauScene.h"
#include <iostream>


namespace sokoban {

    SelectionNiveauScene::SelectionNiveauScene(ChangementScene& m, EditeurNiveauScene &ed) 
        : manager(m),
        progression("sauvegarde/progression.txt"),
        editeur_(ed)
        {

        // Chargement de la police
        if (!police.loadFromFile("asset/police/Minecraft.ttf")) {
            std::cerr << "Erreur : Police introuvable dans asset/" << std::endl;
        }
        //=============================
        //=========== TITRE ===========
        //=============================
        titre.setFont(police);
        titre.setString("Selection du Niveau");
        titre.setCharacterSize(40);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(450, 50);

    

        int niveauMax = progression.chargerNiveauMax();
        estBonus_ = false;

        //=============================================
        //=========== BOUTON NIVEAU NORMAUX ===========
        //=============================================
        int nbNiveauxTotal = 15;
        for (int i = 0; i < nbNiveauxTotal; ++i) {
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

            // numéro du niveau
            sf::Text txt;
            txt.setFont(police);
            txt.setString(std::to_string(i));
            txt.setCharacterSize(30);
            txt.setFillColor(sf::Color::White);
            // Centrage du texte
            txt.setPosition(x + 25, y + 20);
            BoutonNiveau b = {i, rect, txt};
            boutonsNormaux_.push_back(b);
        }
        //===========================================
        //=========== BOUTON NIVEAU BONUS ===========
        //===========================================
        std::vector<int> lvlName = editeur_.getNbNiveauEd();
        for (size_t i = 0; i < lvlName.size(); ++i) {
            float x = 375 + (i % 5) * 120;
            float y = 200 + (i / 5) * 120;

            // Rectangle du bouton
            sf::RectangleShape rect(sf::Vector2f(80, 80));
            rect.setPosition(x, y);
            rect.setFillColor(sf::Color(102, 51, 153));
            rect.setOutlineColor(sf::Color::White);
            rect.setOutlineThickness(2);

            // numéro du niveau
            sf::Text txt;
            txt.setFont(police);
            txt.setString(std::to_string(lvlName[i]));
            txt.setCharacterSize(30);
            txt.setFillColor(sf::Color::White);
            // Centrage du texte
            txt.setPosition(x + 25, y + 20);
            BoutonNiveau b = {lvlName[i], rect, txt};
            boutonsBonus_.push_back(b);
        }
        //=====================================
        //=========== BOUTON OUTILS ===========
        //=====================================
        //RESET
        std::vector<Position> pos = {{150, 600}, {830, 600}, {950, 50}};
        std::vector<std::string> tabTxt = {"Retour au Menu", "Vos Niveaux", "Reset Progression"};
        int index = -2;
        for(size_t i = 0; i < 3; i++){
            sf::RectangleShape rect(sf::Vector2f(300, 40));
            rect.setPosition(pos[i].x, pos[i].y);
            rect.setOutlineThickness(2);
            // texte du bouton
            sf::Text txt;
            txt.setFont(police);
            txt.setString(tabTxt[i]);
            txt.setCharacterSize(30);
            if(i != 2){
                txt.setFillColor(sf::Color::Black);
                rect.setFillColor(sf::Color::White);
                rect.setOutlineColor(sf::Color(100, 100, 10));
            }else{
                txt.setFillColor(sf::Color::White);
                rect.setFillColor(sf::Color(180, 0, 0));
                rect.setOutlineColor(sf::Color::White);
            }
            // Centrage du texte
            txt.setPosition(pos[i].x + 20, pos[i].y + 2);
            BoutonNiveau b = {index, rect, txt};
            boutonsOutils_.push_back(b);
            index++;
        }
    }

    void SelectionNiveauScene::gererEvenement(sf::Event& event) {
        /**
         * Si un bouton est cliqué
         */
        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            if (event.mouseButton.button == sf::Mouse::Left) {
                gererCliqueSouris(mousePos);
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
            gererSurvoleBoutons(mousePos);
        }
    }

    void SelectionNiveauScene::mettreAJour() {
        std::vector<int> lvlName = editeur_.getNbNiveauEd();
        size_t nbBoutonsOptions = boutonsBonus_.size();
        if(lvlName.size() != nbBoutonsOptions){
            boutonsBonus_.clear();
            for (size_t i = 0; i < lvlName.size(); ++i) {
                float x = 375 + (i % 5) * 120;
                float y = 200 + (i / 5) * 120;

                // Rectangle du bouton
                sf::RectangleShape rect(sf::Vector2f(80, 80));
                rect.setPosition(x, y);
                rect.setFillColor(sf::Color(102, 51, 153));
                rect.setOutlineColor(sf::Color::White);
                rect.setOutlineThickness(2);

                // numéro du niveau
                sf::Text txt;
                txt.setFont(police);
                txt.setString(std::to_string(lvlName[i]));
                txt.setCharacterSize(30);
                txt.setFillColor(sf::Color::White);
                // Centrage du texte
                txt.setPosition(x + 25, y + 20);

                BoutonNiveau b = {lvlName[i], rect, txt};
                boutonsBonus_.push_back(b);
            }
        }
    }


    void SelectionNiveauScene::dessiner(sf::RenderWindow& window) {
        window.draw(titre);
        mettreAJour();
        std::vector<BoutonNiveau> curr = estBonus_ ? boutonsBonus_ : boutonsNormaux_;
        for(auto &i : curr){
            window.draw(i.rect);
            window.draw(i.txt);
        }
        for(auto &i : boutonsOutils_){
            window.draw(i.rect);
            window.draw(i.txt);
        }
    }


//================================================================================================
//                                  FONCTION INTERNE DE LA CLASSE
//================================================================================================

//================================================
//              GESTION DES CLIQUES
//================================================

    void SelectionNiveauScene::gererCliqueSouris(sf::Vector2f &mousePos){
        int maxDeverrouille = progression.chargerNiveauMax();
        std::vector<BoutonNiveau> curr = estBonus_ ? boutonsBonus_ : boutonsNormaux_;
        for(auto &i : curr){
            if(i.rect.getGlobalBounds().contains(mousePos)){
                gererCliqueBoutonNiveau(i, maxDeverrouille);
            }
        }
        for(auto &i : boutonsOutils_){
            if(i.rect.getGlobalBounds().contains(mousePos)){
                gererCliqueBoutonOutils(i);
            }
        }
    }


    void SelectionNiveauScene::gererCliqueBoutonOutils(BoutonNiveau &b){
        if(b.niveau == -2){
            std::cout << "Retour au menu\n";
            manager.changerScene(SceneType::Menu);
        }else if(b.niveau == -1) {
            estBonus_ = !estBonus_;
            std::string msg = estBonus_ ? "Niveaux Classiques" : "Niveaux Bonus";
            std::cout << msg <<"\n";
            b.txt.setString(msg);
        }else{
            progression.resetNiveaux();
            std::cout << "Progression reinitialisee !" << std::endl;
        }
    }


    void SelectionNiveauScene::gererCliqueBoutonNiveau(BoutonNiveau &b, int niveauMax){
        if(!estBonus_){
            if (b.niveau <= niveauMax) {
                std::cout << "Lancement du niveau " << b.niveau << std::endl;
                manager.changerScene(SceneType::Jeu, b.niveau);
            }
        }else{
            std::cout << "Lancement du niveau " << b.niveau << std::endl;
            manager.changerScene(SceneType::Jeu, b.niveau, true);
        }

    }

//================================================
//              GESTION DES SURVOLES
//================================================
    void SelectionNiveauScene::gererSurvoleBoutons(sf::Vector2f &mousePos){
        if(estBonus_){
            for(auto &i : boutonsBonus_){
                gererSurvoleBoutonBonus(i, mousePos);
            }
        }else{
            for(auto &i : boutonsNormaux_){
                gererSurvoleBoutonNiveauClassique(i, mousePos);
            }
        }
        for(auto &i : boutonsOutils_){
            gererSurvoleBoutonOutil(i, mousePos);
        }
    }


    void SelectionNiveauScene::gererSurvoleBoutonBonus(BoutonNiveau &b, sf::Vector2f &mousePos){
        if(b.rect.getGlobalBounds().contains(mousePos)){
            b.rect.setFillColor(sf::Color(130, 81, 183));
        }else{
            b.rect.setFillColor(sf::Color(102, 51, 153));
        }
    }


    void SelectionNiveauScene::gererSurvoleBoutonNiveauClassique(BoutonNiveau &b, sf::Vector2f &mousePos){
        int niveauMax = progression.chargerNiveauMax();
        if(b.rect.getGlobalBounds().contains(mousePos)){
            if(b.niveau > niveauMax){
                b.rect.setFillColor(sf::Color(140, 140, 140));
                b.txt.setFillColor(sf::Color::White);
            }else{
                b.rect.setFillColor(sf::Color::White);
                b.txt.setFillColor(sf::Color::Blue);
            }
        } else {
            if(b.niveau > niveauMax){
                b.rect.setFillColor(sf::Color(100, 100, 100));
                b.txt.setFillColor(sf::Color::White);
            }else{
                b.rect.setFillColor(sf::Color::Blue);
                
                b.txt.setFillColor(sf::Color::White);
            }
        }
    }


    void SelectionNiveauScene::gererSurvoleBoutonOutil(BoutonNiveau &b, sf::Vector2f &mousePos){
        bool estReset = b.niveau == 0;
        if(b.rect.getGlobalBounds().contains(mousePos)){
            sf::Color c = estReset ? sf::Color::Red : sf::Color::Blue;
            b.rect.setFillColor(c);
            b.txt.setFillColor(sf::Color::White);
        }else{
            sf::Color c = estReset ? sf::Color(180, 0, 0) : sf::Color::White;
            b.rect.setFillColor(c);
            if(!estReset) b.txt.setFillColor(sf::Color::Black);
        }
    }
} 