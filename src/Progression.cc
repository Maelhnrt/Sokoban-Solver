#include "../include/Progression.h"
#include <fstream>
#include <sstream> 

namespace sokoban {

    Progression::Progression(const std::string& fProg, const std::string& fScores) 
        : nomFichierSauvegarde(fProg), nomFichierScores(fScores) {}

    /**
     * Si le fichier n'existe pas encore, seul le niveau 0 est débloqué
     */
    int Progression::chargerNiveauMax() const {
        std::ifstream fichier(nomFichierSauvegarde);
        int niveauMax = 0;

        if (fichier.is_open()) {
            fichier >> niveauMax;
            fichier.close();
        }
        
        return niveauMax;
    }

    /**
     * Enregistre la progression
     */
    void Progression::sauvegarderProgression(int niveauReussi, bool estBonus) {
        if(estBonus){
            return;
        }
        int actuelMax = chargerNiveauMax();
        // On ne sauvegarde que si le lvl est plus grand que le lvl max déjà débloqué
        if (niveauReussi + 1 > actuelMax) {
            std::ofstream fichier(nomFichierSauvegarde);
            if (fichier.is_open()) {
                fichier << (niveauReussi + 1);
                fichier.close();
            }
        }
    }

    /**
     * sauvegarde le score si il a moins de coup Ou si il a autant de coups mais plus rapide.
     *  Le nb de coup est prioritaire
     */
    void Progression::sauvegarderSiMeilleur(int niveau, int coups, float temps, bool estBonus) {
        if(estBonus){
            return;
        }
        auto scores = chargerTousLesScores();
        bool recordBattu = false;

        // On vérifie si un score existe déjà pour ce niveau
        if (scores.find(niveau) == scores.end()) {
            recordBattu = true; 
        } else {
            // On bat le record si on fait moins de coups, 
            // ou autant de coups mais en moins de temps
            if (coups < scores[niveau].coups) {
                recordBattu = true;
            } else if (coups == scores[niveau].coups && temps < scores[niveau].temps) {
                recordBattu = true;
            }
        }

        if (recordBattu) {
            scores[niveau] = {coups, temps};
            // On réécrit tout le fichier
            std::ofstream fichier(nomFichierScores);
            for (auto const& [lvl, sc] : scores) {
                fichier << lvl << " " << sc.coups << " " << sc.temps << "\n";
            }
        }
    }

    std::map<int, MeilleurScore> Progression::chargerTousLesScores() const {
        std::map<int, MeilleurScore> scores;
        std::ifstream fichier(nomFichierScores);
        int lvl, c;
        float t;
        while (fichier >> lvl >> c >> t) {
            scores[lvl] = {c, t};
        }
        return scores;
    }

    /**
     * Effacer la progression des niveaux (retour au niveau 0)
     */
   void Progression::resetNiveaux() {
        std::ofstream f(nomFichierSauvegarde);
        if (f.is_open()) {
            f << 0;
            f.close();
        }
    }

    /**
     * Effacer les scores : plus aucun score
     */
    void Progression::resetScores() {
        std::ofstream f(nomFichierScores, std::ios::trunc);
    }


}

