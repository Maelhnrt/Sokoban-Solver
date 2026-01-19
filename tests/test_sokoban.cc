#include <gtest/gtest.h>
#include "Position.h"
#include "Etat.h"
#include "Level.h"
#include "ChargeurNiveau.h"
#include <ncurses.h>        
#include "Input.h"        
#include "Direction.h"      
#include "Game.h"
#include "Affichage.h"
#include "Solver.h"
#include "JeuScene.h"
#include "ChangementScene.h"
#include "AffichageGraphique.h"
#include "Progression.h"
#include "InputGraphique.h"
#include "Heuristics.h"
#include <cstdio>


#include <fstream>


void preparerFichier(const std::string& nom, const std::string& contenu) {
    std::ofstream f(nom);
    f << contenu;
    f.close();
}
using namespace sokoban;


TEST(SokobanTest, VerificationPosition) {
    Position p1{5, 10}; // x=5, y=10
    Position p2{5, 10};
    Position p3{0, 0};


    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_EQ(p1.x, 5);
}


TEST(SokobanTest, VerificationEtat) {
    Etat e;
    Position joueur{2, 2};
   
    e.positionJoueur = joueur;
    EXPECT_EQ(e.positionJoueur.x, 2);
   
    e.positionCaisse.insert({3, 3});
    EXPECT_EQ(e.positionCaisse.size(), 1u);
}


TEST(ChargeurTest, FichierInexistant) {
    Level lvl;
    Etat etat;
    EXPECT_THROW(ChargeurNiveau::charger("chemin/inexistant.txt", lvl, etat), std::runtime_error);
}


TEST(ChargeurTest, LectureNiveauSimple) {
    preparerFichier("test_level.txt", "####\n#@.#\n#$.#\n####");


    Level lvl;
    Etat etat;


    ChargeurNiveau::charger("test_level.txt", lvl, etat);


    EXPECT_EQ(lvl.getWidth(), 4);
    EXPECT_EQ(lvl.getHeight(), 4);


    Position posAttendueJoueur{1, 1};
    EXPECT_TRUE(etat.positionJoueur == posAttendueJoueur);


    ASSERT_EQ(etat.positionCaisse.size(), 1u);
    Position posAttendueCaisse{1, 2};
    EXPECT_EQ(etat.positionCaisse.count(posAttendueCaisse), 1u);
    EXPECT_TRUE(lvl.isWall({0, 0}));
   
    EXPECT_TRUE(lvl.isGoal({2, 1}));
}


TEST(ChargeurTest, SymbolesCombines) {
    preparerFichier("test_combine.txt", "*");


    Level lvl;
    Etat etat;
   
    ChargeurNiveau::charger("test_combine.txt", lvl, etat);


    Position p{0, 0};
    EXPECT_TRUE(lvl.isGoal(p));
    ASSERT_EQ(etat.positionCaisse.size(), 1u);
    EXPECT_EQ(etat.positionCaisse.count(p), 1u);
}


TEST(LevelTest, DimensionsEtInitialisation) {
    Level l(10, 5);


    EXPECT_EQ(l.getWidth(), 10);
    EXPECT_EQ(l.getHeight(), 5);


    EXPECT_FALSE(l.isWall({0, 0}));
    EXPECT_FALSE(l.isGoal({9, 4}));
}


TEST(LevelTest, VerificationLimites) {
    Level l(5, 5);


    EXPECT_TRUE(l.inBounds({0, 0}));
    EXPECT_TRUE(l.inBounds({4, 4}));
    EXPECT_TRUE(l.inBounds({2, 2}));


    EXPECT_FALSE(l.inBounds({-1, 0}));
    EXPECT_FALSE(l.inBounds({0, -1}));
    EXPECT_FALSE(l.inBounds({5, 0}));  
    EXPECT_FALSE(l.inBounds({0, 5}));
}


TEST(LevelTest, GestionDesMurs) {
    Level l(3, 3);
    Position p{1, 1};


    EXPECT_FALSE(l.isWall(p));


    l.setWall(p, true);
    EXPECT_TRUE(l.isWall(p));


    EXPECT_FALSE(l.isWall({0, 0}));


    l.setWall(p, false);
    EXPECT_FALSE(l.isWall(p));
}


