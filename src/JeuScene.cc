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

        fondPopup_.setSize(sf::Vector2f(600, 300));
        fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
        fondPopup_.setOutlineColor(sf::Color::White);
        fondPopup_.setOutlineThickness(2);
        fondPopup_.setPosition(340, 200); // changer si nécessaire

        texteResultat_.setFont(font_);
        texteResultat_.setCharacterSize(24);
        texteResultat_.setFillColor(sf::Color::White);
        texteResultat_.setPosition(360, 220);

        texteInstruction_.setFont(font_);
        texteInstruction_.setCharacterSize(18);
        texteInstruction_.setFillColor(sf::Color::Yellow);
        texteInstruction_.setString("Entree : Voir l'animation | Echap : Fermer");
        texteInstruction_.setPosition(360, 450);
    }

    void JeuScene::lancerSolver() {
        texteResultat_.setString("Calcul en cours...");
        showPopup_ = true;

        if (gfx_.getWindow()) {
            gfx_.getWindow()->draw(fondPopup_);
            gfx_.getWindow()->draw(texteResultat_);
            gfx_.getWindow()->display();
        }

        SolverAStar solver;
        Rapport r = solver.resoudre(game_->getLevel(), game_->getEtat());

        std::string msg;
        if (r.resolu) {
            msg += "SOLUTION TROUVEE !\n\n";
            msg += "Algorithme : A*\n";
            msg += "Temps : " + std::to_string(r.tempsExecution).substr(0, 5) + " s\n";
            msg += "Noeuds explores : " + std::to_string(r.noeudsExplores) + "\n";
            msg += "Nombre de pas : " + std::to_string(r.nbActions);

            solution_ = r.chemin;
        } else {
            msg += "ECHEC DU SOLVER\n\n";
            msg += "Trop complexe ou pas de solution.";
            solution_.clear();
        }

        texteResultat_.setString(msg);
    }

    void JeuScene::gererEvenement(sf::Event& event) {
        if (showPopup_) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    showPopup_ = false;
                }

                if (event.key.code == sf::Keyboard::Enter && !solution_.empty()) {
                    showPopup_ = false;
                    animationEnCours_ = true;
                    indexSolution_ = 0;
                    timerAnimation_.restart();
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