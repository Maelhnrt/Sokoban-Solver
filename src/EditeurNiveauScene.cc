#include "../include/EditeurNiveauScene.h"
#include "../include/Solver.h"
#include "../include/Zobrist.h"

#include <iostream>
#include <cstdlib>
#include <map>
#include <set>
#include <cstring>
#include <fstream>
#include <dirent.h>

namespace sokoban {
    EditeurNiveauScene::EditeurNiveauScene(ChangementScene& m)
    : manager(m),
    joueurPlace(false),
    estTeste(false),
    estAjoute(false),
    estAffichePopUp(false),
    estAfficheGestionnaire(false),
    outilCurr(TypeOutil::Aucun),
    estAJourLvlBonus(false)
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
        
        //titre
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
            float startY = 590.0f;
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
            startY_2 = 315.0f;
            index = 0;
            std::vector<ConfigBtn> confOpt = {
                {"Reinitialiser", TypeOutil::ActionReset},
                {"Ajouter Niv", TypeOutil::ActionAjouter},
                {"Tester Niv", TypeOutil::ActionTester},
                {"Generer Niv", TypeOutil::ActionGenererNiveau},
                {"Gestionnaire Niv", TypeOutil::ActionGestionnaireNiveau}
            };
            for(auto &config : confOpt){
                BoutonOutil b;
                b.aUnSprite = false;
                b.type = config.type;
                float x, y;
                x = startX;
                if(index > 2){
                    y = startY_2 - index * (50 + espace); 
                }else{
                    y = startY - index * (50 + espace);
                }
                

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
            fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
            fondPopup_.setOutlineColor(sf::Color::White);
            fondPopup_.setOutlineThickness(2);
            
            titrePopup_.setFont(police);
            titrePopup_.setCharacterSize(24);
            titrePopup_.setFillColor(sf::Color::White);

            textePopup_.setFont(police);


            infoPopup_.setFont(police);
            infoPopup_.setCharacterSize(10);
            infoPopup_.setFillColor(sf::Color::Yellow);


            //affichage info retour au menu
            infoRetourMenu.setFont(police);
            infoRetourMenu.setCharacterSize(12);
            infoRetourMenu.setFillColor(sf::Color::Yellow);
            infoRetourMenu.setString("Appuyez sur ECHAP pour retourner au menu.");
            infoRetourMenu.setPosition(10, 700);
    }
    
    void EditeurNiveauScene::gererEvenement(sf::Event& event) {
        //Retour au menu | fermeture gestionnaire niveau | fermeture popup
        if(event.type == sf::Event::KeyPressed){
            gererAppuiTouche(event.key);
        }
        //Bouton cliqué
        if(event.type == sf::Event::MouseButtonPressed){
            if(estAffichePopUp){
                estAffichePopUp = false;
                return;
            }
            if(event.mouseButton.button == sf::Mouse::Left){
                sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
                //bouton gestio
                if(estAfficheGestionnaire){
                    for(auto &i : boutonGestio_){
                        if(i.rect.getGlobalBounds().contains(mousePos)){
                            gererCliqueBoutonGestio(i);
                            return;
                        }
                    }
                }
                //outil interface (caisse, mur ...)
                for(auto & i : boutonsInterface_){
                    if(i.rect.getGlobalBounds().contains(mousePos)){
                        gererCliqueBoutonInterface(i);
                    }
                }
                if(!estAfficheGestionnaire){
                    //bouton du plateau
                    for(auto &i : boutonsPlateau_){
                        if(i.sprite.getGlobalBounds().contains(mousePos)){
                            actionPlateau(i);
                        }
                    }
                }
                //bouton option
                for(auto &i : boutonsOptions_){
                    if(i.rect.getGlobalBounds().contains(mousePos)){
                        gererCliqueBoutonOption(i);
                    }
                }
            }
    }
        //Bouton survolé
        if(event.type == sf::Event::MouseMoved){
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            gererSurvoleBoutons(mousePos);
        }
    }
    void EditeurNiveauScene::mettreAJour() {
    }
    void EditeurNiveauScene::dessiner(sf::RenderWindow& window) {
        window.draw(titre);
        window.draw(infoRetourMenu);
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

        for(auto& b : boutonsOptions_){
            window.draw(b.rect);
            window.draw(b.texte);
        }
        if(estAffichePopUp || estAfficheGestionnaire){
            window.draw(fondPopup_);
            window.draw(textePopup_);
            window.draw(infoPopup_);
            window.draw(titrePopup_);
            if(estAfficheGestionnaire){
                for(auto i : boutonGestio_){
                    window.draw(i.rect);
                    window.draw(i.texte);
                }
            }
        }
    }