TEST(LevelTest, GestionDesObjectifs) {
    Level l(3, 3);
    Position p{2, 2};


    EXPECT_FALSE(l.isGoal(p));


    l.setGoal(p, true);
    EXPECT_TRUE(l.isGoal(p));


    EXPECT_FALSE(l.isGoal({0, 0}));


    l.setGoal(p, false);
    EXPECT_FALSE(l.isGoal(p));
}


TEST(AffichageTest, InitialisationPositions) {
    Level lvl(3, 3);
    lvl.setWall({0, 0}, true);
    lvl.setGoal({2, 2}, true);


    Affichage aff;
    aff.InitialiserAffichage(lvl);


    SUCCEED();
}


TEST(AffichageTest, InitialisationNiveauxVaries) {
    Affichage aff;


    Level petitLvl(1, 1);
    aff.InitialiserAffichage(petitLvl);


    Level grandLvl(50, 50);
    grandLvl.setWall({10, 10}, true);
    grandLvl.setGoal({40, 40}, true);
    aff.InitialiserAffichage(grandLvl);


    SUCCEED();
}
TEST(GameTest, DeplacementEtCollisionMur) {
    Level lvl(5, 5);
    lvl.setWall({2, 1}, true);
   
    Etat initial;
    initial.positionJoueur = {1, 1};
   
    Game game(lvl, initial);


    EXPECT_FALSE(game.deplacerJoueur(Direction::Droite));
    EXPECT_EQ(game.getEtat().positionJoueur.x, 1);
}


TEST(GameTest, LogiquePousserCaisse) {
    Level lvl(5, 5);
    Etat initial;
    initial.positionJoueur = {1, 1};
    initial.positionCaisse.insert({2, 1});
   
    Game game(lvl, initial);


    EXPECT_TRUE(game.deplacerJoueur(Direction::Droite));
    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);
    EXPECT_EQ(game.getEtat().positionCaisse.count({3, 1}), 1u);
}


TEST(GameTest, VerificationCompteurs) {
    Level lvl(5, 5);
    lvl.setWall({2, 1}, true);
   
    Etat initial;
    initial.positionJoueur = {1, 1};
   
    Game game(lvl, initial);


    game.deplacerJoueur(Direction::Droite);
    EXPECT_EQ(game.getNbCoups(), 0);


    game.deplacerJoueur(Direction::Bas);
    EXPECT_EQ(game.getNbCoups(), 1);


    game.annuler();
    EXPECT_EQ(game.getNbAnnulations(), 1);
}


TEST(GameTest, AnnulationMouvement) {
    Level lvl(5, 5);
    Etat initial;
    initial.positionJoueur = {1, 1};
   
    Game game(lvl, initial);
    game.deplacerJoueur(Direction::Bas);
   
    EXPECT_TRUE(game.annuler());
    EXPECT_EQ(game.getEtat().positionJoueur.y, 1);
}


TEST(InputTest, TestToucheZ) {
    initscr();            
    ungetch('z');          
   
    sokoban::Input input;
    auto res = input.lire();
   
    EXPECT_EQ(res.action, sokoban::Input::Action::Deplacement);
    EXPECT_EQ(res.direction, sokoban::Direction::Haut);
    endwin();              
}


TEST(InputTest, TestFlecheBas) {
    initscr();
    ungetch(KEY_DOWN);      
   
    sokoban::Input input;
    auto res = input.lire();
   
    EXPECT_EQ(res.direction, sokoban::Direction::Bas);
    endwin();
}


TEST(InputTest, TestEchapQuitter) {
    initscr();
    ungetch(27);          
   
    sokoban::Input input;
    auto res = input.lire();
   
    EXPECT_EQ(res.action, sokoban::Input::Action::Quitter);
    endwin();
}


TEST(InputTest, TestToucheInvalide) {
    initscr();
    ungetch('m');          
   
    sokoban::Input input;
    auto res = input.lire();
   
    EXPECT_EQ(res.action, sokoban::Input::Action::Aucun);
    endwin();
}




