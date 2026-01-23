#ifndef SOKOBAN_AFFICHAGE_GRAPHIQUE_H
#define SOKOBAN_AFFICHAGE_GRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include <set>
#include <string>

#include "Level.h"
#include "Etat.h"
#include "Position.h"

/**
 * @class AffichageGraphique
 * @brief Affichage graphique SFML (aucune logique de jeu ici)
 * Dessine Level (murs/objectifs/sol)
 * Dessine Etat (joueur/caisses)
 * Peut afficher un HUD (coups niveau, etc.)
 */
namespace sokoban {

    class AffichageGraphique {
        public:
            // par défaut
            AffichageGraphique();

            /**
             * @brief Place les murs et les objectifs
             *
             * @param level murs et objectifs
             * @param etat joueurs et caisses
             */
            void InitialiserAffichage(const Level& level);

            /**
             *@brief Permet de charger les asset à partir d'un répertoire
            * 
            * @param assetsDir dossier contenant les assets
            * 
            * @return retourne vrai si les ressources sont chargé correctement faux sinon
            */
            bool chargerRessources(const std::string& assetsDir);

            /**
             *@brief Permet de charger une police pour le HUD
            *
            * @param fontPath chemin du dossier contenant la police
            * 
            * @return retourne vrai si la police est chargé faux sinon 
            */
            bool chargerPolice(const std::string& fontPath);

            /**
             * @brief Définit la fenêtre principale du jeu
             * 
             * @param window fenetre du jeu
             */
            void setWindow(sf::RenderWindow* window);

            /**
             * @brief Retourne la fenêtre
             * 
             * @return retourne la fenetre du jeu
             */
            sf::RenderWindow* getWindow() const { return m_window; }

            /**
             * @brief (Optionnel) Permet de changer la taille d'une case
             *
             * @param tileSize taille en pixels d'une case
             */
            void setTileSize(int tileSize);

            /**
             * @brief Affiche le plateau complet
             *
             * @param courant contient les caisses et le joueur
             * @param plateau contient les murs et les objectifs
             */
            void afficherPlateau(const Etat& courant, const Level& plateau);

            /**
             * @brief Affiche l'écran de fin
             *
             * @param estGagne true si le joueur a gagné le niveau, false sinon
             * @param j le joueur 
             * @param nbCoup nombre de déplacement du joueur
             * @param nbAnnuler nombre de fois qu'on a fait le retour
             */
            void afficherFin(bool estGagne, int nbCoup, int nbAnnuler);
        
        private:
            /**
             * @brief convertit une position en pixel
             * 
             * @param p position a convertir
             * 
             * @return retourne une position en pixel
             */
            sf::Vector2f toPixel(const Position& p) const;
            /**
             * @brief Dessine un sprite a une position
             * 
             * @param spr sprite a dessiner
             * @param p position ou dessiner
             */
            void drawAt(const sf::Sprite& spr, const Position& p) const;

            std::set<Position> posMur;
            std::set<Position> posChemin;
            std::set<Position> posObjectif;

            sf::RenderWindow* m_window = nullptr;
            int m_tileSize = 32;

            sf::Texture m_texWall, m_texFloor, m_texGoal; // fixe
            sf::Texture m_texBox, m_texBoxGoal; // dynamique
            sf::Texture m_texPlayer, m_texPlayerGoal; // dynamique

            sf::Sprite m_sprWall, m_sprFloor, m_sprGoal; // fixe
            sf::Sprite m_sprBox, m_sprBoxGoal; // dynamique
            sf::Sprite m_sprPlayer, m_sprPlayerGoal; // dynamique

            sf::Font m_font;
            bool m_hasFont = false;
            mutable sf::Text m_text;
        };
}

#endif // SOKOBAN_AFFICHAGE_GRAPHIQUE_H