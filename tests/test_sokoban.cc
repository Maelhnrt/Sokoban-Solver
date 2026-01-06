#include <gtest/gtest.h>
#include "Position.h"
#include "Etat.h"
#include "Level.h"
#include "ChargeurNiveau.h"
#include "Joueur.h"
#include "Caisse.h"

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

TEST(ClassesTest, VerificationJoueurEtCaisse) {
    Position departJ{1, 1};
    Joueur j(departJ);
    EXPECT_TRUE(j.getPosition() == departJ); // Vérifie la position initiale

    Position arriveeJ{2, 2};
    j.setPosition(arriveeJ);
    EXPECT_TRUE(j.getPosition() == arriveeJ); // Vérifie le setter
    
    j.setPseudo("Mael");
    EXPECT_EQ(j.getPseudo(), "Mael"); // Vérifie le pseudo

    Position departC{5, 5};
    Caisse c(departC);
    EXPECT_TRUE(c.getPosition() == departC);

    Position arriveeC{5, 6};
    c.setPosition(arriveeC);
    EXPECT_TRUE(c.getPosition() == arriveeC); // Vérifie le setter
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
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}