//Tests Solver
TEST(SolverTest, SimulerMouvementSimple) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};


    MoveResult res = Solver::simulerMouvement(lvl, e, Direction::Droite);


    EXPECT_TRUE(res.valide);
    EXPECT_EQ(res.nouvelEtat.positionJoueur.x, 3);
    EXPECT_EQ(res.nouvelEtat.positionJoueur.y, 2);
    EXPECT_FALSE(res.aPousse);
}


TEST(SolverTest, SimulerCollisionMur) {
    Level lvl(5, 5);
    lvl.setWall({3, 2}, true);
    Etat e;
    e.positionJoueur = {2, 2};


    MoveResult res = Solver::simulerMouvement(lvl, e, Direction::Droite);


    EXPECT_FALSE(res.valide);
    EXPECT_EQ(res.nouvelEtat.positionJoueur.x, 2);
}


TEST(SolverTest, SimulerPousseeCaisse) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};
    e.positionCaisse.insert({3, 2});


    MoveResult res = Solver::simulerMouvement(lvl, e, Direction::Droite);


    EXPECT_TRUE(res.valide);
    EXPECT_TRUE(res.aPousse);
   
    EXPECT_EQ(res.nouvelEtat.positionJoueur.x, 3);
    EXPECT_EQ(res.nouvelEtat.positionJoueur.y, 2);


    EXPECT_EQ(res.nouvelEtat.positionCaisse.count({3, 2}), 0u);
    EXPECT_EQ(res.nouvelEtat.positionCaisse.count({4, 2}), 1u);
}


TEST(SolverTest, SimulerPousseeImpossible) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {1, 1};
    e.positionCaisse.insert({2, 1});
    e.positionCaisse.insert({3, 1});


    MoveResult res = Solver::simulerMouvement(lvl, e, Direction::Droite);


    EXPECT_FALSE(res.valide);
    EXPECT_FALSE(res.aPousse);
    EXPECT_EQ(res.nouvelEtat.positionJoueur.x, 1);
}




TEST(SolverAlgoTest, BFS_ResolutionSimple) {
    Level lvl(3, 1);
    lvl.setGoal({2, 0}, true);
   
    Etat e;
    e.positionJoueur = {0, 0};
    e.positionCaisse.insert({1, 0});


    SolverBFS solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_TRUE(r.resolu);
    EXPECT_EQ(r.nbActions, 1);
    if (r.chemin.size() > 0) {
        EXPECT_EQ(r.chemin[0], Direction::Droite);
    }
}


TEST(SolverAlgoTest, AStar_ResolutionSimple) {
    Level lvl(4, 1);
    lvl.setGoal({3, 0}, true);
   
    Etat e;
    e.positionJoueur = {1, 0};
    e.positionCaisse.insert({2, 0});


    Solver::arretDemande = false;


    SolverAStar solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_TRUE(r.resolu) << "A* devrait résoudre ce niveau trivial";
    EXPECT_EQ(r.nbActions, 1);
}


TEST(SolverAlgoTest, BackTracking_ResolutionSimple) {
    Level lvl(4, 1);
    lvl.setGoal({3, 0}, true);
   
    Etat e;
    e.positionJoueur = {1, 0};
    e.positionCaisse.insert({2, 0});


    Solver::arretDemande = false;


    SolverBackTracking solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_TRUE(r.resolu) << "BackTracking devrait résoudre ce niveau trivial";
    EXPECT_GE(r.nbActions, 1);
}


TEST(SolverAlgoTest, Greedy_ResolutionComplexe) {
    Level lvl(5, 3);
    lvl.setWall({0,0}, true); lvl.setWall({1,0}, true); lvl.setWall({2,0}, true); lvl.setWall({3,0}, true); lvl.setWall({4,0}, true);
    lvl.setWall({0,1}, true);                                                                               lvl.setWall({4,1}, true);
    lvl.setWall({0,2}, true); lvl.setWall({1,2}, true); lvl.setWall({2,2}, true); lvl.setWall({3,2}, true); lvl.setWall({4,2}, true);


    lvl.setGoal({3, 1}, true);
   
    Etat e;
    e.positionJoueur = {1, 1};
    e.positionCaisse.insert({2, 1});


    Solver::arretDemande = false;


    SolverGreedy solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_TRUE(r.resolu);
    EXPECT_EQ(r.nbActions, 1);
}


