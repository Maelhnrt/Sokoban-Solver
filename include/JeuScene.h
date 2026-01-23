#ifndef SOKOBAN_JEU_SCENE_H
#define SOKOBAN_JEU_SCENE_H

#include "Scene.h"
#include "Game.h"
#include "Progression.h"
#include "ChangementScene.h"
#include "ChargeurNiveau.h"
#include "AffichageGraphique.h"
#include "Level.h"
#include "Etat.h"
#include "Direction.h"
#include "InputGraphique.h"
#include "Solver.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp> 
#include <memory>
#include <string>
#include <future> //programmation asynchrone

namespace sokoban {

    class JeuScene : public Scene {
    private:

        bool chargerNiveau(int niveau);
        void lancerSolver();

        int niveau_;
        Level level_;
        Etat etat_;
        bool estBonus_;
        std::unique_ptr<Game> game_;
        
        // Variables pour le message "Bloqué"
        sf::Text texteBloque_;

        //info text
        std::vector<sf::Text> txtInfo_;

        InputGraphique input_;
        Progression progression_;
        ChangementScene& manager_;
        AffichageGraphique& gfx_;

        sf::Clock chronometre_;

        bool showPopup_;
        sf::Font font_;
        sf::RectangleShape fondPopup_;
        sf::Text texteResultat_;
        sf::Text texteInstruction_;

        //Ajout  boutons
        Rapport rapportAStar_;
        Rapport rapportBackTracking_;
        Rapport rapportGreedy_;

        sf::RectangleShape rectBoutonAStar_;
        sf::Text texteBoutonAStar_;

        sf::RectangleShape rectBoutonBackTracking_;
        sf::Text texteBoutonBackTracking_;

        sf::RectangleShape rectBoutonGreedy_;
        sf::Text texteBoutonGreedy_;
        
        std::vector<Direction> solution_;
        bool animationEnCours_;
        int indexSolution_;
        sf::Clock timerAnimation_;

        bool calculEnCours_ = false; 
        
        // Stockage des calculs parallèles
        std::future<Rapport> f_astar_;
        std::future<Rapport> f_bt_;
        std::future<Rapport> f_greedy_;

        /**
         * @brief rafraichis l'affichage dynamique des textes des algos 
         * lorsqu'ils trouvent une solution ou abandonnent
         */
        void rafraichirTexteComparatif();
        /**
         * @brief Ecrit le message des solveurs
         * 
         * @param r Rapport du solveur
         * @param rect rectangle du bouton du solveur
         * @param msg message a afficher
         */
        static void ecrireMessageSolver(Rapport r, sf::RectangleShape &rect, std::string &msg);
        /**
         * @brief gere les clique sur les boutons des algos
         * 
         * @param r Rapport de l'algo cliqué
         * @param rect rectangle du bouton cliqué
         * @param souris position de la souris
         */
        void cliqueBoutonAlgo(Rapport r, sf::RectangleShape &rect, sf::Vector2f souris);
        
        /**
         * @brief Fonction pour forcer l'arrêt et mettre à jour l'interface des algos
         */
        void arreterCalculs();
    public:
        /**
         * @brief Afficher le niveau
         *
         * @param niveau Numero du niveau à charger (0 à 9)
         * @param m Référence vers le manager pour changer de scène après une victoire
         * @param gfx Référence vers l'affichage graphique
         */
        JeuScene(int niveau, ChangementScene& m, AffichageGraphique& gfx, bool estBonus);

        /**
         * @brief Gère les touches en appelant game.deplacerJoueur()
         */
        void gererEvenement(sf::Event& event) override;

        /**
         * @brief Vérifie si game.estGagne(). 
         */
        void mettreAJour() override;

        /**
         * @brief Parcourt le plateau pour dessiner chaque case avec SFML
         */
        void dessiner(sf::RenderWindow& window) override;
        /**
         * @brief Met à jour l'affichage des informations relatif au niveau (coup, retour en arrière, niveau)
         */
        void mettreAJourInfoTexte();
    };

} 

#endif