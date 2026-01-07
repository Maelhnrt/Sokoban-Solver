#ifndef SOKOBAN_PROGRESSION_H
#define SOKOBAN_PROGRESSION_H

#include <string>

namespace sokoban {

class Progression {
private:
    std::string nomFichierSauvegarde;

public:
    Progression(const std::string& fichier = "sauvegarde.txt");

    /**
     * Lit le fichier pour savoir quel est le dernier niveau débloqué
     * @return L'indice du niveau
     */
    int chargerNiveauMax() const;

    /**
     * Met à jour le fichier si le niveau réussi est le plus haut atteint
     * @param niveauReussi L'indice du niveau que l'on vient de gagner
     */
    void sauvegarderProgression(int niveauReussi);

    /**
     * effacer toute la progression pour re-verrouiller tous les niveaux (sauf le 00)
     */
    void reset();
};

} 

#endif