TEST(SolverAlgoTest, Comparaison_AStar_vs_BFS) {
    Level lvl(5, 1);
    lvl.setGoal({4, 0}, true);
   
    Etat e;
    e.positionJoueur = {1, 0};
    e.positionCaisse.insert({2, 0});


    Solver::arretDemande = false;


    SolverBFS bfs;
    Rapport rBFS = bfs.resoudre(lvl, e);


    SolverAStar astar;
    Rapport rAStar = astar.resoudre(lvl, e);


    EXPECT_TRUE(rBFS.resolu);
    EXPECT_TRUE(rAStar.resolu);
    EXPECT_EQ(rBFS.nbActions, rAStar.nbActions) << "A* doit être optimal sur ce cas simple";
}


TEST(SolverAlgoTest, Greedy_ResolutionSimple) {
    Level lvl(4, 1);
    lvl.setGoal({3, 0}, true);
   
    Etat e;
    e.positionJoueur = {1, 0};
    e.positionCaisse.insert({2, 0});


    SolverGreedy solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_TRUE(r.resolu);
    EXPECT_GE(r.nbActions, 1);
}


TEST(SolverAlgoTest, DetectionEchec) {
    Level lvl(3, 3);
    lvl.setWall({0,0}, true); lvl.setWall({1,0}, true); lvl.setWall({2,0}, true);
    lvl.setWall({0,1}, true);                           lvl.setWall({2,1}, true);
    lvl.setWall({0,2}, true); lvl.setWall({1,2}, true); lvl.setWall({2,2}, true);
   
    lvl.setGoal({2, 2}, true);


    Etat e;
    e.positionJoueur = {1, 2};
    e.positionCaisse.insert({1, 1});


    SolverAStar solver;
    Rapport r = solver.resoudre(lvl, e);


    EXPECT_FALSE(r.resolu);
}




// tests JeuScene


TEST(JeuSceneTest, LancerSolverResetArretDemande) {
    system("mkdir -p Niveau");
    preparerFichier("./Niveau/99.txt", "#####\n#@$.#\n#####");


    sf::RenderWindow window(sf::VideoMode(800, 600), "Test Hidden", sf::Style::None);
    AffichageGraphique gfx;
    gfx.setWindow(&window);
   
    ChangementScene manager;


    JeuScene scene(99, manager, gfx, window);


    sokoban::Solver::arretDemande = true;
    EXPECT_TRUE(sokoban::Solver::arretDemande);


    sf::Event event;
    event.type = sf::Event::KeyPressed;
    event.key.code = sf::Keyboard::H;
    scene.gererEvenement(event);


    EXPECT_FALSE(sokoban::Solver::arretDemande) << "lancerSolver() doit remettre arretDemande à false !";
}


TEST(JeuSceneTest, ChargementNiveauInexistant) {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Test");
    AffichageGraphique gfx;
    ChangementScene manager;    
    ASSERT_NO_THROW({
        JeuScene scene(9999, manager, gfx, window);
    });  
}


//tests game
TEST(GameTest, InitialisationCorrecte) {
    Level lvl(10, 10);
    Etat e;
    e.positionJoueur = {1, 1};
    e.positionCaisse.insert({2, 2});


    Game game(lvl, e);


    EXPECT_EQ(game.getEtat().positionJoueur.x, 1);
    EXPECT_EQ(game.getEtat().positionJoueur.y, 1);
    EXPECT_EQ(game.getNbCoups(), 0);
    EXPECT_EQ(game.getNbAnnulations(), 0);
    EXPECT_FALSE(game.estGagne());
}


TEST(GameTest, DeplacementVersCaseVide) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Droite);


    EXPECT_TRUE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 3);
    EXPECT_EQ(game.getEtat().positionJoueur.y, 2);
    EXPECT_EQ(game.getNbCoups(), 1);
}


