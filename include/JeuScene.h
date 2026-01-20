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

    //fenêtre pour mettre à jour en permanance l'affichage
    sf::RenderWindow &fenetreJeu;

    //info text
    sf::Text texteCoup_;
    sf::Text texteRetour_;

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
    Rapport rapportBFS_;
    Rapport rapportAStar_;
    Rapport rapportBackTracking_;
    Rapport rapportIDAStar_;
    Rapport rapportGreedy_;

    sf::RectangleShape rectBoutonBFS_;
    sf::Text texteBoutonBFS_;

    sf::RectangleShape rectBoutonAStar_;
    sf::Text texteBoutonAStar_;

    sf::RectangleShape rectBoutonBackTracking_;
    sf::Text texteBoutonBackTracking_;

    sf::RectangleShape rectBoutonIDAStar_;
    sf::Text texteBoutonIDAStar_;

    sf::RectangleShape rectBoutonGreedy_;
    sf::Text texteBoutonGreedy_;

    //bouton indice
    sf::RectangleShape rectBoutonIndice_;
    sf::Text texteBoutonIndice_;
    
    std::vector<Direction> solution_;
    bool animationEnCours_;
    int indexSolution_;
    sf::Clock timerAnimation_;
    
    static void ecrireMessageSolver(Rapport r, sf::RectangleShape &rect, std::string &msg);
    void cliqueBoutonAlgo(Rapport r, sf::RectangleShape &rect, sf::Vector2f souris);

    bool calculEnCours_ = false; 
    
    // Stockage des calculs parallèles
    std::future<Rapport> f_bfs_;
    std::future<Rapport> f_astar_;
    std::future<Rapport> f_bt_;
    std::future<Rapport> f_ida_;
    std::future<Rapport> f_greedy_;

    // Fonction pour rafraichir l'affichage dynamique
    void rafraichirTexteComparatif();

    // Fonction pour forcer l'arrêt et mettre à jour l'interface des algos
    void arreterCalculs();
public:
    /**
     * Afficher le niveau
     *
     * @param niveau Numero du niveau à charger (0 à 9)
     * @param m Référence vers le manager pour changer de scène après une victoire
     * @param gfx Référence vers l'affichage graphique
     */
    JeuScene(int niveau, ChangementScene& m, AffichageGraphique& gfx, sf::RenderWindow &window, bool estBonus);

    /**
     * Gère les touches en appelant game.deplacerJoueur()
     */
    void gererEvenement(sf::Event& event) override;

    /**
     * Vérifie si game.estGagne(). 
     */
    void mettreAJour() override;

    /**
     * Parcourt le plateau pour dessiner chaque case avec SFML
     */
    void dessiner(sf::RenderWindow& window) override;

    /**
     * Met à jour le texte du nombre de retour arrière
     */
    void mettreAJourRetourArriere();
    /**
     * Met à jour le texte du nombre de coup
     */
    void mettreAJourCoup();
    /**
     * 
     */
    void gererBoutonIndice();
};

} 

#endif