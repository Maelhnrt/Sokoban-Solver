#ifndef SOKOBAN_CHARGEURNIVEAU_H
#define SOKOBAN_CHARGEURNIVEAU_H

#include <vector>
#include <string>

namespace sokoban {

/**
 * Lecture d'un fichier de niveau Sokoban
 *
 * Cette classe permet de lire un fichier texte et retourne
 * ses lignes telles quelles
 */ 
class chargeurNiveau {
public:
    /**
     * Charge un fichier texte et retourne son contenu ligne par ligne
     *
     * @param chemin Chemin du fichier à lire
     * @return les lignes du fichier dans l'ordre
     *
     * @throws std::runtime_error si le fichier ne peut pas être ouvert
     */
    static std::vector<std::string> charger(const std::string& chemin);
};

} // namespace sokoban

#endif // SOKOBAN_CHARGEURNIVEAU_H