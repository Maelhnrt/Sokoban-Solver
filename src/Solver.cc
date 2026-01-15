#include "../include/Solver.h"
#include "../include/Zobrist.h"
#include "../include/Heuristics.h"
#include "../include/Deadlock.h"
#include <queue>
#include <list>
#include <set>
#include <vector>
#include <map>
#include <cmath>
#include <chrono>
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <deque>
#include <memory>
#include <algorithm>

namespace sokoban {

    // =======================================================
    //            SIMULATION MOUVEMENT AVEC GLISSADE
    // =======================================================
    MoveResult Solver::simulerMouvement(const Level& niveau, const Etat& courant, Direction dir) {
        int dx = 0, dy = 0;
        switch (dir) {
            case Direction::Haut: dy = -1; break;
            case Direction::Bas: dy = 1; break;
            case Direction::Gauche: dx = -1; break;
            case Direction::Droite: dx = 1; break;
        }

        Etat etat = courant;
        int coutTotal = 0;
        bool mouvementFait = false;
        bool aPousse = false;

        while (true) {
            Position posJoueur = etat.positionJoueur;
            Position nextPos = {posJoueur.x + dx, posJoueur.y + dy};

            if (!niveau.inBounds(nextPos) || niveau.isWall(nextPos)) {
                return {mouvementFait, etat, aPousse, coutTotal};
            }

            if (etat.positionCaisse.count(nextPos) > 0) {
                Position behindBox = {nextPos.x + dx, nextPos.y + dy};

                if (!niveau.inBounds(behindBox) || niveau.isWall(behindBox) || etat.positionCaisse.count(behindBox) > 0) {
                    return {mouvementFait, etat, false, coutTotal};
                }

                etat.positionCaisse.erase(nextPos);
                etat.positionCaisse.insert(behindBox);
                etat.positionJoueur = nextPos;

                return {true, etat, true, coutTotal + 1};
            }

            etat.positionJoueur = nextPos;
            coutTotal++;
            mouvementFait = true;

            if (niveau.isGoal(nextPos)) break;

            Position perp1 = {nextPos.x, nextPos.y};
            Position perp2 = {nextPos.x, nextPos.y};

            bool choix1 = niveau.inBounds(perp1) && !niveau.isWall(perp1);
            bool choix2 = niveau.inBounds(perp2) && !niveau.isWall(perp2);

            if (choix1 || choix2) break;
        }

        return {true, etat, false, coutTotal};
    }

    // =====================================================
    //                  OUTILS SPECIFIQUES A*
    // =====================================================

    struct NodeAStar {
        Etat etatReel;
        size_t hashCanonique;
        int cout_g; int cout_h; int cout_f;
        std::shared_ptr<NodeAStar> parent;
        std::vector<Direction> sequenceActions;
    };

    struct CompareNodeAStar {
        bool operator()(const std::shared_ptr<NodeAStar>& a, const std::shared_ptr<NodeAStar>& b) const {
            return a->cout_f > b->cout_f;
        }
    };


    static Position getCanonicalPos(const Level& niveau, const Etat& e) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<bool> visited(w * h, false);
        std::queue<Position> q;
        
        q.push(e.positionJoueur);
        visited[e.positionJoueur.y * w + e.positionJoueur.x] = true;
        Position minPos = e.positionJoueur;
        int dx[] = {0, 0, -1, 1}; int dy[] = {-1, 1, 0, 0};

