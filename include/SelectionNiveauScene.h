#ifndef SOKOBAN_SELECTION_NIVEAU_SCENE_H
#define SOKOBAN_SELECTION_NIVEAU_SCENE_H

#include "Scene.h"
#include "Progression.h"
#include <vector>

namespace sokoban {

class SelectionNiveauScene : public Scene {
private:
    Progression progression; // savoir quels niveaux sont débloqués
    sf::Font police;
    sf::Text titre;
    
    // 10 boutons  pour les niveaux 00 à 09
    std::vector<sf::RectangleShape> boutons;
    std::vector<sf::Text> textesBoutons;

public:
    SelectionNiveauScene();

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