#include "../include/CreditScene.h"

namespace sokoban {

    CreditScene::CreditScene(ChangementScene& m)
    :manager(m){
        /**
         * Chargement de la police
         */
        if(!police.loadFromFile("asset/police/pixel.ttf")){
            std::cerr << "ERREUR : Police introuvable !" << std::endl;
        }
        /**
         * Titre
         */
        titre.setFont(police);
        titre.setString(L"Crédit");
        titre.setCharacterSize(60);
        titre.setFillColor(sf::Color::White);
        titre.setPosition(525, 50);
        /**
         * Texte Regles
         */
        std::vector<std::wstring> data = {
            L"========= SOKOBAN SOLVER =========",
            L"",
            L"-- UNE CRÉATION DE --",
            L"Mael Henriet",
            L"Erdem Musul",
            L"Léo Pernet",
            L"",
            L"",
            L"-- GRAPHISME --",
            L"Erdem Musul",
            L"",
            L"",
            L"-- MOTEUR --",
            L"Développé en C++ avec la bibliothèque SFML",
            L"",
            L"",
            L"---- REMERCIEMENTS ----",
            L"Université Marie & Louis Pasteur",
            L"Nos enseignants",
            L"Pas git",
        };
        /**
         * Variables d'emplacement du texte
         */
        float y_start = 150.f;
        float spacing = 25.f; // Espace entre chaque ligne
        float x_txt = 0.f;
        for(size_t i = 0; i < data.size(); i++) {
            float y_pos = y_start + (i * spacing);
            // Gestion du texte
            sf::Text txt;
            txt.setFont(police);
            txt.setString(data[i]);
            txt.setCharacterSize(20);

            sf::FloatRect txtBound = txt.getLocalBounds();
            x_txt = (1280.0f - txtBound.width) / 2.0f;
            
            txt.setFillColor(sf::Color::White);
            txt.setPosition(x_txt, y_pos + 5);
            
            txtCredit.push_back(txt);
        }
    }

    void CreditScene::gererEvenement(sf::Event& event){
        /**
         * Si un clique est entendu --> Retour au menu
         */
        if (event.type == sf::Event::MouseButtonPressed) {
            std::cout << "Changement de scène vers : Menu\n";
            manager.changerScene(SceneType::Menu);
        }
        /**
        * Si une touche est appuyé --> retour au menu
        */
        if (event.type == sf::Event::KeyPressed) {
            manager.changerScene(SceneType::Menu);
        }
    }

    void CreditScene::mettreAJour(){

    }

    void CreditScene::dessiner(sf::RenderWindow& window){
        // Dessiner les textes
        for(const auto& txt : txtCredit){
            window.draw(txt);
        }
        window.draw(titre);
        
        //Affichage info
        sf::Text info;
        info.setFont(police);
        info.setString("Appuyez sur n'importe quelle touche pour revenir");
        info.setCharacterSize(15);
        info.setPosition(100, 700);
        info.setFillColor(sf::Color::Yellow);
        window.draw(info);
    }
}