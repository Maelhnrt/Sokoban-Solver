#include "../include/CreditScene.h"




/**
 * 
 */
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
            L"Ce projet a été entièrement réalisé, pensé, dirigé, maîtrisé par :\n.",
            L"LE GRAND, L'UNIQUE, LE SURPUISSANT, \nLE SAGE PARMI LES SINGES, LE MAÎTRE ABSOLU DE TOUS LES ALGORITHMES,",
            L"",
            L"CELUI QUI VOIT TOUT, QUI ENTEND TOUT, QUI SAIT TOUT : \nEREM AKA LA VERTU SAUVÉE DES EAUX",
            L"",
            L"",
            L"Réalisation : Erem",
            L"Direction Artistique : Erem",
            L"Pixel Art : Erem",
            L"Code : Erem",
            L"Interface : Erem",
            L"A* : Erem",
            L"Penseur : Erem",
            L"Niveau : Erem",
            L"Architecture : Erem",
            L"Directeur du projet : Erem",
            L"Chef d'équipe : Erem",
            L"Bug et imprévus : Les autres",
            L"",
            L"Remerciement particulier : Erem",
            L"Remerciements spéciaux à : Edem, Airem, Aidèm, Hairem, Harem, Em, Ed, La vertu, Scorp, Coffee",
        };
        /**
         * Variables d'emplacement du texte
         */
        float y_start = 150.f;
        float spacing = 25.f; // Espace entre chaque ligne
        float x_txt = 100.f;
        for(size_t i = 0; i < data.size(); i++) {
            float y_pos = y_start + (i * spacing);
            // Gestion du texte
            sf::Text txt;
            txt.setFont(police);
            txt.setString(data[i]);
            txt.setCharacterSize(20);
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