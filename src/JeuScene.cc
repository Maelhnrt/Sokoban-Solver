#include "../include/JeuScene.h"
#include <iomanip>
#include <sstream>
#include <iostream>

namespace sokoban {

    static std::string nomNiveau(int index) {
        std::ostringstream oss;
        oss << "./Niveau/" << std::setw(2) << std::setfill('0') << index << ".txt";
        return oss.str();
    }

    JeuScene::JeuScene(int niveau, ChangementScene& m, AffichageGraphique& gfx)

        : niveau_(niveau),
          progression_("sauvegarde/progression.txt", "sauvegarde/scores.txt"),
          manager_(m),
          gfx_(gfx), 
          showPopup_(false),
          animationEnCours_(false),
          indexSolution_(0)
        {
        
        if (!chargerNiveau(niveau_)) {
            manager_.changerScene(SceneType::Menu, 0);
            return;
        }


        if (!font_.loadFromFile("asset/police/Minecraft.ttf")) {
            std::cerr << "ERREUR : Impossible de charger une police !" << std::endl;
        }

        fondPopup_.setSize(sf::Vector2f(800, 600));
        fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
        fondPopup_.setOutlineColor(sf::Color::White);
        fondPopup_.setOutlineThickness(2);
        fondPopup_.setPosition(290, 100); // changer si nécessaire

        texteResultat_.setFont(font_);
        texteResultat_.setCharacterSize(24);
        texteResultat_.setFillColor(sf::Color::White);
        texteResultat_.setPosition(330, 150);

        // Boutons A*
        rectBoutonAStar_.setSize(sf::Vector2f(200, 50));
        rectBoutonAStar_.setOutlineColor(sf::Color::White);
        rectBoutonAStar_.setOutlineThickness(2);
        rectBoutonAStar_.setPosition(330, 470); 

        texteBoutonAStar_.setFont(font_);
        texteBoutonAStar_.setString("Voir A*");
        texteBoutonAStar_.setCharacterSize(24);
        texteBoutonAStar_.setFillColor(sf::Color::White);
        texteBoutonAStar_.setPosition(380, 480); 
        
        //bouton BackTracking
        rectBoutonBackTracking_.setSize(sf::Vector2f(200, 50));
        rectBoutonBackTracking_.setOutlineColor(sf::Color::White);
        rectBoutonBackTracking_.setOutlineThickness(2);
        rectBoutonBackTracking_.setPosition(550, 470); 

        texteBoutonBackTracking_.setFont(font_);
        texteBoutonBackTracking_.setString("Voir BT");
        texteBoutonBackTracking_.setCharacterSize(24);
        texteBoutonBackTracking_.setFillColor(sf::Color::White);
        texteBoutonBackTracking_.setPosition(560, 480);

        //boutons BFS
        rectBoutonBFS_.setSize(sf::Vector2f(200, 50));
        rectBoutonBFS_.setOutlineColor(sf::Color::White);
        rectBoutonBFS_.setOutlineThickness(2);
        rectBoutonBFS_.setPosition(770, 470); // En bas à droite

        texteBoutonBFS_.setFont(font_);
        texteBoutonBFS_.setString("Voir BFS");
        texteBoutonBFS_.setCharacterSize(24);
        texteBoutonBFS_.setFillColor(sf::Color::White);
        texteBoutonBFS_.setPosition(780, 480);
        
        //bouton IDAStar
        rectBoutonIDAStar_.setSize(sf::Vector2f(200, 50));
        rectBoutonIDAStar_.setOutlineColor(sf::Color::White);
        rectBoutonIDAStar_.setOutlineThickness(2);
        rectBoutonIDAStar_.setPosition(330, 540); 

        texteBoutonIDAStar_.setFont(font_);
        texteBoutonIDAStar_.setString("Voir IDA*");
        texteBoutonIDAStar_.setCharacterSize(24);
        texteBoutonIDAStar_.setFillColor(sf::Color::White);
        texteBoutonIDAStar_.setPosition(380, 550);

        // bouton Greedy
        rectBoutonGreedy_.setSize(sf::Vector2f(200, 50));
        rectBoutonGreedy_.setOutlineColor(sf::Color::White);
        rectBoutonGreedy_.setOutlineThickness(2);
        rectBoutonGreedy_.setPosition(550, 540); 

        texteBoutonGreedy_.setFont(font_);
        texteBoutonGreedy_.setString("Voir Greedy");
        texteBoutonGreedy_.setCharacterSize(24);
        texteBoutonGreedy_.setFillColor(sf::Color::White);
        texteBoutonGreedy_.setPosition(560, 550);

        //affichage instruction interface solver
        texteInstruction_.setFont(font_);
        texteInstruction_.setCharacterSize(18);
        texteInstruction_.setFillColor(sf::Color::Yellow);
        texteInstruction_.setString("Echap : Fermer");
        texteInstruction_.setPosition(360, 600);
        
    }
    void JeuScene::lancerSolver() {
        texteResultat_.setString("Calcul des solutions en cours...");
        showPopup_ = true;

        // On force l'affichage du message d'attente immédiatement
        if (gfx_.getWindow()) {
            gfx_.getWindow()->draw(fondPopup_);
            gfx_.getWindow()->draw(texteResultat_);
            gfx_.getWindow()->display();
        }
        
        //Lancer BFS
        SolverBFS solverBFS;
        rapportBFS_ = solverBFS.resoudre(game_->getLevel(), game_->getEtat());

        //Lancer A*
        SolverAStar solverAStar;
        rapportAStar_ = solverAStar.resoudre(game_->getLevel(), game_->getEtat());

        //Lancer BackTracking
        SolverBackTracking SolverBackTracking;
        rapportBackTracking_ = SolverBackTracking.resoudre(game_->getLevel(), game_->getEtat());

        //Lancer IDAStar
        SolverIDAStar SolverIDAStar;
        rapportIDAStar_ = SolverIDAStar.resoudre(game_->getLevel(), game_->getEtat());

        //Lancer Greedy
        SolverGreedy solverGreedy;
        rapportGreedy_ = solverGreedy.resoudre(game_->getLevel(), game_->getEtat());

        std::map<sf::RectangleShape*, Rapport> tabRectRapport;
        tabRectRapport.insert({&rectBoutonAStar_, rapportAStar_});
        tabRectRapport.insert({&rectBoutonBackTracking_, rapportBackTracking_});
        tabRectRapport.insert({&rectBoutonBFS_, rapportBFS_});
        tabRectRapport.insert({&rectBoutonIDAStar_, rapportIDAStar_});
        tabRectRapport.insert({&rectBoutonGreedy_, rapportGreedy_});

        /**
         * Affichage interface des solveurs
         */
        std::string msg = "COMPARATIF DES ALGORITHMES :\n\n";
        texteResultat_.setString(msg);

        for (auto& [rect, rapport] : tabRectRapport) {
            ecrireMessageSolver(rapport, *rect, msg);
        }

        texteResultat_.setString(msg);
    }
    void JeuScene::gererEvenement(sf::Event& event) {
        if (showPopup_) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape){
                    showPopup_ = false;
                }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i pixelPos(event.mouseButton.x, event.mouseButton.y);
                sf::Vector2f souris(event.mouseButton.x, event.mouseButton.y);