    std::vector<int>& EditeurNiveauScene::getNbNiveauEd(){
        if(estAJourLvlBonus){
            return nomLvlBonus_;
        }
        nomLvlBonus_.clear();
        DIR *dir;
        struct dirent *diread;

        if ((dir = opendir("Niveau/")) != nullptr) {
            while ((diread = readdir(dir)) != nullptr) {
                if(diread->d_name[0] == 'B'){
                    std::string nomFic = diread->d_name;
                    int num = std::stoi(nomFic.substr(2)); // on prend que le numero des niveau B_
                    nomLvlBonus_.push_back(num);
                }
            }
            closedir(dir);
        } else {
            std::cerr << "Erreur lors de l'ouverture du dossier Niveau\n";
        }

        std::sort(nomLvlBonus_.begin(), nomLvlBonus_.end());
        std::cout << "Fichier niveau :"; 
        for (auto file : nomLvlBonus_){
            std::cout << file << " | ";
        } 
        std::cout << "\n";

        estAJourLvlBonus = true;
        return nomLvlBonus_;
        
    }

//=================================================================//
//                  FONCTION INTERNE A LA CLASSE
//=================================================================//

//=================================================================//
//              GESTION DE L'APPUI SUR UNE TOUCHE
//=================================================================//
    void EditeurNiveauScene::gererAppuiTouche(sf::Event::KeyEvent &t){
        if(estAffichePopUp){
                estAffichePopUp = false;
                return;
            }
        if(t.code == sf::Keyboard::Escape){
            if(estAfficheGestionnaire){
                estAfficheGestionnaire = false;
                return;
            }
            manager.changerScene(SceneType::Menu);
        }
    }
//=================================================================//
//                      GESTION DU CLIQUE
//=================================================================//
    void EditeurNiveauScene::gererCliqueBoutonInterface(BoutonOutil &i){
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

    void EditeurNiveauScene::gererCliqueBoutonGestio(BoutonGestionnaire &b){
        switch(b.type){
            case TypeOutil::ActionSupprimer:
                gererCliqueBoutonGestioSuppr(b, false);
                break;
            case TypeOutil::ActionCharger:
                gererCliqueBoutonGestioCharger(b);
                break;
            case TypeOutil::ActionSupprimerTous:
                gererCliqueBoutonGestioSuppr(b, true);
                break;
            default:
                break;
        }
    }

    void EditeurNiveauScene::gererCliqueBoutonOption(BoutonOutil &i){
        switch (i.type)
            {
            case TypeOutil::ActionReset:
                actionReset();
                break;
            
            case TypeOutil::ActionTester:
                actionTester();
                break;
            case TypeOutil::ActionAjouter:
                actionAjouter();
                break;
            case TypeOutil::ActionGestionnaireNiveau:
                actionGestionnaire();
                break;
            case TypeOutil::ActionGenererNiveau:
                actionGenerer();
                break;
            default:
                break;
            }
    }

     void EditeurNiveauScene::gererCliqueBoutonGestioCharger(BoutonGestionnaire &b){
        std::string filename = "Niveau/B_" + std::to_string(b.numLvl) + ".txt";
        std::ifstream output_ifstream;
        //création du fichier
        output_ifstream.open(filename, std::ios_base::in);
        if (!output_ifstream.is_open()) {
            estAfficheGestionnaire = false;
            afficherPopUp("Erreur lors du chargement du niveau.\n", true);
            return;
        } else {
            actionReset();
            std::string ligne;
            int index = 0;
            while(getline(output_ifstream, ligne)){
                if(index == 0 || index == 11){
                    index++;
                    continue;
                }
                int y_plateau = index -1;
                std::string ligneFormate = ligne.substr(1, 10);
                for(int i = 0; i < 10; i++){
                    char c = ligneFormate[i];
                    int indexPlateau = (i * 10) + y_plateau;
                    switch(c){
                        case '#':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::Mur;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::Mur]);
                            break;
                        case '.':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::Objectif;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::Objectif]);
                            break;
                        case ' ':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::Sol;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::Sol]);
                            break;
                        case '$':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::Caisse;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::Caisse]);
                            break;
                        case '*':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::CaisseSurObj;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::CaisseSurObj]);
                            break;
                        case '@':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::Joueur;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::Joueur]);
                            joueurPlace = true;
                            break;
                        case '+':
                            boutonsPlateau_[indexPlateau].type = TypeOutil::JoueurSurObj;
                            boutonsPlateau_[indexPlateau].sprite.setTexture(textures_[TypeOutil::JoueurSurObj]);
                            joueurPlace = true;
                            break;

                    }
                }
                index++;
                
            }
            output_ifstream.close();
        }
        estAfficheGestionnaire = false;
        std::string msg = "Niveau " + std::to_string(b.numLvl) +" Charge avec succes.\n";
        afficherPopUp(msg, false);
    }

    void EditeurNiveauScene::gererCliqueBoutonGestioSuppr(BoutonGestionnaire &b, bool estTous){
        std::string commande = estTous 
        ? "rm Niveau/B_*.txt"
        : "rm Niveau/B_" + std::to_string(b.numLvl) + ".txt";

        char *commandeCpy = new char [commande.size()];
        std::strcpy(commandeCpy, commande.c_str());
        int res = system(commandeCpy);

        if(res == 0){
            std::string msg = estTous 
            ? "Vos niveaux ont ete supprime avec succes.\n"
            : "Niveau " + std::to_string(b.numLvl) + " Supprime avec succes.\n";
            afficherPopUp(msg, false);
        }else{
            std::string msg = estTous 
            ? "Echec de la suppression de vos niveau.\n"
            : "Echec de la suppression du niveau " + std::to_string(b.numLvl) + ".\n";

            afficherPopUp(msg, true);
        }

        estAfficheGestionnaire = false;
        estAJourLvlBonus = false;
    }
    void EditeurNiveauScene::actionGenerer(){
        //TODO
    }
    void EditeurNiveauScene::actionReset(){
        joueurPlace = false;
        estAjoute = false;
        estTeste = false;
        for(auto &i : boutonsPlateau_){
            i.type = TypeOutil::Sol;
            i.sprite.setTexture(textures_[i.type]);
        }
    }
    void EditeurNiveauScene::actionTester(){
        if(!verifPlateau()){
            return;
        }
        Level l(12, 12);
        Etat e;
        e.positionCaisse.clear();
        Position p = {0, 0};
        e.positionJoueur = p;
        creerPlateauSolver(l, e);
        if(testerPlateau(l, e)){
            afficherPopUp("Solution trouvee : Plateau fonctionnel vous pouvez l'ajouter.\n", false);
            estTeste = true;
        }else{
            afficherPopUp("Pas de solution : Plateau invalide.\n", true);
            estTeste = false;
        }
        
    }

    void EditeurNiveauScene::actionPlateau(CaseGrille &c){
        if(outilCurr == TypeOutil::Aucun){
            afficherPopUp("Vous devez selectionner un outil.\n", true);
        }
        if(joueurPlace 
            && (outilCurr == TypeOutil::JoueurSurObj 
            || outilCurr == TypeOutil::Joueur)){
                std::cout << "Joueur déjà placé\n";
                afficherPopUp("Vous ne pouvez placer qu'un seul joueur sur le plateau.\n", true);
                return;
        }
        if(outilCurr != TypeOutil::Aucun){
            if(outilCurr == TypeOutil::Joueur 
            || outilCurr == TypeOutil::JoueurSurObj){
                joueurPlace = true;
                std::cout << "Joueur placé.\n";
            }
            if(c.type == TypeOutil::Joueur 
            || c.type == TypeOutil::JoueurSurObj){
                if(outilCurr != TypeOutil::Joueur 
                && outilCurr != TypeOutil::JoueurSurObj){
                    joueurPlace = false;
                    std::cout << "Joueur Retiré\n";
                }
            }
            c.type = outilCurr;
            c.sprite.setTexture(textures_[outilCurr]);
            estAjoute = false;
            estTeste = false;
        }
    }

    void EditeurNiveauScene::actionAjouter(){
        if(!verifPlateau()){
            return;
        }
        Level l(12, 12);
        Etat e;
        //e.positionCaisse.clear();
        creerPlateauSolver(l, e);
        if(!testerPlateau(l, e)){
            afficherPopUp("Pas de solution : Plateau invalide.\n", true);
            return;
        }

        int nbLastLvlCreer = getProchainLvlCreer();

        if(nbLastLvlCreer > 10){
            afficherPopUp("Vous ne pouvez creer que 10 niveaux au maximum", true);
            return;
        }

        std::string name = "B_" + std::to_string(nbLastLvlCreer) + ".txt";
        
        if(!ecrireFichierNiveau(l, e, name)){
            afficherPopUp("Echec de la création du niveau.\n", true);
        }else{
            afficherPopUp("Niveau ajoute a la selection des niveaux.\n", false);
            estAJourLvlBonus = false;
            estAjoute = true;
            estTeste = true;
        }
    }
