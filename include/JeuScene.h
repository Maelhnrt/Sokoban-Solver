#ifndef SOKOBAN_JEU_SCENE_H
#define SOKOBAN_JEU_SCENE_H

#include "Scene.h"           
#include "Game.h"            
#include "Progression.h"     
#include "ChangementScene.h" 
#include <map>

namespace sokoban {

class JeuScene : public Scene {
private:
    Game game;              
    Progression progression; 
    ChangementScene& manager; 
    
    // Ressources graphiques
    sf::Texture texMur, texCaisse, texJoueur, texObjectif, texSol;
    sf::Sprite spriteJeu;
    const int TILE_SIZE = 32; // Taille d'une case en pixesl

public:
    /**
     * @param niveau Numero du niveau à charger (0 à 9)
     * @param m Référence vers le manager pour changer de scène après une victoire
     */
    JeuScene(int niveau, ChangementScene& m);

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
};

} 

#endif