#include "../include/Game.h"

namespace sokoban {

    Game::Game(const Level& niveau, const Etat& etatInitial)
        : level_(niveau),
          etatInitial_(etatInitial),
          etatCourant_(etatInitial) {}

    const Etat& Game::getEtat() const {
        return etatCourant_;
    }

    const Level& Game::getLevel() const {
        return level_;
    }

    void Game::reset() {
        etatCourant_ = etatInitial_;
        historique_.clear();
        nbCoups_ = 0;        
        nbAnnulations_ = 0;
    }

    Position Game::delta(Direction dir) const {
        switch (dir) {
            case Direction::Haut: return {0, -1};
            case Direction::Bas: return {0, 1};
            case Direction::Gauche: return {-1, 0};
            case Direction::Droite: return {1, 0};
        }
        return {0, 0};
    }

    bool Game::caissePresente(Position p) const {
        return etatCourant_.positionCaisse.count(p) > 0;
    }

    bool Game::caseLibre(Position p) const {
        if (!level_.inBounds(p)) return false;
        if (level_.isWall(p)) return false;
        if (caissePresente(p)) return false;
        return true;
    }

    bool Game::deplacerJoueur(Direction dir) {
        Position d = delta(dir);
        Position next {
            etatCourant_.positionJoueur.x + d.x,
            etatCourant_.positionJoueur.y + d.y
        };

        // mur
        if (!level_.inBounds(next) || level_.isWall(next)) return false;

        // libre
        if (!caissePresente(next)) {
            historique_.push_back(etatCourant_);
            etatCourant_.positionJoueur = next;
            nbCoups_++;
            return true;
        }

        // cas caisse devant
        Position next2 {
            next.x + d.x,
            next.y + d.y
        };

        if (!caseLibre(next2)) return false;

        historique_.push_back(etatCourant_);

        etatCourant_.positionCaisse.erase(next);
        etatCourant_.positionCaisse.insert(next2);
        etatCourant_.positionJoueur = next;

        nbCoups_++;
        return true;
    }

    bool Game::annuler() {
        if (historique_.empty()) return false;

        etatCourant_ = historique_.back();
        historique_.pop_back();
        nbAnnulations_++;
        return true;
    }

    bool Game::estGagne() const {
        for (int y = 0; y < level_.getHeight(); ++y) {
            for (int x = 0; x < level_.getWidth(); ++y) {
                Position p{x,y};
                if (level_.isGoal(p)) {
                    if (etatCourant_.positionCaisse.count(p) == 0)
                        return false;
                }
            }
        }
        return true;
    }

} // namespace sokoban