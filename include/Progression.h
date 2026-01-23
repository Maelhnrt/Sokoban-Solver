#ifndef SOKOBAN_PROGRESSION_H
#define SOKOBAN_PROGRESSION_H

#include <string>
#include <map>
#include <vector>

namespace sokoban {
/**
 * @struct MeilleurScore
 * 
 * @param coup nombre de coup 
 * @param temps temps de résolution du niveau
 */
struct MeilleurScore {
    int coups;
    float temps;
};
/**
 * @class Progression
 * 
 * @brief Enregistre les meilleurs score et la progression du joueur
 * et permet de remettre a zéro ceux-ci
 */
class Progression {
    private:
        std::string nomFichierSauvegarde;
        std::string nomFichierScores;

    public:
        Progression(const std::string& fichier = "progression.txt",const std::string& fScores = "scores.txt");

        /**
         * @brief Lit le fichier pour savoir quel est le dernier niveau débloqué
         * @return L'indice du niveau
         */
        int chargerNiveauMax() const;

        /**
         * @brief Met à jour le fichier si le niveau réussi est le plus haut atteint
         * 
         * @param niveauReussi L'indice du niveau que l'on vient de gagner
         * @param estBonus vrai si le niveau est bonus faux sinon
         */
        void sauvegarderProgression(int niveauReussi, bool estBonus);
        /**
         * @brief sauvegarde le score si celui-ci est meilleur que le precedant enregistré
         * Si le niveau est bonus le score est ignoré
         * 
         * @param niveau niveau reussi
         * @param coups nombre de coups du joueur
         * @param temps temps que le joueur a mis a finir le niveau
         * @param estBonus vrai si le niveau est bonus faux sinon
         */
        void sauvegarderSiMeilleur(int niveau, int coups, float temps, bool estBonus);
        /**
         * @brief Charge tous les meilleurs scores enregistrés du joueurs
         * 
         * @return Retourne une map associant le niveau a un score
         */
        std::map<int, MeilleurScore> chargerTousLesScores() const;

        /**
         * @brief remet la progression des niveaux a 0
         */
        void resetNiveaux();

        /**
         * @brief effacer tous les Scores du joueur
         */
        void resetScores();



    };

} 

#endif