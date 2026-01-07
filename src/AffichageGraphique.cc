#include "../include/AffichageGraphique.h"
#include <iostream>

namespace sokoban {

    static std::string joinPath(const std::string& dir, const std::string& file){
        if (dir.empty()) return file;
        if (dir.back() == '/' || dir.back() == '\\') return dir + file;
        return dir + "/" + file; 
    }

    AffichageGraphique::AffichageGraphique()
    : m_window(nullptr), m_tileSize(32), m_hasFont(false) {}

    void AffichageGraphique::setWindow(sf::RenderWindow* window) {
        m_window = window;
    }

    void AffichageGraphique::setTileSize(int tileSize) {
        m_tileSize = tileSize;

        const float s = static_cast<float>(m_tileSize) / 32.f;

        m_sprWall.setScale(s,s);
        m_sprFloor.setScale(s,s);
        m_sprGoal.setScale(s,s);
        m_sprBox.setScale(s,s);
        m_sprBoxGoal.setScale(s,s);
        m_sprPlayer.setScale(s,s);
        m_sprPlayerGoal.setScale(s,s);
    }

    void AffichageGraphique::InitialiserAffichage(const Level& plateau) {
        posMur.clear();
        posChemin.clear();
        posObjectif.clear();

        for(int i = 0; i < plateau.getHeight(); ++i) {
            for (int j = 0; j < plateau.getWidth(); ++j) {
                Position p{j, i};

                if (plateau.isWall(p))
                    posMur.insert(p);
                else if (plateau.isGoal(p)) {
                    posObjectif.insert(p);
                    posChemin.insert(p);
                } else if (plateau.isFloor(p))
                    posChemin.insert(p);
                else
                    continue;
            }
        }
    }

    bool AffichageGraphique::chargerRessources(const std::string& assetsDir) {
        auto load = [&](sf::Texture& tex, const std::string& file) {
            std::string path = joinPath(assetsDir, file);
            if (!tex.loadFromFile(path)) {
                std::cerr << "[SFML] Erreur chargement : " << path << "\n";
                return false;
            }
            tex.setSmooth(false);
            return true;
        };

        if (!load(m_texWall, "SOKOBAN_WALL.png")) return false;
        if (!load(m_texFloor, "SOKOBAN_GROUND.png")) return false;
        if (!load(m_texGoal, "SOKOBAN_GROUND_GOAL.png")) return false;
        if (!load(m_texBox, "SOKOBAN_CRATE.png")) return false;
        if (!load(m_texBoxGoal, "SOKOBAN_CRATE_GOAL.png")) return false;
        if (!load(m_texPlayer, "SOKOBAN_PLAYER.png")) return false;
        if (!load(m_texPlayerGoal, "SOKOBAN_GROUND_PLAYER_GOAL.png")) return false;

        m_sprWall.setTexture(m_texWall);
        m_sprFloor.setTexture(m_texFloor);
        m_sprGoal.setTexture(m_texGoal);
        m_sprBox.setTexture(m_texBox);
        m_sprBoxGoal.setTexture(m_texBoxGoal);
        m_sprPlayer.setTexture(m_texPlayer);
        m_sprPlayerGoal.setTexture(m_texPlayerGoal);

        return true;
    }


    bool AffichageGraphique::chargerPolice(const std::string& fontPath) {
        if (!m_font.loadFromFile(fontPath)) {
            std::cerr << "[SFML] Erreur chargement policie : " << fontPath << "\n";
            return false;
        }
        m_hasFont = true;
        m_text.setFont(m_font);
        return true;
    }

    sf::Vector2f AffichageGraphique::toPixel(const Position& p) const {
        return sf::Vector2f(
            static_cast<float>(p.x * m_tileSize),
            static_cast<float>(p.y * m_tileSize)
        );
    }

    void AffichageGraphique::drawAt(const sf::Sprite& spr, const Position& p) const {
        sf::Sprite s = spr;
        s.setPosition(toPixel(p));
        m_window->draw(s);
    }

    void AffichageGraphique::afficherPlateau(const Etat& courant, const Level& plateau) {
        if (!m_window) return;

        m_window->clear(sf::Color::Black);

        for (int y = 0; y < plateau.getHeight(); ++y) {
            for (int x = 0; x < plateau.getWidth(); ++x) {
                Position p{x, y};
                if (plateau.isFloor(p)) {
                    drawAt(m_sprFloor, p);
                }
            }
        }

        // objectifs
        for (const auto& p : posObjectif) drawAt(m_sprGoal, p);

        // murs
        for (const auto& p : posMur) drawAt(m_sprWall, p);

        // caisses
        for (const auto& p : courant.positionCaisse) {
            bool surObjectif = (posObjectif.count(p) > 0);
            drawAt(surObjectif ? m_sprBoxGoal : m_sprBox, p);
        }

        // joueur
        const Position& pj = courant.positionJoueur;
        bool surObjectif = (posObjectif.count(pj) > 0);
        drawAt(surObjectif ? m_sprPlayerGoal : m_sprPlayer, pj);

        m_window->display();
    }

    void AffichageGraphique::afficherFin(bool estGagne, const Joueur& j, int nbCoup, int nbAnnuler) {
        if (!m_window || !m_hasFont) return;

        std::string texte;
        texte += estGagne ? "VICTOIRE\n\n" : "ECHEC\n\n";
        texte += "Joueur : " + j.getPseudo() + "\n";
        texte += "Coups : " + std::to_string(nbCoup) + "\n";
        texte += "Annuler : " + std::to_string(nbAnnuler);

        m_text.setString(texte);
        m_text.setCharacterSize(26);

        sf::FloatRect r = m_text.getLocalBounds();
        m_text.setOrigin(r.left + r.width / 2.f, r.top + r.height / 2.f);
        m_text.setPosition(
            m_window->getSize().x / 2.f,
            m_window->getSize().y / 2.f
        );

        m_window->clear(sf::Color::Black);
        m_window->draw(m_text);
        m_window->display();
    }

} // namespace sokoban