TEST(GameTest, CollisionMur) {
    Level lvl(5, 5);
    lvl.setWall({3, 2}, true);
    Etat e;
    e.positionJoueur = {2, 2};


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Droite);


    EXPECT_FALSE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);
    EXPECT_EQ(game.getNbCoups(), 0);
}


TEST(GameTest, CollisionBordureNiveau) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {0, 0};


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Haut);


    EXPECT_FALSE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.y, 0);
}


TEST(GameTest, PousserCaisseVersVide) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};
    e.positionCaisse.insert({3, 2});


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Droite);


    EXPECT_TRUE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 3);
   
    EXPECT_EQ(game.getEtat().positionCaisse.count({3, 2}), 0u);
    EXPECT_EQ(game.getEtat().positionCaisse.count({4, 2}), 1u);
    EXPECT_EQ(game.getNbCoups(), 1);
}


TEST(GameTest, PousserCaisseVersMur) {
    Level lvl(5, 5);
    lvl.setWall({4, 2}, true);
    Etat e;
    e.positionJoueur = {2, 2};
    e.positionCaisse.insert({3, 2});


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Droite);


    EXPECT_FALSE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);
    EXPECT_EQ(game.getEtat().positionCaisse.count({3, 2}), 1u);
}


TEST(GameTest, PousserCaisseVersAutreCaisse) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {1, 2};
    e.positionCaisse.insert({2, 2});
    e.positionCaisse.insert({3, 2});


    Game game(lvl, e);


    bool success = game.deplacerJoueur(Direction::Droite);


    EXPECT_FALSE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 1);
    EXPECT_EQ(game.getEtat().positionCaisse.count({2, 2}), 1u);
    EXPECT_EQ(game.getEtat().positionCaisse.count({3, 2}), 1u);
}


TEST(GameTest, DetectionVictoire) {
    Level lvl(5, 5);
    lvl.setGoal({3, 3}, true);


    Etat e;
    e.positionJoueur = {1, 1};
    e.positionCaisse.insert({3, 3});


    Game game(lvl, e);


    EXPECT_TRUE(game.estGagne());
}


TEST(GameTest, VictoireIncomplete) {
    Level lvl(5, 5);
    lvl.setGoal({3, 3}, true);
    lvl.setGoal({4, 4}, true);


    Etat e;
    e.positionJoueur = {1, 1};
    e.positionCaisse.insert({3, 3});
    e.positionCaisse.insert({2, 2});


    Game game(lvl, e);


    EXPECT_FALSE(game.estGagne());
}


TEST(GameTest, AnnulerDeplacementSimple) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};


    Game game(lvl, e);
    game.deplacerJoueur(Direction::Droite);
   
    EXPECT_EQ(game.getNbCoups(), 1);


    bool success = game.annuler();


    EXPECT_TRUE(success);
    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);
    EXPECT_EQ(game.getNbAnnulations(), 1);
}


TEST(GameTest, AnnulerPousseeCaisse) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};
    e.positionCaisse.insert({3, 2});


    Game game(lvl, e);
    game.deplacerJoueur(Direction::Droite);


    EXPECT_EQ(game.getEtat().positionCaisse.count({4, 2}), 1u);


    game.annuler();


    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);
    EXPECT_EQ(game.getEtat().positionCaisse.count({3, 2}), 1u);
    EXPECT_EQ(game.getEtat().positionCaisse.count({4, 2}), 0u);
}


TEST(GameTest, AnnulerVideImpossible) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};


    Game game(lvl, e);


    EXPECT_FALSE(game.annuler());
}


TEST(GameTest, ResetGame) {
    Level lvl(5, 5);
    Etat e;
    e.positionJoueur = {2, 2};


    Game game(lvl, e);
    game.deplacerJoueur(Direction::Droite);
    game.deplacerJoueur(Direction::Droite);


    EXPECT_EQ(game.getNbCoups(), 2);


    game.reset();


    EXPECT_EQ(game.getEtat().positionJoueur.x, 2);  
    EXPECT_EQ(game.getNbCoups(), 0);
    EXPECT_FALSE(game.annuler());
}