//=================================================================//
//                      GESTION DU SURVOLE
//=================================================================//
    void EditeurNiveauScene::gererSurvoleBoutons(const sf::Vector2f &mousePos){
        for(auto& i : boutonsInterface_){
            gererSurvoleBoutonInterface(mousePos, i);
        }
        for(auto &i : boutonsOptions_){
            gererSurvoleBoutonOptions(mousePos, i);
        }
        for(auto& i : boutonsPlateau_){
            gererSurvoleBoutonPlateau(mousePos, i);
        }
        for(auto &i : boutonGestio_){
            gererSurvoleBoutonGestio(mousePos, i);
        }
    }
    void EditeurNiveauScene::gererSurvoleBoutonGestio(const sf::Vector2f &mousePos, BoutonGestionnaire &b){
        bool isHover = b.rect.getGlobalBounds().contains(mousePos) ? true : false;
        if(b.type == TypeOutil::ActionSupprimer || b.type == TypeOutil::ActionSupprimerTous){
            sf::Color c = isHover ? sf::Color::Red : sf::Color(200, 0, 0);
            b.rect.setFillColor(c);
        }else{
            sf::Color c = isHover ? sf::Color::White : sf::Color(200, 200, 200);
            b.rect.setFillColor(c);
        }
    }
    void EditeurNiveauScene::gererSurvoleBoutonInterface(const sf::Vector2f &mousePos, BoutonOutil &b){
        if(b.rect.getGlobalBounds().contains(mousePos)){
            if(!b.estSelect){
                b.rect.setFillColor(sf::Color(80, 80, 80));
            }
        }else{
            if(!b.estSelect){
                b.rect.setFillColor(sf::Color(50, 50, 50));
            }else{
                b.rect.setFillColor(sf::Color::Blue);
            }
            
        }
    }

    void EditeurNiveauScene::gererSurvoleBoutonOptions(const sf::Vector2f &mousePos, BoutonOutil &b){
        bool isHover = b.rect.getGlobalBounds().contains(mousePos) ? true : false;
        switch (b.type){
            case TypeOutil::ActionAjouter:
                if(estAjoute){
                    sf::Color c = isHover ? sf::Color::Green : sf::Color(0, 200, 0);
                    b.rect.setFillColor(c);
                }else if(estTeste){
                    sf::Color c = isHover ? sf::Color(255, 157, 0) : sf::Color(200, 100, 0);
                    b.rect.setFillColor(c);
                }else{
                    sf::Color c = isHover ? sf::Color::Red : sf::Color(200, 0, 0);
                    b.rect.setFillColor(c);
                }
                break;
            case TypeOutil::ActionTester:
                if(estTeste){
                    sf::Color c = isHover ? sf::Color::Green : sf::Color(0, 200, 0);
                    b.rect.setFillColor(c);
                }else{
                    sf::Color c = isHover ? sf::Color::Red : sf::Color(200, 0, 0);
                    b.rect.setFillColor(c);
                }
                break;
            default:
                sf::Color c = isHover ? sf::Color(150, 150, 150) : sf::Color(100, 100, 100);
                b.rect.setFillColor(c);
                break;
        }
    }

    void EditeurNiveauScene::gererSurvoleBoutonPlateau(const sf::Vector2f &mousePos, CaseGrille &b){
        if(b.sprite.getGlobalBounds().contains(mousePos)){
            b.sprite.setColor(sf::Color(255, 255, 255));
        }else{
            b.sprite.setColor(sf::Color(225, 225, 225));
        }

    }