        while(!q.empty()) {
            Position curr = q.front(); q.pop();
            if (curr.y < minPos.y || (curr.y == minPos.y && curr.x < minPos.x)) minPos = curr;
            for (int i = 0; i < 4; ++i) {
                Position next = {curr.x + dx[i], curr.y + dy[i]};
                if (niveau.inBounds(next) && !niveau.isWall(next)) {
                    if (e.positionCaisse.find(next) == e.positionCaisse.end()) {
                        int idx = next.y * w + next.x;
                        if (!visited[idx]) {
                            visited[idx] = true;
                            q.push(next);
                        }
                    }
                }
            }
        }
        return minPos;
    }

    static WalkResult trouverCheminMarche(const Level& niveau, const Etat& e, Position target) {
        if (e.positionJoueur.x == target.x && e.positionJoueur.y == target.y) return {true, {}};
        
        static std::vector<int> parent;
        static std::vector<Direction> action;
        static std::vector<int> visitedToken; 
        static int token = 0;
        int size = niveau.getWidth() * niveau.getHeight();
        if (parent.size() != (size_t)size) { parent.resize(size); action.resize(size); visitedToken.assign(size, 0); }
        token++; 

        std::queue<Position> q; q.push(e.positionJoueur);
        visitedToken[e.positionJoueur.y * niveau.getWidth() + e.positionJoueur.x] = token;
        int dx[] = {0, 0, -1, 1}; int dy[] = {-1, 1, 0, 0};
        Direction dirs[] = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
        int w = niveau.getWidth();

        bool found = false;
        while(!q.empty()) {
            Position curr = q.front(); q.pop();
            if (curr.x == target.x && curr.y == target.y) { found = true; break; }
            for(int i=0; i<4; ++i) {
                Position next = {curr.x + dx[i], curr.y + dy[i]};
                if (niveau.inBounds(next) && !niveau.isWall(next)) {
                    if (e.positionCaisse.find(next) == e.positionCaisse.end()) {
                        int idx = next.y * w + next.x;
                        if (visitedToken[idx] != token) {
                            visitedToken[idx] = token; parent[idx] = curr.y * w + curr.x;
                            action[idx] = dirs[i]; q.push(next);
                        }
                    }
                }
            }
        }
        if (!found) return {false, {}};
        std::vector<Direction> path;
        int currIdx = target.y * w + target.x;
        int startIdx = e.positionJoueur.y * w + e.positionJoueur.x;
        while (currIdx != startIdx) { path.push_back(action[currIdx]); currIdx = parent[currIdx]; }
        std::reverse(path.begin(), path.end());
        return {true, path};
    }

    static std::vector<Position>& getReachablePositions(const Level& niveau, const Etat& e) {
        static std::vector<Position> reach;
        static std::vector<int> visitedToken;
        static int token = 0;
        int size = niveau.getWidth() * niveau.getHeight();
        if (visitedToken.size() != (size_t)size) visitedToken.assign(size, 0);
        token++;
        reach.clear(); 
        
        std::queue<Position> q; q.push(e.positionJoueur);
        visitedToken[e.positionJoueur.y * niveau.getWidth() + e.positionJoueur.x] = token;
        reach.push_back(e.positionJoueur);
        int dx[] = {0, 0, -1, 1}; int dy[] = {-1, 1, 0, 0};
        int w = niveau.getWidth();

        while(!q.empty()) {
            Position curr = q.front(); q.pop();
            for(int i=0; i<4; ++i) {
                Position next = {curr.x + dx[i], curr.y + dy[i]};
                if (niveau.inBounds(next) && !niveau.isWall(next)) {
                    if (e.positionCaisse.find(next) == e.positionCaisse.end()) {
                        int idx = next.y * w + next.x;
                        if (visitedToken[idx] != token) {
                            visitedToken[idx] = token; reach.push_back(next); q.push(next);
                        }
                    }
                }
            }
        }
        return reach;
    }

    // =========================================================
    //                  SOLVER A* ADAPTATIF
    // =========================================================

    Rapport SolverAStar::resoudre(const Level& niveau, const Etat& etatInitial) {
        auto tStart = std::chrono::high_resolution_clock::now();

        {// On verrouille l'accès : Si un autre (ex: BFS) utilise déjà zobristMutex,
            //mis en pause ici jusqu'à ce que ce soit libre.
            std::lock_guard<std::mutex> lock(zobristMutex);
            g_zobrist.init(niveau.getWidth(), niveau.getHeight());
        }
        auto isSafeGrid = Deadlock::construireSafeMap(niveau);
        int w = niveau.getWidth();

        // Vérification immédiate : si une caisse commence dans une zone morte, c'est perdu d'avance
        for(const auto& c : etatInitial.positionCaisse) {
            if (!isSafeGrid[c.y * w + c.x]) {
                 return {"A* (Deadlock Init)", false, 0, 0, 0, {}};
            }
        }

        /**
            * On commence par créer nos structures pour stocker les structures node
            * et les etats au fur et à mesure qu'on avance
            */
        DistanceMap dMap = Heuristics::precalculerDistances(niveau);
        std::priority_queue<NodePtr, std::vector<NodePtr>, CompareNodePtr> openSet;
        std::unordered_set<Etat, EtatHash> closedSet;

        const int POIDS_G = 1;
        const int POIDS_H = 5;

        // creation racine
        NodePtr n = std::make_shared<Node>();
        n->etat = etatInitial;
        n->cout_g = 0;
        n->cout_h = Heuristics::hManhattanWall(etatInitial, dMap);
        n->cout_f = (n->cout_g * POIDS_G) + (n->cout_h * POIDS_H);
        n->parent = nullptr;
        n->sequenceActions = {};

        openSet.push(n);
        closedSet.insert(etatInitial);

        int explored = 0;
        int maxNodes = 5000000;

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};
        Direction dirs[] = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        while(!openSet.empty()) {
            NodePtr current = openSet.top();
            openSet.pop();

            explored++;
            if (explored > maxNodes){
                return {"A*", false, 0, explored, 0.0, {}};
            } 

            // Victoire ?
            bool win = true;
            for(auto c : current->etat.positionCaisse) if (!niveau.isGoal(c)) win = false;

            if (win) {
                // RECONSTRUCTION DU CHEMIN OPTIMISEE
                std::vector<Direction> cheminFinal;
                // On remonte l'arbre des parents
                std::vector<std::vector<Direction>> segments;
                NodePtr temp = current;
                while (temp->parent != nullptr) {
                    segments.push_back(temp->sequenceActions);
                    temp = temp->parent;
                }
                // On remet dans l'ordre (du début à la fin)
                for (int i = segments.size() - 1; i >= 0; --i) {
                    cheminFinal.insert(cheminFinal.end(), segments[i].begin(), segments[i].end());
                }

                auto tEnd = std::chrono::high_resolution_clock::now();
                return {"A*", true, (int)cheminFinal.size(), explored, std::chrono::duration<double>(tEnd-tStart).count(), cheminFinal};
            }

            // --- STRATEGIE POUSSEUR ---

            auto accessible = getReachablePositions(niveau, current->etat);
            int w = niveau.getWidth();
            std::vector<bool> isAccessible(w * niveau.getHeight(), false);
            for (auto p : accessible) isAccessible[p.y * w + p.x] = true;

            for (const auto& box : current->etat.positionCaisse) {
                for (int i = 0; i < 4; ++i) {
                    Position caseJoueurNecessaire = {box.x - dx[i], box.y - dy[i]};
                    Position caseCaisseFuture = {box.x + dx[i], box.y + dy[i]};

                    if (!niveau.inBounds(caseCaisseFuture) || niveau.isWall(caseCaisseFuture)) continue;
                    if (current->etat.positionCaisse.count(caseCaisseFuture)) continue;

                    if (!niveau.inBounds(caseJoueurNecessaire)) continue;
                    if (!isAccessible[caseJoueurNecessaire.y * w + caseJoueurNecessaire.x]) continue;
                    if (!isSafeGrid[caseCaisseFuture.y * w + caseCaisseFuture.x]) continue;


                    Etat nouvelEtat = current->etat;
                    nouvelEtat.positionCaisse.erase(box);
                    nouvelEtat.positionCaisse.insert(caseCaisseFuture);
                    nouvelEtat.positionJoueur = box; 

                    if (Deadlock::estBloque(niveau, nouvelEtat)) continue;

                    if (closedSet.find(nouvelEtat) == closedSet.end()) {
                        closedSet.insert(nouvelEtat);

                        // Calcul du chemin de marche
                        WalkResult marche = trouverCheminMarche(niveau, current->etat, caseJoueurNecessaire);
                        
                        NodePtr neighbor = std::make_shared<Node>();
                        neighbor->etat = nouvelEtat;
                        
                        // CALCUL DU COUT EXACT : (Nb Pas de Marche * Cout) + (1 Poussée * Cout)
                        int coutMarche = marche.chemin.size();
                        neighbor->cout_g = current->cout_g + coutMarche + 1;

                        neighbor->cout_h = Heuristics::hManhattanWall(nouvelEtat, dMap);
                        neighbor->cout_f = (neighbor->cout_g * POIDS_G) + (neighbor->cout_h * POIDS_H);
                        
                        // LIEN PARENT (Optimisation mémoire)
                        neighbor->parent = current;
                        
                        // On stocke la séquence locale pour ce nœud uniquement
                        neighbor->sequenceActions = marche.chemin;
                        neighbor->sequenceActions.push_back(dirs[i]); // + le coup de poussée

                        openSet.push(neighbor);
                    }
                }
            }
        }
        return {"A* (No Solution)", false, 0, explored, 0.0, {}};
    }


    // ========================================================
    //                      STRUCTURES
    // ========================================================

    using NodePtr = std::shared_ptr<Node>;

        /** 
         * Parcorus en Largeur, Fonctionnement : 
         * 1.exploration : Utilise une file pour explorer les configs niveau par niveau
         * 2. mémoire : Utilise un set pour stocker les états déja vus 
         * + Vérifie les blocages avant d'ajouter un état pour optimiser
        */
    Rapport SolverBFS::resoudre(const Level& niveau, const Etat& etatInitial)  {
        auto debut = std::chrono::steady_clock::now();
        Rapport r;
        r.nomAlgo = "BFS";
        r.resolu = false;
        r.noeudsExplores = 0;

        int maxNodes = 500000;

        // Map des deadlocks statiques : calcule une seule fois au début 
        auto deadlockMap = Deadlock::construireDeadlockMap(niveau);

        // structures de recherche
        std::queue<Node> file;
        std::set<Etat> visites;

        Node racine;
        racine.etat = etatInitial;
        racine.cout_g = 0;
        file.push(racine);
        visites.insert(etatInitial);

        std::vector<Direction> directions = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        // pour vérifier la victoire rapidement
        auto estGagne = [&](const Etat& e) {
            for (const auto& box : e.positionCaisse) {
                if (!niveau.isGoal(box)) return false;
            }
            return true;
        };

        auto estBloqueCarreSeulement = [&](const Etat& e) {
            for (const auto& c : e.positionCaisse) {
                int x = c.x;
                int y = c.y;
                
                Position p0 = {x, y};        
                Position p1 = {x + 1, y};    
                Position p2 = {x, y + 1};     
                Position p3 = {x + 1, y + 1}; 

                auto estOccup = [&](const Position& p) {
                    return niveau.isWall(p) || e.positionCaisse.count(p);
                };

                // Si carré détecté
                if (estOccup(p1) && estOccup(p2) && estOccup(p3)) {
                    auto estCaisseMalPlacee = [&](const Position& p) {
                        if (niveau.isWall(p)) return false;
                        if (!niveau.isGoal(p)) return true; // Caisse pas sur objectif
                        return false; 
                    };

                    if (estCaisseMalPlacee(p0) || estCaisseMalPlacee(p1) || 
                        estCaisseMalPlacee(p2) || estCaisseMalPlacee(p3)) {
                        return true; // Deadlock Carré confirmé
                    }
                }
            }
            return false;
        };

        // Vérification directe du cas initial
        if (estGagne(etatInitial)) {
            r.resolu = true; 
            return r;
        }
        // Boucle principale BFS
        while (!file.empty()) {
            if (r.noeudsExplores > maxNodes) break; 

            Node actuel = file.front();
            file.pop();
            r.noeudsExplores++;

            // Exploration des voisins
            for (Direction d : directions) {
                MoveResult res = simulerMouvement(niveau, actuel.etat, d);

                if (res.valide) {
                    if (visites.find(res.nouvelEtat) == visites.end()) {
                        
                        //Vérification rapide des Deadlocks Statiques
                        bool dead = false;
                        for (const auto& c : res.nouvelEtat.positionCaisse) {
                            if (deadlockMap[c.y][c.x]) {
                                dead = true;
                                break;
                            }
                        }
                        if (dead) continue; 


                        if (estBloqueCarreSeulement(res.nouvelEtat)) continue;
                        
                        if (estGagne(res.nouvelEtat)) {
                            auto fin = std::chrono::steady_clock::now();
                            r.resolu = true;
                            r.chemin = actuel.chemin;
                            r.chemin.push_back(d); 
                            r.nbActions = r.chemin.size();
                            r.tempsExecution = std::chrono::duration<double>(fin - debut).count();
                            return r;
                        }

                        visites.insert(res.nouvelEtat);

                        Node prochain;
                        prochain.etat = res.nouvelEtat;
                        prochain.chemin = actuel.chemin;
                        prochain.chemin.push_back(d);
                        
                        file.push(prochain);
                    }
                }
            }
        }

        auto fin = std::chrono::steady_clock::now();
        r.tempsExecution = std::chrono::duration<double>(fin - debut).count();
        return r;
    }

            /**
             * Principe : 
             *  On part du point d'origine S du joueur
             *  On prend le premier voisin on effectue un parcours en profondeur depuis ce voisin
             *  Si on est coincé on retourne en arrière de 1 et on teste les possibilités encore non explorés
             * 
             * Besoins : 
             *  Stockage du chemin courant
             *  Stockage des noeuds déjà explorés (configuration position du joueur + caisse)
             * 
             * Optimisations possibles :
             *  Limite croissante :
             *      Au lieu d'effectuer un parcours en profondeur complet jusqu'à echec
             *      On fixe une limite 1 au depart puis on l'augmente dès qu'on a tout tester jusqu'à trouver la solution
             *      Cela permet de trouver la solution plus optimale
             * 
             *  Heuristique :
             *      Au lieu de prendre le premier voisin qui viens 
             *      On calcul pour chaque nouvelle configuration possible son score (heuristique)
             *      On trie par ordre decroissant de score les configurations et on prend la première
             * 
             *  DeadLock : 
             *      Eviter les configurations ou les caisses sont coincées
             * 
             */
            Rapport SolverBackTracking::resoudre(const Level& niveau, const Etat& etatInitial) {
                auto tStart = std::chrono::high_resolution_clock::now();
                {
                    std::lock_guard<std::mutex> lock(zobristMutex);
                    g_zobrist.init(niveau.getWidth(), niveau.getHeight());
                }
                /**
                 * On initalise les variable pour la fonction recurssive
                 */
                std::unordered_set<Etat,EtatHash> etatVisite;
                std::vector<Direction> cheminCurr;
                cheminCurr.reserve(2000);
                DistanceMap dMap = Heuristics::precalculerDistances(niveau);
                Rapport res;
                res.nomAlgo = "BT";
                res.noeudsExplores = 0;
                etatVisite.insert(etatInitial);
                /**
                 * Cas où l'algo trouve une solution
                 */
                if(backTrackRec(niveau, etatInitial, etatVisite, cheminCurr, res.noeudsExplores, dMap)){
                    res.resolu = true;
                    res.nbActions = cheminCurr.size();

                    for(const auto& dir : cheminCurr){
                        res.chemin.push_back(dir);
                    }
                }
                /**
                 * Cas où l'algo echoue a trouver une solution (trop de temps ou pas de solution)
                 */
                else {
                    res.resolu = false;
                    res.noeudsExplores = 0;
                    res.chemin = {};
                }
                /**
                * Arrêt du chrono Récuperation du temps d'execution
                */
                auto tEnd = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> diff = tEnd - tStart;
                res.tempsExecution = diff.count();
                return res;
            }
            /**
             * Appel recurssif de backTracking
             */
            bool SolverBackTracking::backTrackRec(const Level& niveau, const Etat& etatCurr, 
                std::unordered_set<Etat, EtatHash> &etatVisite, 
                std::vector<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap){
                noeudExplore++;
                /**
                 * Noeud Maximale que l'algo parcours avant d'abandonner
                 */
                if(noeudExplore > 1000000){
                    return false;
                }
                /**
                 * Condition de fin de la récursion
                 *  Si l'état courant est l'objectif on retourne vrai
                 */
                int h = Heuristics::hManhattanWall(etatCurr, dMap);
                if(h == 0){
                    return true;
                }
                /**
                 * On initialise un tableau pour stocker les 4 voisins de la position courante
                 */
                std::array<Candidat, 4> confSuivant;
                int nbCandidat = 0;
                static const Direction dir[] = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
                /**
                 * Pour toutes les directions on regarde la prochaine configuration du plateau
                 */
                for(const auto& i : dir){
                    MoveResult currMove = simulerMouvement(niveau, etatCurr, i);
                    /**
                     * On insert seulement si : 
                     *  le coup est valide
                     *  la configuration n'a pas déjà été exploré
                     *  la configuration n'est pas bloquante
                     */
                    if(!currMove.valide){
                        continue;
                    }
                    if(etatVisite.find(currMove.nouvelEtat) != etatVisite.end()){
                        continue;
                    }
                    if(currMove.aPousse){
                        if(Deadlock::estBloque(niveau, currMove.nouvelEtat)){
                            continue;
                        }
                        confSuivant[nbCandidat].heuristique = Heuristics::hManhattanWall(currMove.nouvelEtat, dMap);
                    }else{
                        confSuivant[nbCandidat].heuristique = h;
                    }
                    confSuivant[nbCandidat].etat = std::move(currMove.nouvelEtat);
                    confSuivant[nbCandidat].dir = i;
                    confSuivant[nbCandidat].aPousse = currMove.aPousse;
                    nbCandidat++;
                }
                /**
                 * On trie nos candidats par heuristique 
                 * Si les heuristiques sont egales on privilegie les candidats qui pousse une caisse
                 */
                std::sort(confSuivant.begin(), confSuivant.begin() + nbCandidat);
                /**
                 * Pour chaque candidat on effectue un parcours en profondeur
                 */
                for(int k = 0; k < nbCandidat; k++){
                    auto& cand = confSuivant[k];
                    if(etatVisite.find(cand.etat) != etatVisite.end()){
                        continue;
                    }

                    etatVisite.insert(cand.etat);
                    cheminCurr.push_back(cand.dir);
                    
                    if(backTrackRec(niveau, cand.etat, etatVisite, cheminCurr, noeudExplore, dMap)){
                        return true;
                    }
                    
                    cheminCurr.pop_back();
                }
                return false;
            }

            /*------------------------------------------------------------------------------*/
            /*-------------------------------------IDA--------------------------------------*/
            /*------------------------------------------------------------------------------*/


            /**
             * Principe : 
             *  Il va chercher la solution optimale au plateau :
             *  on fixe une limite de profondeur pour le DFS
             *  On appelle recursivement le parcours en profondeur avec la limite
             *  Si la branche a une heuristique superieur à la limite on l'abandonne et on retourne false
             */
             Rapport SolverIDAStar::resoudre(const Level& niveau, const Etat& etatInitial){
                auto tStart = std::chrono::high_resolution_clock::now();
                {
                    std::lock_guard<std::mutex> lock(zobristMutex);
                    g_zobrist.init(niveau.getWidth(), niveau.getHeight());
                }
                /**
                 * On initalise les variable pour la fonction recurssive
                 */
                DistanceMap dMap = Heuristics::precalculerDistances(niveau);
                Rapport res;
                res.nomAlgo = "IDA*";  
                res.noeudsExplores = 0;
                std::unordered_map <Etat, int, EtatHash> etatVisite;
                std::vector<Direction> cheminCurr;
                cheminCurr.reserve(2000);
                int limite = Heuristics::hManhattanWallPlayer(etatInitial, dMap);
                /**
                 * Boucle limite croissante
                 */
                while(limite < 200){
                    etatVisite.clear();
                    cheminCurr.clear();
                    /**
                     * Cas où l'algo réussis
                     */
                    int resultat = idaStarRec(niveau, etatInitial, etatVisite, cheminCurr, res.noeudsExplores, dMap, 0, limite);
                    if(resultat == -1){
                        res.resolu = true;
                        res.nbActions = cheminCurr.size();
                        for(const auto& dir : cheminCurr){
                            res.chemin.push_back(dir);
                        }
                        auto tEnd = std::chrono::high_resolution_clock::now();
                        std::chrono::duration<double> diff = tEnd - tStart;
                        res.tempsExecution = diff.count();
                        return res;
                    }
                    if(resultat == INT16_MAX){
                        break;
                    }
                    limite = resultat;
                }
                /**
                 * Cas où l'algo échoue
                 */
                res.resolu = false;
                res.noeudsExplores = 0;
                res.chemin = {};
                /**
                * Arrêt du chrono Récuperation du temps d'execution
                */
                auto tEnd = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> diff = tEnd - tStart;
                res.tempsExecution = diff.count();

                return res;
            }
            /**
             * Appel recurssif du IDAStars
             */
            int SolverIDAStar::idaStarRec(const Level& niveau, const Etat& etatCurr, 
                std::unordered_map<Etat, int, EtatHash> &etatVisite, 
                std::vector<Direction> &cheminCurr, 
                int& noeudExplore, const DistanceMap& dMap,int profondeurCurr, int limite){

                noeudExplore++;
                int h = Heuristics::hManhattanWallPlayer(etatCurr, dMap);
                int f = profondeurCurr + h;
                /**
                 * Condition de fin de la récursion
                 *  Si l'état courant est l'objectif on retourne vrai
                 */
                if(h == 0){
                    return -1;
                }
                /**
                 * Si l'heuristique est superieur à la limit --> Branche inutile
                 */
                if(profondeurCurr + h > limite){
                    return f;
                }
                /**
                 * Si on est déjà passé par cet état dans un chemin plus court ou egal --> Branche inutile
                 */
                if (etatVisite.find(etatCurr) != etatVisite.end()) {
                    
                    if (etatVisite[etatCurr] <= profondeurCurr) {
                        return INT16_MAX;
                    }
                }
                /**
                 * Limite du nombre de noeuds exploré --> Pas de solution trouvée
                 */
                if(noeudExplore > 15000000){
                    return INT16_MAX;
                }

                etatVisite[etatCurr] = profondeurCurr;
                /**
                 * On initialise un tableau pour stocker les 4 voisin de l'état courant
                 */
                std::array<Candidat, 4> confSuivant;
                std::vector<Direction> dir = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
                int nbCandidat = 0;
                /**
                 * Pour toutes les directions on regarde la prochaine configuration du plateau
                 */
                for(Direction i : dir){
                    MoveResult currMove = simulerMouvement(niveau, etatCurr, i);
                    /**
                     * On insert seulement si : 
                     *  le coup est valide
                     *  la configuration n'est pas bloquante
                     */
                    if(!currMove.valide){
                        continue;
                    }
                    if(currMove.aPousse){
                        if(Deadlock::estBloque(niveau, currMove.nouvelEtat)){
                            continue;
                        }
                    }
                    confSuivant[nbCandidat].etat = std::move(currMove.nouvelEtat);
                    confSuivant[nbCandidat].dir = i;
                    confSuivant[nbCandidat].heuristique = Heuristics::hManhattanWallPlayer(currMove.nouvelEtat, dMap);
                    confSuivant[nbCandidat].aPousse = currMove.aPousse;
                    nbCandidat++;
                }
                std::sort(confSuivant.begin(), confSuivant.begin() + nbCandidat);
                /**
                 * Tant que la file n'est pas vide on essaie recurssivement avec un parcours en profondeur tous les voisins
                 */
                int minDepassement = INT16_MAX;
                for(int k = 0; k < nbCandidat; k++){
                    cheminCurr.push_back(confSuivant[k].dir);
                    int resEnfant = idaStarRec(niveau, confSuivant[k].etat, etatVisite, cheminCurr, noeudExplore, dMap, profondeurCurr+1, limite);
                    if(resEnfant == -1){
                        return -1;
                    }
                    if(resEnfant < minDepassement){
                        minDepassement = resEnfant;
                    }
                    cheminCurr.pop_back();
                }
                return minDepassement;
            }



        

    // algo greedy : glouton
    // Il choisit toujours l'état qui a la meilleure Heuristique (le plus petit h),
    // il fonce vers l'objectif sans regarder le chemin parcouru.
    // Idéal pour les grands niveaux 
    // MAis la solution trouvée n'est pas le chemin le plus court,
    // mais il trouve une victoire rapidement.
    Rapport SolverGreedy::resoudre(const Level& niveau, const Etat& etatInitial) {
        auto debut = std::chrono::steady_clock::now();
        Rapport r;
        r.nomAlgo = "Greedy";
        r.resolu = false;
        r.noeudsExplores = 0;

        int maxNodes = 5000000;

        // Initialisations (Deadlocks  Zobrist  Distances)
        {
            std::lock_guard<std::mutex> lock(zobristMutex);
            g_zobrist.init(niveau.getWidth(), niveau.getHeight());
        }
        auto deadlockMap = Deadlock::construireDeadlockMap(niveau);
        DistanceMap dMap = Heuristics::precalculerDistances(niveau); 

        // Structure de visite rapide hash
        std::unordered_set<Etat, EtatHash> visites;
        visites.insert(etatInitial);

        // File de Priorité 
        auto cmp = [](const NodePtr& a, const NodePtr& b) {
            return a->cout_h > b->cout_h; 
        };
        std::priority_queue<NodePtr, std::vector<NodePtr>, decltype(cmp)> file(cmp);

        NodePtr racine = std::make_shared<Node>();
        racine->etat = etatInitial;
        racine->cout_g = 0;
        //  hManhattanWall 
        racine->cout_h = Heuristics::hManhattanWall(etatInitial, dMap); 
        file.push(racine);

        std::vector<Direction> directions = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        auto estGagne = [&](const Etat& e) {
            for (const auto& box : e.positionCaisse) if (!niveau.isGoal(box)) return false;
            return true;
        };

        auto estBloqueCarreSeulement = [&](const Etat& e) {
            for (const auto& c : e.positionCaisse) {
                int x = c.x; int y = c.y;
                Position p1 = {x+1, y}; Position p2 = {x, y+1}; Position p3 = {x+1, y+1};
                auto estOccup = [&](const Position& p) { return niveau.isWall(p) || e.positionCaisse.count(p); };
                if (estOccup(p1) && estOccup(p2) && estOccup(p3)) {
                    auto estMal = [&](const Position& p) { return !niveau.isWall(p) && !niveau.isGoal(p); };
                    if (estMal({x,y}) || estMal(p1) || estMal(p2) || estMal(p3)) return true;
                }
            }
            return false;
        };

        if (estGagne(etatInitial)) { r.resolu = true; return r; }

        while (!file.empty()) {
            if (r.noeudsExplores > maxNodes) break;

            NodePtr actuel = file.top();
            file.pop();
            r.noeudsExplores++;

            for (Direction d : directions) {
                MoveResult res = simulerMouvement(niveau, actuel->etat, d);

                if (res.valide) {
                    if (visites.find(res.nouvelEtat) == visites.end()) {
                        
                        // Deadlocks
                        bool dead = false;
                        for (const auto& c : res.nouvelEtat.positionCaisse) {
                            if (deadlockMap[c.y][c.x]) { dead = true; break; }
                        }
                        if (dead) continue;
                        if (estBloqueCarreSeulement(res.nouvelEtat)) continue;

                        // Victoire ?
                        if (estGagne(res.nouvelEtat)) {
                            // Reconstruction du chemin
                            std::vector<Direction> cheminFinal;
                            cheminFinal.push_back(d);
                            NodePtr temp = actuel;
                            while (temp->parent != nullptr) {
                                cheminFinal.push_back(temp->sequenceActions.back());
                                temp = temp->parent;
                            }
                            std::reverse(cheminFinal.begin(), cheminFinal.end());

                            auto fin = std::chrono::steady_clock::now();
                            r.resolu = true;
                            r.chemin = cheminFinal;
                            r.nbActions = cheminFinal.size();
                            r.tempsExecution = std::chrono::duration<double>(fin - debut).count();
                            return r;
                        }

                        visites.insert(res.nouvelEtat);

                        NodePtr suivant = std::make_shared<Node>();
                        suivant->etat = res.nouvelEtat;
                        suivant->parent = actuel;
                        suivant->sequenceActions = {d};
                        suivant->cout_g = actuel->cout_g + 1; // Pas pour le tri mais pour info
                        
                        //On ne trie Que par l'heuristique
                        // On ignore le coût (distance parcouru), On va juste vers le but
                        suivant->cout_h = Heuristics::hManhattanWall(res.nouvelEtat, dMap);
                        
                        file.push(suivant);
                    }
                }
            }
        }

        auto fin = std::chrono::steady_clock::now();
        r.tempsExecution = std::chrono::duration<double>(fin - debut).count();
        return r;
    }









}