                std::map<sf::RectangleShape*, Rapport> tabRectRapport;
                tabRectRapport.insert({&rectBoutonAStar_, rapportAStar_});
                tabRectRapport.insert({&rectBoutonBackTracking_, rapportBackTracking_});
                tabRectRapport.insert({&rectBoutonBFS_, rapportBFS_});
                tabRectRapport.insert({&rectBoutonIDAStar_, rapportIDAStar_});
                tabRectRapport.insert({&rectBoutonGreedy_, rapportGreedy_});

                for (auto& [rect, rapport] : tabRectRapport) {
                    cliqueBoutonAlgo(rapport, *rect, souris);
                }
            }
            return; 
    }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::H) {
            lancerSolver();
            return;
        }

        if (!game_) return;
        Input::Resultat res = input_.lire(event);

        switch(res.action) {
            case Input::Action::Deplacement:
                game_->deplacerJoueur(res.direction);
                break;
            case Input::Action::Annuler:
                game_->annuler();
                break;
            case Input::Action::Quitter:
                manager_.changerScene(SceneType::Menu);
                break;
            default:
                break;
        }
    }
    
    

    void JeuScene::mettreAJour() {
        if (!game_) return;

        if (animationEnCours_) {
            if (timerAnimation_.getElapsedTime().asSeconds() > 0.15f) {
                if (indexSolution_ < (int)solution_.size()) {
                    game_->deplacerJoueur(solution_[indexSolution_]);
                    indexSolution_++;
                    timerAnimation_.restart();
                } else {
                    animationEnCours_ = false;
                }
            }
            return;
        }

        if (game_->estGagne()) {
            progression_.sauvegarderProgression(niveau_);

            int coups = game_->getNbCoups(); 
            float temps = chronometre_.getElapsedTime().asSeconds();
            progression_.sauvegarderSiMeilleur(niveau_, coups, temps);
            
            int suivant = niveau_ + 1;

            if (!chargerNiveau(suivant)) {
                manager_.changerScene(SceneType::Menu, 0);
            }
        }
    }

    void JeuScene::dessiner(sf::RenderWindow& window) {
        if (!game_) return;
        gfx_.afficherPlateau(game_->getEtat(), game_->getLevel());

        if (showPopup_) {
            window.draw(fondPopup_);
            window.draw(texteResultat_);
            window.draw(texteInstruction_);

            window.draw(rectBoutonAStar_);
            window.draw(texteBoutonAStar_);

            window.draw(rectBoutonBFS_);
            window.draw(texteBoutonBFS_);

            window.draw(rectBoutonBackTracking_);
            window.draw(texteBoutonBackTracking_);

            window.draw(rectBoutonIDAStar_);
            window.draw(texteBoutonIDAStar_);

            window.draw(rectBoutonGreedy_);
            window.draw(texteBoutonGreedy_);

            
        }
    }

    bool JeuScene::chargerNiveau(int niveau) {
        Level lvl;
        Etat etat;
        etat.positionCaisse.clear();

        try {
            ChargeurNiveau::charger(nomNiveau(niveau), lvl, etat);
        } catch (...) {
            return false;
        }

        level_ = lvl;
        etat_ = etat;
        niveau_ = niveau;

        game_ = std::make_unique<Game>(level_, etat_);
        gfx_.InitialiserAffichage(game_->getLevel());

        chronometre_.restart();

        return true;
    }
    /**
     * Ecrit dans msg le message a afficher dans l'interface des solveurs à partir du rapport r 
     * Change la couleur du boutons pour le solveur selon r
     * Si r est resolu --> vert
     * Sinon --> rouge
     * 
     * @param Rapport r rapport du solveur
     * @param &rect rectangle du bouton ddu solveur
     * @param String &msg message a afficher sur l'interface des solveurs
     */
    void JeuScene::ecrireMessageSolver(Rapport r, sf::RectangleShape &rect, std::string &msg){
        msg += "[ " + r.nomAlgo + " ]";
        if(r.resolu){
            msg += " Succes : " + std::to_string(r.nbActions) + " coups | "
            + std::to_string(r.noeudsExplores) + " noeuds ("
            + std::to_string(r.tempsExecution).substr(0, 5) + "s)\n";
            rect.setFillColor(sf::Color(0, 150, 0)); //vert si succès
        }else {
            msg += "Echec / Trop long\n";
            rect.setFillColor(sf::Color(150, 0, 0)); //sinon rouge
        }
        msg += "\n";
    }
    /**
     * Ajoute l'evenement cliquer sur les boutons des solveurs
     * 
     * @param Rapport r rapport du solveur
     * @param rect rectangle du bouton du solveur
     * @param souris curseur de la souris 
     */
    void JeuScene::cliqueBoutonAlgo(Rapport r, sf::RectangleShape &rect, sf::Vector2f souris){
        if (rect.getGlobalBounds().contains(souris)) {
            if (r.resolu && rect.getGlobalBounds().contains(souris)) {
                solution_ = r.chemin;
                showPopup_ = false;
                animationEnCours_ = true;
                indexSolution_ = 0;
                timerAnimation_.restart();
            }
        }
    }
}