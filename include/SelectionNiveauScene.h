#ifndef SOKOBAN_SELECTION_NIVEAU_SCENE_H
#define SOKOBAN_SELECTION_NIVEAU_SCENE_H

#include "EditeurNiveauScene.h"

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
    
    bool estBonus_;

    // boutons pour les niveaux 
    std::vector<sf::RectangleShape> boutons;
    std::vector<sf::Text> textesBoutons;

    //boutons pour les niveaux bonus
    std::vector<sf::RectangleShape> boutonsBonus;
    std::vector<sf::Text> textesBoutonsBonus;
    //editeur de niveau pour savoir si notre affichage est a jour
    EditeurNiveauScene &editeur_;

    //bouton reset
    sf::RectangleShape rectBoutonReset_;
    sf::Text texteBoutonReset_;


public:
    SelectionNiveauScene(ChangementScene& m, EditeurNiveauScene &ed);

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