//=================================================================//
//                      CREATION DES BOUTONS
//=================================================================//


    void EditeurNiveauScene::actionGestionnaire(){
        std::vector<int> files = getNbNiveauEd();
        boutonGestio_.clear();
        //========= MISA A JOUR TAILLE ET TEXTE =========
        fondPopup_.setSize(sf::Vector2f(600, 400));
        titrePopup_.setString("GESTIONNAIRE DE NIVEAU");
        fondPopup_.setPosition(320, 150);
        textePopup_.setCharacterSize(15);
        
        std::string txt;
        float emplacement_txt;
        bool estVide = files.empty();
        if(!estVide){
            int index = 0;
            for(auto i : files){
                //affichage du texte
                txt += "Niveau " + std::to_string(i) + "\n\n";
                index++;
            }
            emplacement_txt = 5.0f;
        }else{
            txt += "Aucun niveau cree.\n";
            emplacement_txt = 2.0f;
        }
        
        
        textePopup_.setString(txt);

        //calcul position en fonction du fond et du texte
        sf::FloatRect boundsFond = fondPopup_.getGlobalBounds();
        sf::FloatRect boundsTexte = textePopup_.getLocalBounds();
        sf::FloatRect boundsTitre = titrePopup_.getLocalBounds();

        float x_txt = boundsFond.left + (boundsFond.width - boundsTexte.width) / emplacement_txt;
        float y_txt = 200;
        float x_titre = boundsFond.left + (boundsFond.width - boundsTitre.width) / 2.0f;
        float y_titre = 160;

        //========= TITRE =========
        titrePopup_.setPosition((int)x_titre, (int) y_titre);

        //========= TEXTE =========
        textePopup_.setFillColor(sf::Color::White);
        textePopup_.setPosition((int)x_txt, (int)y_txt);

        //========= INFO =========
        infoPopup_.setPosition(325, 535);
        infoPopup_.setString("Appuyer ECHAP pour fermer\n");
        
        if(estVide){
            estAfficheGestionnaire = true;
            return;
        }
        //========= BOUTON =========
        int y_start = 205;
        for(auto i : files){
            creerBoutonGestioSuppr(i, y_start);
            creerBoutonGestioCharger(i, y_start);
            y_start += 32;
        }
        creerBoutonGestioSupprTous(515);
    }
    void EditeurNiveauScene::creerBoutonGestioSupprTous(int y){
        BoutonGestionnaire b;
        b.type = TypeOutil::ActionSupprimerTous;
        b.numLvl = 0;
        
        //GESTION DU TEXTE
        sf::Text txt;
        txt.setString("Supprimer Tous");
        txt.setCharacterSize(20);
        txt.setFont(police);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(sf::Vector2f(725 + 2 , y - 2));
        //GESTION DU RECTANGLE
        sf::RectangleShape rect;
        rect.setOutlineColor(sf::Color::White);
        rect.setOutlineThickness(2);
        rect.setFillColor(sf::Color(230, 0, 0));
        rect.setSize(sf::Vector2f(155, 25));
        rect.setPosition(725, y);
        
        b.rect = rect;
        b.texte = txt;

        boutonGestio_.push_back(b);
        estAfficheGestionnaire = true;
    }
    void EditeurNiveauScene::creerBoutonGestioSuppr(int numFile, int y){
            BoutonGestionnaire b;
            b.type = TypeOutil::ActionSupprimer;
            b.numLvl = numFile;
            
            //GESTION DU TEXTE
            sf::Text txt;
            txt.setString("X");
            txt.setCharacterSize(15);
            txt.setFont(police);
            txt.setFillColor(sf::Color::White);
            txt.setPosition(sf::Vector2f(700 + 2 , y - 2));
            //GESTION DU RECTANGLE
            sf::RectangleShape rect;
            rect.setFillColor(sf::Color(230, 0, 0));
            rect.setSize(sf::Vector2f(15, 15));
            rect.setPosition(700, y);
            
            b.rect = rect;
            b.texte = txt;

            boutonGestio_.push_back(b);
    }
    void EditeurNiveauScene::creerBoutonGestioCharger(int numFile, int y){
        BoutonGestionnaire b;
            b.type = TypeOutil::ActionCharger;
            b.numLvl = numFile;
            
            //GESTION DU TEXTE
            sf::Text txt;
            txt.setString("Charger");
            txt.setCharacterSize(15);
            txt.setFont(police);
            txt.setFillColor(sf::Color::Black);
            txt.setPosition(sf::Vector2f(730 + 2 , y - 2));

            //GESTION DU RECTANGLE
            sf::RectangleShape rect;
            rect.setFillColor(sf::Color(200, 200, 200));
            rect.setSize(sf::Vector2f(70, 15));
            rect.setPosition(730, y);
            
            b.rect = rect;
            b.texte = txt;

            boutonGestio_.push_back(b);
    }
        void EditeurNiveauScene::afficherPopUp(std::string msg, bool estErr){
        fondPopup_.setPosition(320, 300);
        textePopup_.setString(msg);
        textePopup_.setCharacterSize(20);
        fondPopup_.setSize(sf::Vector2f(600, 100));
        infoPopup_.setPosition(325, 385);
        infoPopup_.setString("Appuyer sur n'importe quelle touche pour fermer\n");

        sf::FloatRect boundsFond = fondPopup_.getGlobalBounds();
        sf::FloatRect boundsTexte = textePopup_.getLocalBounds();
        float x_txt = boundsFond.left + (boundsFond.width - boundsTexte.width) / 2.0f;
        float y_txt = 340;
        float y_titre = 310;
        
        if(estErr){
            textePopup_.setFillColor(sf::Color::Red);
            titrePopup_.setString("ERREUR : ");
        }else {
            textePopup_.setFillColor(sf::Color::Green);
            titrePopup_.setString("INFORMATIONS : ");
        }

        sf::FloatRect boundsTitre = titrePopup_.getLocalBounds();
        float x_titre = boundsFond.left + (boundsFond.width - boundsTitre.width) / 2.0f;
        titrePopup_.setPosition((int)x_titre, (int) y_titre);
        textePopup_.setPosition((int)x_txt, (int)y_txt);
        estAfficheGestionnaire = false;
        estAffichePopUp = true;
    }

    void EditeurNiveauScene::mettreAJourBoutonSprite(){
        for(auto &i : boutonsInterface_){
            if(i.type != outilCurr){
                i.estSelect = false;
                i.rect.setFillColor(sf::Color(50, 50, 50));
            }
        }
    }


