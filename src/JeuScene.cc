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
        : progression_("sauvegarde.txt"), manager_(m), gfx_(gfx), niveau_(niveau) {
        try {
            ChargeurNiveau::charger(nomNiveau(niveau_), level_, etat_);
        } catch (const std::exception& e) {
            std::cerr << "Erreur chargement niveau: " << e.what() << "\n";
            manager_.changerScene(SceneType::Menu);
            return;
        }

        game_ = std::make_unique<Game>(level_, etat_);

        gfx_.InitialiserAffichage(game_->getLevel());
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
            manager_.changerScene(SceneType::Niveau);
        }
    }

    void JeuScene::dessiner(sf::RenderWindow&) {
        if (!game_) return;
        gfx_.afficherPlateau(game_->getEtat(), game_->getLevel());
    }

}