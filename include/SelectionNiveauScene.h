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
    /**
     * @struct BoutonNiveau
     * 
     * @brief Structure pour stocker les boutons des niveaux
     * 
     * @param niveau niveau relié au bouton
     * @param rect rectangle du bouton
     * @param txt texte du bouton
     */
    struct BoutonNiveau{
        int niveau;
        sf::RectangleShape rect;
        sf::Text txt;
    };

    ChangementScene& manager;
    Progression progression; // savoir quels niveaux sont débloqués
    sf::Font police;
    sf::Text titre;
    
    bool estBonus_; //vrai si on se trouve dans la section normale faux sinon

    // boutons pour les niveaux 
    std::vector<BoutonNiveau> boutonsNormaux_;

    //boutons pour les niveaux bonus
    std::vector<BoutonNiveau> boutonsBonus_;
    
    //boutons outils (retour au menu niveau bonus resset)
    std::vector<BoutonNiveau> boutonsOutils_;

    //editeur de niveau pour savoir si notre affichage est a jour
    EditeurNiveauScene &editeur_;


        //================================================
        //              GESTION DES ÉVÉNEMENT
        //================================================


    //================================================
    //              GESTION DES CLIQUES
    //================================================


    /**
     * @brief gere les clique de la souris
     * 
     * @param mousePos position de la souris
     */
    void gererCliqueSouris(sf::Vector2f &mousePos);
    /**
     * @brief gere les cliques sur un bouton outils (retour au menu, niveauBonus/classique reset)
     * 
     * @param b bouton cliqué
     */
    void gererCliqueBoutonOutils(BoutonNiveau &b);
    /**
     * @brief gere les clique sur un bouton d'un niveau bonus ou non
     * 
     * @param b bouton cliqué 
     * @param niveauMax niveau max dévérouillé par le joueur
     */
    void gererCliqueBoutonNiveau(BoutonNiveau &b, int niveauMax);


    //================================================
    //              GESTION DES SURVOLES
    //================================================

    /**
     * @brief Gere les survole des boutons
     * 
     * @param mousePos position de la souris
     */
    void gererSurvoleBoutons(sf::Vector2f &mousePos);

    /**
     * @brief Gere le survole des boutons niveau bonus
     * 
     * @param b bouton survolé
     * @param mousePos position du curseur
     */
    void gererSurvoleBoutonBonus(BoutonNiveau &b, sf::Vector2f &mousePos);
    /**
     * @brief Gere le survole des boutons de niveau classique
     * 
     * @param b bouton survolé
     * @param mousePos position du curseur
     */
    void gererSurvoleBoutonNiveauClassique(BoutonNiveau &b, sf::Vector2f &mousePos);
    /**
     * @brief Gere le survole des boutons outils (reset, retour au menu, niveauClassique/Bonus)
     * 
     * @param b bouton survolé
     * @param mousePos position du curseur
     */
    void gererSurvoleBoutonOutil(BoutonNiveau &b, sf::Vector2f &mousePos);

public:
    SelectionNiveauScene(ChangementScene& m, EditeurNiveauScene &ed);

    /**
     * @brief Gere les évennement sur la page (clique sur un boutons, sur une touche ...)
     * gere les changement de scène
     */
    void gererEvenement(sf::Event& event) override;
    /**
     * @brief Verifie si le nombre de boutons bonus est coherent 
     * avec le nombre de niveau bonus crée dans l'éditeur
     * Si ce n'est pas le cas les boutons bonus sont recreer
     */
    void mettreAJour() override;

    /**
     * @brief dessine les boutons des niveaux, niveaux bonus et outils
     */
    void dessiner(sf::RenderWindow& window) override;
};

} 

#endif