//=================================================================//
//                  CREATION DU PLATEAU POUR SOLVER
//                          & VÉRIFICATION
//=================================================================//


    void EditeurNiveauScene::creerPlateauSolver(Level &l, Etat &e){
        std::set<Position> tabPosCaisse;
        for(int i = 0; i < 12; i ++){
            for(int j = 0; j < 12; j++){
                Position p = {i, j};
                l.setWall(p, true);
                l.setFloor(p, false);
                l.setGoal(p, false);
            }
        }

        size_t index = 0;
        for(size_t i = 0; i < 10; i++){
            for(size_t j = 0; j < 10; j++){
                Position p;
                p.x = i + 1;
                p.y = j + 1;

                if(boutonsPlateau_[index].type != TypeOutil::Mur){
                    l.setWall(p, false);
                }

                switch (boutonsPlateau_[index].type)
                    {
                    case TypeOutil::Caisse:
                        std::cout << "CAISSE " << p.x << ", " << p.y << "\n";
                        tabPosCaisse.insert(p);
                        l.setFloor(p, true);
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
                        l.setFloor(p, true);
                        l.setGoal(p, true);
                        break;
                    case TypeOutil::CaisseSurObj:
                        l.setFloor(p, true);
                        l.setGoal(p, true);
                        tabPosCaisse.insert(p);
                        break;
                    case TypeOutil::JoueurSurObj:
                        e.positionJoueur = p;
                        l.setFloor(p, true);
                        l.setGoal(p, true);
                        break;
                    default:
                        l.setFloor(p, true);
                        break;
                    }
                index++;
            }
        }
        e.positionCaisse = tabPosCaisse;
    }

    bool EditeurNiveauScene::verifPlateau(){
        if(!joueurPlace){
            afficherPopUp("Vous devez placer un joueur.\n", true);
            return false;
        }
        int nb_obj = 0;
        int nb_caisse = 0;
        for(const auto &i : boutonsPlateau_ ){
            if(i.type == TypeOutil::Caisse ){
                nb_caisse++;
            }
            if(i.type == TypeOutil::Objectif
            || i.type == TypeOutil::JoueurSurObj){
                nb_obj++;
            }
        }
        if(nb_obj != nb_caisse){
            afficherPopUp("Il doit y avoir autant de caisses que d'objectifs.\n", true);
            return false;
        }
        if(nb_obj == 0){
            afficherPopUp("Il doit y avoir au moins une caisse et un objectif.\n(sur des cases differentes).\n", true);
            return false;
        }
        return true;
    }

    bool EditeurNiveauScene::ecrireFichierNiveau(Level &l, Etat &e, std::string name){
        std::cout << "\n";
        std::string filename = "Niveau/" + name;
        std::fstream output_fstream;
        //création du fichier
        output_fstream.open(filename, std::ios_base::app);
        if (!output_fstream.is_open()) {
            std::cerr << "Impossible d'ouvrir le fichier " << filename << '\n';
            return false;
        } else {
            for(int i = 0; i < 12; i++){
                for(int j = 0; j < 12; j++){
                    Position p;
                    p.x = j; 
                    p.y = i;
                    if(l.isWall(p)){
                        output_fstream << "#";
                    }else if(l.isGoal(p)){
                        if(e.positionJoueur == p){
                            output_fstream << "+";
                        }else if(e.positionCaisse.find(p) != e.positionCaisse.end()){
                            output_fstream << "*";
                        }else {
                            output_fstream << ".";
                        }
                    }else if(l.isFloor(p)){
                        if(e.positionJoueur == p){
                            output_fstream << "@";
                        }else if(e.positionCaisse.find(p) != e.positionCaisse.end()){
                            output_fstream << "$";
                        }else{
                            output_fstream << " ";
                        }
                    }
                }
                output_fstream << "\n";
            }
        }
        return true;
    }

    bool EditeurNiveauScene::testerPlateau(Level &l, Etat &e){
        SolverAStar s;
        s.arretDemande = false; //important sinon bug lorsqu'on quitte la page
        Rapport r = s.resoudre(l, e);
        return r.resolu;
    }

    int EditeurNiveauScene::getProchainLvlCreer(){
        std::vector<int> files = getNbNiveauEd();
        int res = 1;
        if(files.empty()){
            return 1;
        }else{
            for(int i : files){
                if(res != i){
                    std::cout << "Prochain niveau : " << res << "\n";
                    return res;
                }
                res++;
            }
        }
        std::cout << "Prochain niveau : " << res << "\n";
        return res;
    }
    //==============================================================================================================================
    //=========================================================DEBUGGING============================================================
    //==============================================================================================================================


    void EditeurNiveauScene::affichageDebugging(Level &l, Etat &e) const{
        std::cout << "PLATEAU : \n";
        for(size_t i = 0; i < 12; i++){
            for(size_t j = 0; j < 12; j++){
                Position pos;
                pos.x = j;
                pos.y = i;
                if(l.isWall(pos)){
                    std::cout << "#";
                }
                else if(l.isGoal(pos)){
                    if(e.positionJoueur == pos){
                        std::cout << "+";
                        continue;
                    }else if(e.positionCaisse.find(pos) != e.positionCaisse.end()){
                        std::cout << "*";
                        continue;
                    }
                    std::cout << ".";
                }
                else if(l.isFloor(pos)){
                    if(e.positionJoueur == pos){
                        std::cout << "@";
                        continue;
                    }else if(e.positionCaisse.find(pos) != e.positionCaisse.end()){
                        std::cout << "$";
                        continue;
                    }
                    std::cout << " ";
                }else{
                    std::cout << "?";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }


    void EditeurNiveauScene::afficheSolution(Rapport r){
        int taille_chemin = r.chemin.size();
        std::cout << "SOLUTION TROUVE EN : " << taille_chemin << " COUPS\n";
        for(auto i : r.chemin){
            switch (i)
            {
            case Direction::Haut:
                std::cout << "HAUT ";
                break;
            case Direction::Gauche:
            std::cout << "GAUCHE ";
            break;
            case Direction::Bas:
            std::cout << "BAS ";
            break;
            case Direction::Droite:
            std::cout << "DROITE ";
            break;
            default:
                std::cout << "non";
                break;
            }
        }
        std::cout << "\n";
    }

    void EditeurNiveauScene::afficheBoutonOutil(TypeOutil i){
            switch (i)
            {
            case TypeOutil::Mur:
                std::cout << "Mur ";
                break;
            case TypeOutil::Sol:
                std::cout << "Sol ";
                break;
            case TypeOutil::Objectif:
            std::cout << "Objectif ";
                break;
            case TypeOutil::Joueur:
            std::cout << "Joueur ";
                break;
            case TypeOutil::JoueurSurObj:
            std::cout << "JoueurSurObj ";
                break;
            case TypeOutil::Caisse:
            std::cout << "Caisse ";
                break;
            case TypeOutil::CaisseSurObj:
            std::cout << "CaisseSurObj ";
                break;
            default:
            std::cout << "? ";
                break;
            }
        }
}