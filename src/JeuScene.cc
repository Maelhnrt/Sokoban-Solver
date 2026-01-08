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
        : progression_("sauvegarde/progression.txt", "sauvegarde/scores.txt"),
          manager_(m),
          gfx_(gfx), 
          niveau_(niveau) 
        {

        niveau_ = niveau;
        
        if (!chargerNiveau(niveau_)) {
            manager_.changerScene(SceneType::Menu, 0);
            return;
        }
    }

    void JeuScene::gererEvenement(sf::Event& event) {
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

    void JeuScene::dessiner(sf::RenderWindow&) {
        if (!game_) return;
        gfx_.afficherPlateau(game_->getEtat(), game_->getLevel());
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