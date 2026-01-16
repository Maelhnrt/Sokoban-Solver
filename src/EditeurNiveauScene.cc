#include "../include/EditeurNiveauScene.h"
#include "../include/Solver.h"

#include <iostream>
#include <map>
#include <set>
#include <string>
#include <cstring>

namespace sokoban {
    EditeurNiveauScene::EditeurNiveauScene(ChangementScene& m)
    : manager(m), 
    joueurPlace(false),
    estAffichePopUp(false),
    outilCurr(TypeOutil::Aucun)
    {
        //Chargement des assets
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
        //Création des boutons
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

            //Affichage des boutons de l'editeur avec image
            for(const auto& config : configBoutons) {
                BoutonOutil b;
                b.type = config.type;
                b.aUnSprite = true;
                b.estSelect = false;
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
            //Affichage bouton option de l'editeur (reset, ajouter, tester)
            tailleCarre = 250.0f;
            espace = 10.0f;
            startX = 955.0f;
            startY = 660.0f;
            startY_2 = 0.0f;
            index = 0;
            std::vector<ConfigBtn> confOpt = {
                {"Reinitialiser", TypeOutil::ActionReset},
                {"Ajouter Niv", TypeOutil::ActionAjouter},
                {"Tester Niv", TypeOutil::ActionTester}
            };
            for(auto &config : confOpt){
                BoutonOutil b;
                b.aUnSprite = false;
                b.type = config.type;
                float x, y;
                x = startX;
                y = startY - index * (50 + espace);

                //rectangle
                b.rect.setSize(sf::Vector2f(tailleCarre, 50));
                b.rect.setPosition(x, y);
                b.rect.setFillColor(sf::Color(100, 100, 100));
                b.rect.setOutlineColor(sf::Color::White);
                b.rect.setOutlineThickness(2);

                //texte
                b.texte.setFont(police);
                b.texte.setString(config.label);
                b.texte.setCharacterSize(20);
                b.texte.setFillColor(sf::Color::White);

                sf::FloatRect boundsTexte = b.texte.getLocalBounds();
                float textX = x + (tailleCarre - boundsTexte.width) / 2;

                float textY = y + 50 - boundsTexte.height - 25; 
                b.texte.setPosition(textX, textY);

                boutonsOptions_.push_back(b);
                
                index++;
            }
            //Affichage de la grille initiale
            int nbColonnes = 10;
            int nbLignes = 10;
            float tailleCase = 64.0f;
            float decalageX = 300.0f;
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
            //Affichage popUp
            float x_msg = 290;
            float y_msg = 300;
            fondPopup_.setSize(sf::Vector2f(600, 100));
            fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
            fondPopup_.setOutlineColor(sf::Color::White);
            fondPopup_.setOutlineThickness(2);
            fondPopup_.setPosition(x_msg, y_msg); // changer si nécessaire
            
            titrePopup_.setFont(police);
            titrePopup_.setCharacterSize(24);
            titrePopup_.setFillColor(sf::Color::White);
            titrePopup_.setPosition(x_msg + 175, y_msg + 10);
            titrePopup_.setString("MESSAGE D'ERREUR : ");

            textePopup_.setFont(police);
            textePopup_.setCharacterSize(20);
            textePopup_.setFillColor(sf::Color::Red);

            infoPopup_.setFont(police);
            infoPopup_.setCharacterSize(10);
            infoPopup_.setFillColor(sf::Color::Yellow);
            infoPopup_.setString("Appuyer sur n'importe quelle touche pour fermer\n");
            infoPopup_.setPosition(x_msg + 15, y_msg + 85);
    }
    
    void EditeurNiveauScene::gererEvenement(sf::Event& event) {
        //Retour au menu
        if(event.type == sf::Event::KeyPressed){
            if(estAffichePopUp){
                estAffichePopUp = false;
                return;
            }
            if(event.key.code == sf::Keyboard::Escape){
                manager.changerScene(SceneType::Menu);
            }
        }
        //Bouton cliqué
        if(event.type == sf::Event::MouseButtonPressed){
            if(estAffichePopUp){
                estAffichePopUp = false;
            }
            if(event.mouseButton.button == sf::Mouse::Left){
                sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
                //outil interface (caisse, mur ...)
                for(auto & i : boutonsInterface_){
                    if(i.rect.getGlobalBounds().contains(mousePos)){
                        if(i.estSelect){
                            i.estSelect = false;
                            outilCurr = TypeOutil::Aucun;
                        }else{
                            i.estSelect = true;
                            outilCurr = i.type;
                        }
                        mettreAJourBoutonSprite();
                        std::string s = i.texte.getString();
                        std::cout << "Outil Selectionné : " << s << "\n";
                    }
                }
                //bouton du plateau
                for(auto &i : boutonsPlateau_){
                    if(i.sprite.getGlobalBounds().contains(mousePos)){
                        if(outilCurr == TypeOutil::Aucun){
                            afficherPopUp("Vous devez selectionner un outil\n");
                        }
                        if(joueurPlace 
                            && (outilCurr == TypeOutil::JoueurSurObj 
                            || outilCurr == TypeOutil::Joueur)){
                                std::cout << "Joueur déjà placé\n";
                                afficherPopUp("Vous ne pouvez placer qu'un seul joueur sur le plateau\n");
                                return;
                        }
                        if(outilCurr != TypeOutil::Aucun){
                            if(outilCurr == TypeOutil::Joueur 
                            || outilCurr == TypeOutil::JoueurSurObj){
                                joueurPlace = true;
                                std::cout << "Joueur placé.\n";
                            }
                            if(i.type == TypeOutil::Joueur 
                            || i.type == TypeOutil::JoueurSurObj){
                                if(outilCurr != TypeOutil::Joueur 
                                && outilCurr != TypeOutil::JoueurSurObj){
                                    joueurPlace = false;
                                    std::cout << "Joueur Retiré\n";
                                }
                            }
                            i.type = outilCurr;
                            i.sprite.setTexture(textures_[outilCurr]);
                            //window.draw(i.sprite);
                            
                        }
                    }
                }
                //bouton option
                for(auto &i : boutonsOptions_){
                    if(i.rect.getGlobalBounds().contains(mousePos)){
                        switch (i.type)
                        {
                        case TypeOutil::ActionReset:
                            std::cout << "Clique sur Reinitialiser\n";
                            actionReset();
                            break;
                        
                        case TypeOutil::ActionTester:
                            actionTester();
                            break;
                        case TypeOutil::ActionAjouter:
                            actionAjouter();
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
    }
        //Bouton survolé
        if(event.type == sf::Event::MouseMoved){
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            for(auto& i : boutonsInterface_){
                if(i.rect.getGlobalBounds().contains(mousePos)){
                    if(!i.estSelect){
                        i.rect.setFillColor(sf::Color(80, 80, 80));
                    }
                }else{
                    if(!i.estSelect){
                        i.rect.setFillColor(sf::Color(50, 50, 50));
                    }else{
                        i.rect.setFillColor(sf::Color::Blue);
                    }
                    
                }
            }
            for(auto &i : boutonsOptions_){
                if(i.rect.getGlobalBounds().contains(mousePos)){
                    i.rect.setFillColor(sf::Color(150, 150, 150));
                }else {
                    i.rect.setFillColor(sf::Color(100, 100, 100));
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
            if(b.type == TypeOutil::Joueur){
                sf::Sprite spr;
                spr.setPosition(b.sprite.getPosition());
                spr.setTexture(textures_[TypeOutil::Sol]);
                spr.setScale(64 / spr.getLocalBounds().width, 64 / spr.getLocalBounds().width);
                window.draw(spr);
            }
            window.draw(b.sprite);
        }
        for(const auto& b : boutonsOptions_){
            window.draw(b.rect);
            window.draw(b.texte);
        }
        if(estAffichePopUp){
            window.draw(fondPopup_);
            window.draw(textePopup_);
            window.draw(infoPopup_);
            window.draw(titrePopup_);
        }
    }

    void EditeurNiveauScene::mettreAJourBoutonSprite(){
        for(auto &i : boutonsInterface_){
            if(i.type != outilCurr){
                i.estSelect = false;
                i.rect.setFillColor(sf::Color(50, 50, 50));
            }
        }
    }

    void EditeurNiveauScene::actionReset(){
        for(auto &i : boutonsPlateau_){
            i.type = TypeOutil::Sol;
            i.sprite.setTexture(textures_[i.type]);
        }
    }
    void EditeurNiveauScene::creerPlateauSolver(Level &l, Etat &e){
        int x = 0;
        int y = 0;
        std::set<Position> tabPosCaisse;
        for(const auto &i : boutonsPlateau_){
            if(x == 10){
                x = 0;
                y+=1;
            }
            Position p;
            p.x = x;
            p.y = y;
            std::cout << p.x << ";" << p.y << "\n";
            switch (i.type)
            {
            case TypeOutil::Caisse:
                tabPosCaisse.insert(p);
                break;
            case TypeOutil::Mur:
                l.setWall(p, true);
                break;
            case TypeOutil::Sol:
                l.setFloor(p, true);
                break;
            case TypeOutil::Joueur:
                l.setFloor(p, true);
                e.positionJoueur = p;
                break;
            case TypeOutil::Objectif:
                l.setGoal(p, true);
                break;
            case TypeOutil::CaisseSurObj:
                l.setGoal(p, true);
                tabPosCaisse.insert(p);
                break;
            case TypeOutil::JoueurSurObj:
                e.positionJoueur = p;
                l.setGoal(p, true);
                break;
            default:
                break;
            }
            x++;
        }
        e.positionCaisse = tabPosCaisse;
    }
    void EditeurNiveauScene::actionTester(){
        if(!verifPlateau()){
            return;
        }
        Level l(10, 10);
        Etat e;
        creerPlateauSolver(l, e);
        SolverBackTracking s;
        Rapport r = s.resoudre(l, e);
        for(Position p : e.positionCaisse){
            std::cout << "position caisse : x:" << p.x <<" y:" << p.y << "\n"; 
        }
        if(r.resolu){
            afficherPopUp("Solution trouve : Plateau fonctionnel vous pouvez l'ajouter.\n");
        }else{
            afficherPopUp("Pas de solution pour le plateau.\n");
        }

    }

    void EditeurNiveauScene::actionAjouter(){

    }

    bool EditeurNiveauScene::verifPlateau(){
        if(!joueurPlace){
            afficherPopUp("Vous devez placer un joueur.\n");
            return false;
        }
        int nb_obj = 0;
        int nb_caisse = 0;
        for(const auto &i : boutonsPlateau_ ){
            if(i.type == TypeOutil::Caisse 
            || i.type == TypeOutil::CaisseSurObj){
                nb_caisse++;
            }
            if(i.type == TypeOutil::Objectif
            || i.type == TypeOutil::JoueurSurObj 
            || i.type == TypeOutil::CaisseSurObj){
                nb_obj++;
            }
        }
        if(nb_obj != nb_caisse){
            afficherPopUp("Il doit y avoir autant de caisses que d'objectifs.\n");
            return false;
        }
        if(nb_obj == 0){
            afficherPopUp("Il doit y avoir au moins une caisse et un objectif.\n");
            return false;
        }
        return true;
    }
    void EditeurNiveauScene::afficherPopUp(std::string msg){
        textePopup_.setString(msg);
        sf::FloatRect boundsFond = fondPopup_.getGlobalBounds();
        sf::FloatRect boundsTexte = textePopup_.getLocalBounds();

        float x = boundsFond.left + (boundsFond.width - boundsTexte.width) / 2.0f;
        float y = 350;
        textePopup_.setPosition((int)x, (int)y);
        estAffichePopUp = true;
    }
}