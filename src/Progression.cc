#include "../include/Progression.h"
#include <fstream> 

namespace sokoban {

    Progression::Progression(const std::string& fichier) 
        : nomFichierSauvegarde(fichier) {}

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
    void Progression::sauvegarderProgression(int niveauReussi) {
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
     * Réinitialise la progression 
    */
    void Progression::reset() {
    std::ofstream fichier(nomFichierSauvegarde);
    if (fichier.is_open()) {
        fichier << 0; 
        fichier.close();
    }
}

} 