const std::string FILE_PROG_TEST = "test_progression.txt";
const std::string FILE_SCORE_TEST = "test_scores.txt";


void nettoyerFichiersTest() {
    std::remove(FILE_PROG_TEST.c_str());
    std::remove(FILE_SCORE_TEST.c_str());
}


//Tests progression


TEST(ProgressionTest, InitialisationParDefaut) {
    nettoyerFichiersTest();


    Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);
   
    EXPECT_GE(prog.chargerNiveauMax(), 0);
}


TEST(ProgressionTest, SauvegardeNiveau) {
    nettoyerFichiersTest();


    {
        Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);
        prog.sauvegarderProgression(5);
        EXPECT_GE(prog.chargerNiveauMax(), 5);
    }


    {
        Progression prog2(FILE_PROG_TEST, FILE_SCORE_TEST);
        EXPECT_GE(prog2.chargerNiveauMax(), 5);
    }
}


TEST(ProgressionTest, NePasRegresser) {
    nettoyerFichiersTest();


    Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);
   
    prog.sauvegarderProgression(10);
    EXPECT_EQ(prog.chargerNiveauMax(), 11);


    prog.sauvegarderProgression(2);


    EXPECT_EQ(prog.chargerNiveauMax(), 11);
}


TEST(ProgressionTest, NouveauScore) {
    nettoyerFichiersTest();


    Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);
   
    prog.sauvegarderSiMeilleur(1, 50, 120.0f);


    auto scores = prog.chargerTousLesScores();
    ASSERT_TRUE(scores.count(1) > 0);
    EXPECT_EQ(scores[1].coups, 50);
    EXPECT_FLOAT_EQ(scores[1].temps, 120.0f);
}


TEST(ProgressionTest, MeilleurScoreGagne) {
    nettoyerFichiersTest();
    Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);


    prog.sauvegarderSiMeilleur(1, 100, 60.0f);


    prog.sauvegarderSiMeilleur(1, 90, 50.0f);
    auto scores = prog.chargerTousLesScores();
    EXPECT_EQ(scores[1].coups, 90);
}


TEST(ProgressionTest, MauvaisScoreIgnore) {
    nettoyerFichiersTest();
    Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);


    prog.sauvegarderSiMeilleur(1, 50, 60.0f);


    prog.sauvegarderSiMeilleur(1, 80, 40.0f);


   auto scores = prog.chargerTousLesScores();
    EXPECT_EQ(scores[1].coups, 50);
}


TEST(ProgressionTest, PersistanceDesScores) {
    nettoyerFichiersTest();


    {
        Progression prog(FILE_PROG_TEST, FILE_SCORE_TEST);
        prog.sauvegarderSiMeilleur(3, 150, 300.5f);
    }


   {
        Progression prog2(FILE_PROG_TEST, FILE_SCORE_TEST);
        auto scores = prog2.chargerTousLesScores();
       
        ASSERT_TRUE(scores.count(3) > 0);
        EXPECT_EQ(scores[3].coups, 150);
        EXPECT_FLOAT_EQ(scores[3].temps, 300.5f);
    }
}


//tests inputGraphique
TEST(InputGraphiqueTest, TouchesDeplacement) {
    sokoban::InputGraphique input;
    sf::Event event;
    event.type = sf::Event::KeyPressed;


    event.key.code = sf::Keyboard::Z;
    auto res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Deplacement);
    EXPECT_EQ(res.direction, sokoban::Direction::Haut);


    event.key.code = sf::Keyboard::Down;
    res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Deplacement);
    EXPECT_EQ(res.direction, sokoban::Direction::Bas);


    event.key.code = sf::Keyboard::Q;
    res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Deplacement);
    EXPECT_EQ(res.direction, sokoban::Direction::Gauche);


    event.key.code = sf::Keyboard::D;
    res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Deplacement);
    EXPECT_EQ(res.direction, sokoban::Direction::Droite);
}


TEST(InputGraphiqueTest, ActionsSpeciales) {
    sokoban::InputGraphique input;
    sf::Event event;
    event.type = sf::Event::KeyPressed;


    event.key.code = sf::Keyboard::Escape;
    auto res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Quitter);


    event.key.code = sf::Keyboard::BackSpace;
    res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Annuler);
}


