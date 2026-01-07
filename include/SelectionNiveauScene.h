#ifndef SOKOBAN_SELECTION_NIVEAU_SCENE_H
#define SOKOBAN_SELECTION_NIVEAU_SCENE_H

#include "Scene.h"
#include "Progression.h"
#include "ChangementScene.h"
#include <vector>

namespace sokoban {

class SelectionNiveauScene : public Scene {
private:
    ChangementScene& manager;
    Progression progression; // savoir quels niveaux sont débloqués
    sf::Font police;
    sf::Text titre;
    
    // boutons pour les niveaux 
    std::vector<sf::RectangleShape> boutons;
    std::vector<sf::Text> textesBoutons;

public:
    SelectionNiveauScene(ChangementScene& m);

    /**
     * Vérifie si on a cliqué sur un bouton débloqué.
     * Utilise Progression::chargerNiveauMax().
     */
    void gererEvenement(sf::Event& event) override;

    void mettreAJour() override;

    /**
     * Dessine les boutons.
     * Si un niveau est verrouillé, on le dessine diféremment
     */
    void dessiner(sf::RenderWindow& window) override;
};

} 

#endif