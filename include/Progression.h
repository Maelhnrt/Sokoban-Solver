#ifndef SOKOBAN_PROGRESSION_H
#define SOKOBAN_PROGRESSION_H

#include <string>
#include <map>
#include <vector>

namespace sokoban {

struct MeilleurScore {
    int coups;
    float temps;
};
class Progression {
private:
    std::string nomFichierSauvegarde;
    std::string nomFichierScores;

public:
    Progression(const std::string& fichier = "progression.txt",const std::string& fScores = "scores.txt");

    /**
     * Lit le fichier pour savoir quel est le dernier niveau débloqué
     * @return L'indice du niveau
     */
    int chargerNiveauMax() const;

    /**
     * Met à jour le fichier si le niveau réussi est le plus haut atteint
     * @param niveauReussi L'indice du niveau que l'on vient de gagner
     */
    void sauvegarderProgression(int niveauReussi, bool estBonus);

    void sauvegarderSiMeilleur(int niveau, int coups, float temps, bool estBonus);
    std::map<int, MeilleurScore> chargerTousLesScores() const;

    /**
     * effacer la progression Niveaux 
     */
    void resetNiveaux();

     /**
     * effacer la progression Scores 
     */
    void resetScores();



};

} 

#endif