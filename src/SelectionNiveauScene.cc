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

    //RESET
    rectBoutonReset_.setSize(sf::Vector2f(220, 40));
    rectBoutonReset_.setPosition(950, 50); 
    rectBoutonReset_.setFillColor(sf::Color(180, 0, 0)); 
    rectBoutonReset_.setOutlineColor(sf::Color::White);
    rectBoutonReset_.setOutlineThickness(2);

    texteBoutonReset_.setFont(police);
    texteBoutonReset_.setString("Reset Progression");
    texteBoutonReset_.setCharacterSize(20);
    texteBoutonReset_.setFillColor(sf::Color::White);
    texteBoutonReset_.setPosition(965, 58);

    size_t niveauMax = progression.chargerNiveauMax(); 
    estBonus_ = false;

    //=============================================
    //=========== BOUTON NIVEAU NORMAUX ===========
    //=============================================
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
        boutonsBonus.push_back(rect);

        // numéro du niveau
        sf::Text txt;
        txt.setFont(police);
        txt.setString(std::to_string(lvlName[i]));
        txt.setCharacterSize(30);
        txt.setFillColor(sf::Color::White);
        // Centrage du texte
        txt.setPosition(x + 25, y + 20);
        textesBoutonsBonus.push_back(txt);
    }
    //=====================================
    //=========== BOUTON RETOUR ===========
    //=====================================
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


    //=====================================
    //=========== BOUTON BONUS ============
    //=====================================
    x = 830;
    y = 600;

    // Rectangle du bouton
    sf::RectangleShape rectBonus(sf::Vector2f(300, 40));
    rectBonus.setPosition(x, y);
    rectBonus.setOutlineColor(sf::Color(100, 100, 10));
    rectBonus.setOutlineThickness(2);
    boutons.push_back(rectBonus);

    //texte du bouton
    sf::Text txtBonus;
    txtBonus.setFont(police);
    txtBonus.setString("Vos niveaux");
    txtBonus.setCharacterSize(30);
    txtBonus.setFillColor(sf::Color::Black);
    // Centrage du texte
    txtBonus.setPosition(x + 20, y + 5);
    textesBoutons.push_back(txtBonus);
}

void SelectionNiveauScene::gererEvenement(sf::Event& event) {
    int maxDeverrouille = progression.chargerNiveauMax();
    size_t nbBouton = boutons.size();
    size_t boutonRetour = boutons.size() -2;
    size_t boutonBonus = boutons.size() -1;
    /**
     * Si un bouton est cliqué
     */
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (rectBoutonReset_.getGlobalBounds().contains(mousePos)) {
                progression.resetNiveaux();
                std::cout << "Progression reinitialisee !" << std::endl;
                // on grise tout sauf le niveau 0
                for (size_t i = 0; i < boutonRetour; ++i) {
                    if (i == 0) {
                        boutons[i].setFillColor(sf::Color::Blue);
                    } else {
                        boutons[i].setFillColor(sf::Color(100, 100, 100));
                    }
                }
                return; 
            }
            for (size_t i = 0; i < nbBouton; ++i) {
                //Si on clique sur le bouton de retour au menu
                if (boutons[i].getGlobalBounds().contains(mousePos)) {
                    if(i == boutonRetour){
                        std::cout << "Retour au menu\n";
                        manager.changerScene(SceneType::Menu);
                    }else if(i == boutonBonus){
                        estBonus_ = !estBonus_;
                        std::string msg = estBonus_ ? "Niveaux Bonus" : "Niveaux Classiques";
                        std::cout << msg <<"\n";
                    }else
                    // Si on clique sur un bouton d'un lvl qui est débloqué
                    if(!estBonus_){
                        if (static_cast<int>(i) <= maxDeverrouille) {
                            std::cout << "Lancement du niveau " << i << std::endl;
                            manager.changerScene(SceneType::Jeu, static_cast<int>(i));
                        }
                    }else{
                        std::string numLvlBonus = textesBoutonsBonus[i].getString();
                        std::cout << "Lancement du niveau " << numLvlBonus << std::endl;
                        manager.changerScene(SceneType::Jeu, std::stoi(numLvlBonus), true);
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
        for (size_t i = 0; i < nbBouton; ++i) {
            /**
             * Si le bouton est survolé
             */
            if (boutons[i].getGlobalBounds().contains(mousePos)) {
                if(i == boutonRetour || i == boutonBonus){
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
                if(i == boutonRetour || i == boutonBonus){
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
        //Bouton niveau bonus
        for(size_t i = 0; i < boutonsBonus.size(); i++){
            if (boutonsBonus[i].getGlobalBounds().contains(mousePos)) {
                boutonsBonus[i].setFillColor(sf::Color(130, 81, 183));
            }else{
                boutonsBonus[i].setFillColor(sf::Color(102, 51, 153));
            }
        }
    }
}

void SelectionNiveauScene::mettreAJour() {
    std::vector<int> lvlName = editeur_.getNbNiveauEd();
    size_t nbBoutonsOptions = boutonsBonus.size();
    if(lvlName.size() != nbBoutonsOptions){
        boutonsBonus.clear();
        textesBoutonsBonus.clear();
        for (size_t i = 0; i < lvlName.size(); ++i) {
            float x = 375 + (i % 5) * 120;
            float y = 200 + (i / 5) * 120;

            // Rectangle du bouton
            sf::RectangleShape rect(sf::Vector2f(80, 80));
            rect.setPosition(x, y);
            rect.setFillColor(sf::Color(102, 51, 153));
            rect.setOutlineColor(sf::Color::White);
            rect.setOutlineThickness(2);
            boutonsBonus.push_back(rect);

            // numéro du niveau
            sf::Text txt;
            txt.setFont(police);
            txt.setString(std::to_string(lvlName[i]));
            txt.setCharacterSize(30);
            txt.setFillColor(sf::Color::White);
            // Centrage du texte
            txt.setPosition(x + 25, y + 20);
            textesBoutonsBonus.push_back(txt);
        }
    }
}

void SelectionNiveauScene::dessiner(sf::RenderWindow& window) {
    window.draw(titre);
    window.draw(rectBoutonReset_);
    window.draw(texteBoutonReset_);
    size_t nbBouton = boutons.size();
    mettreAJour();
    if(!estBonus_){
        textesBoutons[nbBouton -1].setString("Vos Niveaux");
        for (size_t i = 0; i < nbBouton; ++i) {
            window.draw(boutons[i]);
            window.draw(textesBoutons[i]);
        }
    }else{
        textesBoutons[nbBouton -1].setString("Niveaux Classiques");
        for(size_t i = 0; i < boutonsBonus.size(); i++){
            window.draw(boutonsBonus[i]);
            window.draw(textesBoutonsBonus[i]);
        }
        window.draw(boutons[nbBouton -2]);
        window.draw(boutons[nbBouton -1]);
        window.draw(textesBoutons[nbBouton -2]);
        window.draw(textesBoutons[nbBouton -1]);
    }
    
}

} 