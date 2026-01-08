#include "../include/ReglesScene.h"




/**
 * Regles : 
 * 
 * Le but du joueur est  de ramener les caisse sur les emplacement de destination
 * 
 * Le joueur peut se déplacer avec zqsd ou avec les flèches
 * Le joueur peut annuler un coup avec la touche backspace
 * 
 * 
 * pour pousser une caisse le joueur se place derrière elle et doit pousser dans la direction oposé
 * 
 * une caisse ne peut être poussé dans la direction d'une autre caisse
 * 
 * Si une caisse est bloqué la partie se termine 
 */
namespace sokoban {
    
    struct LigneLegende {
        sf::Texture* texture;
        std::wstring texte;
    };

    ReglesScene::ReglesScene(ChangementScene& m)
    :manager(m){
        /**
         * Chargement de la police
         */
        if(!police.loadFromFile("asset/police/pixel.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        /**
         * Chargement des textures
         */
        if (!m_texPlayer.loadFromFile("asset/graphics/SOKOBAN_PLAYER.png")) std::cerr << "Err texture player\n";
        if (!m_texBox.loadFromFile("asset/graphics/SOKOBAN_CRATE.png")) std::cerr << "Err texture crate\n";
        if (!m_texGoal.loadFromFile("asset/graphics/SOKOBAN_GROUND_GOAL.png")) std::cerr << "Err texture goal\n";
        if (!m_texCrate_Goal.loadFromFile("asset/graphics/SOKOBAN_CRATE_GOAL.png")) std::cerr << "Err texture crate goal\n";
        /**
         * Titre
         */
        titre.setFont(police);
        titre.setString(L"Règles");
        titre.setCharacterSize(60);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(300, 50);
        /**
         * Texte Regles
         */
        std::vector<LigneLegende> data = {
            { &m_texPlayer,         L"Vous contrôlez le joueur.\nDéplacez-vous avec ZQSD ou les flèches." },
            { &m_texBox,            L"Poussez les caisses pour les déplacer.\n(Placez-vous derrière et poussez)." },
            { &m_texGoal,           L"Le but est d'amener toutes les caisses\nsur les zones de destination." },
            { &m_texCrate_Goal,     L"Une fois que la caisse est correctement placée\n elle change d'apparence."},
            { nullptr,              L"Si une caisse est bloquée vous perdez la partie."},
            { nullptr,              L"Vous ne pouvez pas tirer les caisses." },
            { nullptr,              L"Touche BACKSPACE pour annuler un coup." },
            { nullptr,              L"Touche ECHAP pour retourner au menu." }
        };
        /**
         * Variables d'emplacement du texte
         */
        float x_img = 50.f;
        float x_txt_avec_img = 100.f; // Texte décalé si image
        float x_txt_sans_img = 50.f;  // Texte au bord si pas d'image
        float y_start = 130.f;
        float spacing = 50.f; // Espace entre chaque règle

        for(size_t i = 0; i < data.size(); i++) {
            float y_pos = y_start + (i * spacing);

            // Gestion de l'image
            if (data[i].texture != nullptr) {
                sf::Sprite spr;
                spr.setTexture(*data[i].texture);

                spr.setPosition(x_img, y_pos);
                
                spritesRegle.push_back(spr);
            }
            // Gestion du texte
            sf::Text txt;
            txt.setFont(police);
            txt.setString(data[i].texte);
            txt.setCharacterSize(18);
            txt.setFillColor(sf::Color::White);

            // Si on a une image, on décale le texte à droite, sinon on le laisse à gauche
            float x_final = (data[i].texture != nullptr) ? x_txt_avec_img : x_txt_sans_img;
            
            txt.setPosition(x_final, y_pos + 5);
            
            txtRegle.push_back(txt);
        }
        /**
         * Bouton Retour
         */
        float x = 25;
        float y = 550;

        // Rectangle du bouton
        sf::RectangleShape rect(sf::Vector2f(300, 40));
        rect.setPosition(x, y);
        boutonRetour = rect;

        // texte du bouton
        sf::Text txt;
        txt.setFont(police);
        txt.setString("Retour au Menu");
        txt.setCharacterSize(30);
        txt.setFillColor(sf::Color::Black);
        // Centrage du texte
        txt.setPosition(x + 20, y + 5);
        txtBouton = txt;
    }

    void ReglesScene::gererEvenement(sf::Event& event){
        sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
        /**
         * Clique sur le bouton
         */
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                if (boutonRetour.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Changement de scène vers : Menu\n";
                    manager.changerScene(SceneType::Menu);
                }
            }
        }
        /**
         * Survol du bouton
         */
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y));
            if (boutonRetour.getGlobalBounds().contains(mousePos)) {
                boutonRetour.setFillColor(sf::Color::Blue);
                txtBouton.setFillColor(sf::Color::White);
            } else {
                boutonRetour.setFillColor(sf::Color::White);
                txtBouton.setFillColor(sf::Color::Black);
            }
        }
    }

    void ReglesScene::mettreAJour(){

    }

    void ReglesScene::dessiner(sf::RenderWindow& window){
        for(const auto& spr : spritesRegle){
            window.draw(spr);
        }
        // Dessiner les textes
        for(const auto& txt : txtRegle){
            window.draw(txt);
        }
        window.draw(titre);
        window.draw(boutonRetour);
        window.draw(txtBouton);
    }
}