TEST(InputGraphiqueTest, ToucheInconnue) {
    sokoban::InputGraphique input;
    sf::Event event;
    event.type = sf::Event::KeyPressed;


    event.key.code = sf::Keyboard::M;
    auto res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Aucun);
}


TEST(InputGraphiqueTest, EvenementIgnore) {
    sokoban::InputGraphique input;
    sf::Event event;
   
    event.type = sf::Event::MouseMoved;
    auto res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Aucun);


    event.type = sf::Event::KeyReleased;
    event.key.code = sf::Keyboard::Z;
    res = input.lire(event);
    EXPECT_EQ(res.action, sokoban::Input::Action::Aucun);
}




//tests heuristics
// ==========================================


TEST(HeuristicsTest, CalculDistancesSimple) {
   
    Level lvl(3, 1);
    lvl.setGoal({2, 0}, true);


    auto dMap = Heuristics::precalculerDistances(lvl);


    EXPECT_EQ(dMap[0][2], 0);
    EXPECT_EQ(dMap[0][1], 1);
    EXPECT_EQ(dMap[0][0], 2);
}


TEST(HeuristicsTest, DistancesAvecMurs) {
    Level lvl(3, 1);
    lvl.setGoal({2, 0}, true);
    lvl.setWall({1, 0}, true);


    auto dMap = Heuristics::precalculerDistances(lvl);


    EXPECT_EQ(dMap[0][2], 0);  
    EXPECT_EQ(dMap[0][1], -1);
    EXPECT_EQ(dMap[0][0], -1);
}


TEST(HeuristicsTest, HeuristiqueManhattan) {
    Level lvl(3, 3);
    lvl.setGoal({2, 2}, true);
    auto dMap = Heuristics::precalculerDistances(lvl);


    Etat e;
    e.positionCaisse.insert({0, 2});


    int h = Heuristics::hManhattanWall(e, dMap);
    EXPECT_EQ(h, 2);
}


TEST(HeuristicsTest, HungarianSolver_Logique) {
   
    std::vector<std::vector<int>> couts = {
        {1, 100},
        {100, 1}
    };


    int res = Hungarian::solve(couts);
    EXPECT_EQ(res, 2);
}


TEST(HeuristicsTest, HungarianSolver_Croise) {
   
   
    std::vector<std::vector<int>> couts = {
        {10, 2},
        {3, 5}
    };


    int res = Hungarian::solve(couts);
    EXPECT_EQ(res, 5);
}


TEST(HeuristicsTest, ScoreHungarianIntegration) {
    Level lvl(3, 3);
    lvl.setGoal({0, 0}, true);
    lvl.setGoal({2, 0}, true);


    auto maps = Heuristics::precalculerDistancesVersButs(lvl);


    Etat e;
    e.positionCaisse.insert({0, 1});
    e.positionCaisse.insert({2, 1});


    int score = Heuristics::scoreHungarian(e, maps);
    EXPECT_EQ(score, 2);
}


TEST(HeuristicsTest, MatchingParfait_HopcroftKarp) {
    Level lvl(4, 1);
    lvl.setGoal({0, 0}, true);
    lvl.setGoal({3, 0}, true);
   
    auto maps = Heuristics::precalculerDistancesVersButs(lvl);


    Etat e;
    e.positionCaisse.insert({1, 0});
    e.positionCaisse.insert({2, 0});


    EXPECT_TRUE(Heuristics::hasPerfectGoalMatching(e, maps));
}


TEST(HeuristicsTest, MatchingImpossible) {
    Level lvl(5, 1);
    lvl.setGoal({0, 0}, true);
    lvl.setGoal({4, 0}, true);
    lvl.setWall({3, 0}, true);


    auto maps = Heuristics::precalculerDistancesVersButs(lvl);


    Etat e;
    e.positionCaisse.insert({1, 0});
    e.positionCaisse.insert({2, 0});


    EXPECT_FALSE(Heuristics::hasPerfectGoalMatching(e, maps));
}



int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
