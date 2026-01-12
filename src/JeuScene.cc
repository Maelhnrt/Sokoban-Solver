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

        fondPopup_.setSize(sf::Vector2f(800, 500));
        fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
        fondPopup_.setOutlineColor(sf::Color::White);
        fondPopup_.setOutlineThickness(2);
        fondPopup_.setPosition(290, 160); // changer si nécessaire

        texteResultat_.setFont(font_);
        texteResultat_.setCharacterSize(24);
        texteResultat_.setFillColor(sf::Color::White);
        texteResultat_.setPosition(360, 220);

        // Boutons A*
        rectBoutonAStar_.setSize(sf::Vector2f(200, 50));
        rectBoutonAStar_.setOutlineColor(sf::Color::White);
        rectBoutonAStar_.setOutlineThickness(2);
        rectBoutonAStar_.setPosition(330, 450); 

        texteBoutonAStar_.setFont(font_);
        texteBoutonAStar_.setString("Voir A*");
        texteBoutonAStar_.setCharacterSize(24);
        texteBoutonAStar_.setFillColor(sf::Color::White);
        texteBoutonAStar_.setPosition(380, 460); 
        
        //boutons BFS
        rectBoutonBFS_.setSize(sf::Vector2f(200, 50));
        rectBoutonBFS_.setOutlineColor(sf::Color::White);
        rectBoutonBFS_.setOutlineThickness(2);
        rectBoutonBFS_.setPosition(825, 450); // En bas à droite

        texteBoutonBFS_.setFont(font_);
        texteBoutonBFS_.setString("Voir BFS");
        texteBoutonBFS_.setCharacterSize(24);
        texteBoutonBFS_.setFillColor(sf::Color::White);
        texteBoutonBFS_.setPosition(875, 460);
        
        //boutons BackTracking
        rectBoutonBackTracking_.setSize(sf::Vector2f(250, 50));
        rectBoutonBackTracking_.setOutlineColor(sf::Color::White);
        rectBoutonBackTracking_.setOutlineThickness(2);
        rectBoutonBackTracking_.setPosition(550, 450); 

        texteBoutonBackTracking_.setFont(font_);
        texteBoutonBackTracking_.setString("Voir BackTracking");
        texteBoutonBackTracking_.setCharacterSize(24);
        texteBoutonBackTracking_.setFillColor(sf::Color::White);
        texteBoutonBackTracking_.setPosition(560, 460);

        texteInstruction_.setFont(font_);
        texteInstruction_.setCharacterSize(18);
        texteInstruction_.setFillColor(sf::Color::Yellow);
        texteInstruction_.setString("Echap : Fermer");
        texteInstruction_.setPosition(360, 510);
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
        rapportBackTracking_ = SolverBackTracking.resoudreLim(game_->getLevel(), game_->getEtat());


        std::string msg = "COMPARATIF DES ALGORITHMES :\n\n";
        texteResultat_.setString(msg);
        //A*
        msg += "[ A* ] ";
        if (rapportAStar_.resolu) {
            msg += "Succes : " + std::to_string(rapportAStar_.nbActions) + " coups | "
                + std::to_string(rapportAStar_.noeudsExplores) + " noeuds (" 
                 + std::to_string(rapportAStar_.tempsExecution).substr(0, 5) + "s)\n";
            rectBoutonAStar_.setFillColor(sf::Color(0, 150, 0)); //vert si succès
        } else {
            msg += "Echec / Trop long\n";
            rectBoutonAStar_.setFillColor(sf::Color(150, 0, 0)); //sinon rouge
        }

        msg += "\n";

        // Bfs
        msg += "[ BFS ] ";
        if (rapportBFS_.resolu) {
            msg += "Succes : " + std::to_string(rapportBFS_.nbActions) + " coups | " 
                + std::to_string(rapportBFS_.noeudsExplores) + " noeuds ("
                 + std::to_string(rapportBFS_.tempsExecution).substr(0, 5) + "s)\n";
            rectBoutonBFS_.setFillColor(sf::Color(0, 150, 0));
        } else {
            msg += "Echec / Trop long\n";
            rectBoutonBFS_.setFillColor(sf::Color(150, 0, 0)); 
        }

        msg += "\n";

        msg += "[ BT ] ";
        if (rapportBackTracking_.resolu) {
            msg += "Succes : " + std::to_string(rapportBackTracking_.nbActions) + " coups | "
                + std::to_string(rapportBackTracking_.noeudsExplores) + " noeuds ("
                 + std::to_string(rapportBackTracking_.tempsExecution).substr(0, 5) + "s)\n";
            rectBoutonBackTracking_.setFillColor(sf::Color(0, 150, 0)); //vert si succès
        } else {
            msg += "Echec / Trop long\n";
            rectBoutonBackTracking_.setFillColor(sf::Color(150, 0, 0)); //sinon rouge
        }
        texteResultat_.setString(msg);
        
        msg += "\n";

        /*msg += "[ IDA* ] ";
        if (rapportBackTrackingLim_.resolu) {
            msg += "Succes : " + std::to_string(rapportBackTrackingLim_.nbActions) + " coups | "
                + std::to_string(rapportBackTrackingLim_.noeudsExplores) + " noeuds ("
                 + std::to_string(rapportBackTrackingLim_.tempsExecution).substr(0, 5) + "s)\n";
            rectBoutonBackTrackingLim_.setFillColor(sf::Color(0, 150, 0)); //vert si succès
        } else {
            msg += "Echec / Trop long\n";
            rectBoutonBackTrackingLim_.setFillColor(sf::Color(150, 0, 0)); //sinon rouge
        }

        texteResultat_.setString(msg);*/
    
    }

    void JeuScene::gererEvenement(sf::Event& event) {
        if (showPopup_) {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape){
                    showPopup_ = false;
                }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i pixelPos(event.mouseButton.x, event.mouseButton.y);
                sf::Vector2f souris(event.mouseButton.x, event.mouseButton.y);


                // Clic sur A*
                if (rectBoutonAStar_.getGlobalBounds().contains(souris)) {
                    if (rapportAStar_.resolu && rectBoutonAStar_.getGlobalBounds().contains(souris)) {
                        solution_ = rapportAStar_.chemin;
                        showPopup_ = false;
                        animationEnCours_ = true;
                        indexSolution_ = 0;
                        timerAnimation_.restart();
                    }
                }

                // Clic sur BFS 
                if (rectBoutonBFS_.getGlobalBounds().contains(souris)) {
                    if (rapportBFS_.resolu) {
                        solution_ = rapportBFS_.chemin;
                        showPopup_ = false;
                        animationEnCours_ = true;
                        indexSolution_ = 0;
                        timerAnimation_.restart();
                    }
                }

                // Clic sur Backtracking 
                if (rectBoutonBackTracking_.getGlobalBounds().contains(souris)) {
                    if (rapportBackTracking_.resolu) {
                        solution_ = rapportBackTracking_.chemin;
                        showPopup_ = false;
                        animationEnCours_ = true;
                        indexSolution_ = 0;
                        timerAnimation_.restart();
                    }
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

}