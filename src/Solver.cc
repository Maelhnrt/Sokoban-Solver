#include "../include/Solver.h"
#include "../include/Zobrist.h"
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
#include <memory>
#include <algorithm>

namespace sokoban {
     /**
      * OUTILS COMMUNS
      */
    DistanceMap precalculerDistances(const Level& niveau) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        DistanceMap distMap(h, std::vector<int>(w, -1));

        std::queue<Position> q;

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (niveau.isGoal({x, y})) {
                    distMap[y][x] = 0;
                    q.push({x, y});
                }
            }
        }

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        while (!q.empty()) {
            Position curr = q.front();
            q.pop();

            int distActuelle = distMap[curr.y][curr.x];

            for (int i = 0; i < 4; ++i) {
                Position voisin = {curr.x + dx[i], curr.y + dy[i]};

                if (niveau.inBounds(voisin) && !niveau.isWall(voisin)) {
                    if (distMap[voisin.y][voisin.x] == -1) {
                        distMap[voisin.y][voisin.x] = distActuelle + 1;
                        q.push(voisin);
                    }
                }
            }
        }
        return distMap;
    }
    
    bool Solver::isCornerDeadlock(const Level& niveau, Position p) {
        if (niveau.isGoal(p)) return false;

        auto checkWall = [&](int x, int y) {
            Position v = {x, y};
            if (!niveau.inBounds(v)) return true;
            return niveau.isWall(v);
        };

        bool wH = checkWall(p.x, p.y - 1);
        bool wB = checkWall(p.x, p.y + 1);
        bool wG = checkWall(p.x - 1, p.y);
        bool wD = checkWall(p.x + 1, p.y);
        return (wH && wG) || (wH && wD) || (wB && wG) || (wB && wD);
    }

    bool isWallDeadlock(const Level& niveau, Position p) {
        if (niveau.isGoal(p)) return false;

        auto isWallSafe = [&](int x, int y) {
            if (!niveau.inBounds({x, y})) return true;
            return niveau.isWall({x, y});
        };

        auto scanDirection = [&](int dx, int dy, int wallDx, int wallDy) {
            int cx = p.x + dx;
            int cy = p.y + dy;

            while (!isWallSafe(cx, cy)) {
                if (niveau.isGoal({cx, cy})) return true;

                if (!isWallSafe(cx + wallDx, cy + wallDy)) return true;

                cx += dx;
                cy += dy;
            }

            return false;
        };

        bool murHaut = isWallSafe(p.x, p.y - 1);
        bool murBas = isWallSafe(p.x, p.y + 1);

        if (murHaut || murBas) {
            int wY = murHaut ? -1 : 1;

            bool issueGauche = scanDirection(-1, 0, 0, wY);
            bool issueDroite = scanDirection(1, 0, 0, wY);

            if (!issueDroite && !issueGauche) return true;
        }

        bool murGauche = isWallSafe(p.x - 1, p.y);
        bool murDroite = isWallSafe(p.x + 1, p.y);

        if (murGauche || murDroite) {
            int wX = murGauche ? -1 : 1;

            bool issueHaut = scanDirection(0, -1, wX, 0);
            bool issueBas = scanDirection(0, 1, wX, 0);

            if (!issueBas && !issueHaut) return true;
        }

        return false;
    }

    bool Solver::estBloque(const Level& niveau, const Etat& e) {
        for (const auto& c : e.positionCaisse) {
            if (isCornerDeadlock(niveau, c)) return true;

            if (isWallDeadlock(niveau, c)) return true;
        }

        auto estOccup = [&](const Position& p) {
            return niveau.isWall(p) || e.positionCaisse.count(p);
        };

        auto estCaisseMalPlacee = [&](const Position& p) {
            if (!niveau.inBounds(p) || niveau.isWall(p)) return false;
            
            if (!niveau.isGoal(p)) return true; 
            
            return false; 
        };

        // Vérification des carrés de caisses 2x2
        for (const auto& c : e.positionCaisse) {
            int x = c.x;
            int y = c.y;
            
            Position p0 = {x, y};        
            Position p1 = {x + 1, y};    
            Position p2 = {x, y + 1};     
            Position p3 = {x + 1, y + 1}; 

            if (estOccup(p1) && estOccup(p2) && estOccup(p3)) {

                if (estCaisseMalPlacee(p0) || estCaisseMalPlacee(p1) || 
                    estCaisseMalPlacee(p2) || estCaisseMalPlacee(p3)) {
                    return true;
                }
            }
        }
        return false;
    }

    static std::vector<std::vector<bool>> construireDeadlockMap(const Level& niveau) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<std::vector<bool>> deadlocks(h, std::vector<bool>(w, false));

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                Position p = {x, y};
                if (niveau.isWall(p) || niveau.isGoal(p)) continue;

                bool wH = niveau.isWall({x, y - 1});
                bool wB = niveau.isWall({x, y + 1});
                bool wG = niveau.isWall({x - 1, y});
                bool wD = niveau.isWall({x + 1, y});

                if ((wH && wG) || (wH && wD) || (wB && wG) || (wB && wD)) {
                    deadlocks[y][x] = true;
                }
            }
        }
        return deadlocks;
    }

    struct Node {
        Etat etat;
        int cout_g; // cout reel depuis le depart
        int cout_h; // heuristique (estimation)
        int cout_f; // f = g + h
        std::vector<Direction> chemin;

        std::shared_ptr<Node> parent;
        Direction actionDepuisParent;

        // comparaison cout f
        bool operator>(const Node& other) const {
            return cout_f > other.cout_f;
        }
    };

    using NodePtr = std::shared_ptr<Node>;

    struct CompareNodePtr {
        bool operator()(const NodePtr& a, const NodePtr& b) const {
            return a->cout_f > b->cout_f;
        }
    };

    // Heuristique Manhattan
    int hManhattan (const Level& niveau, const Etat& e) {
        int total = 0;
        std::vector<Position> goals;
        for (int y = 0; y < niveau.getHeight(); ++y)
            for (int x = 0; x < niveau.getWidth(); ++x)
                if (niveau.isGoal({x,y})) goals.push_back({x, y});

        for (const auto& box : e.positionCaisse) {
            int minD = 100000;
            for (const auto& g : goals) {
                int d = std::abs(box.x - g.x) + std::abs(box.y - g.y);
                if (d < minD) minD = d;
            }
            total += minD;
        }
        return total;
    }

    int hManhattanWall(const Etat& e, const DistanceMap& dMap) {
        int total = 0;

        int h = dMap.size();
        if (h == 0) return 0;
        int w = dMap[0].size();

        for (const auto& box : e.positionCaisse) {
            if (box.x < 0 || box.x >= w || box.y < 0 || box.y >= h) {
                return 100000;
            }

            int d = dMap[box.y][box.x];

            if (d == -1) return 100000;

            total += d;
        }
        return total;
    }

    struct MoveResult {
        bool valide;
        Etat nouvelEtat;
        bool aPousse;
        int cout;
    };

    /**
     * Permet de simuler un mouvement pour acquérir l'etat suivant
     */
    static MoveResult simulerMouvement(const Level& niveau, const Etat& courant, Direction dir) {
        int dx = 0, dy = 0;
        int pDx = 0, pDy = 0;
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

            Position perp1 = {nextPos.x + pDx, nextPos.y + pDy};
            Position perp2 = {nextPos.x - pDx, nextPos.y - pDy};

            bool choix1 = niveau.inBounds(perp1) && !niveau.isWall(perp1);
            bool choix2 = niveau.inBounds(perp2) && !niveau.isWall(perp2);

            if (choix1 || choix2) break;
        }

        return {true, etat, false, coutTotal};
    }

 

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
                auto deadlockMap = construireDeadlockMap(niveau);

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




    static Zobrist g_zobrist;

    struct EtatHash {
        std::size_t operator()(const Etat& e) const {
            return g_zobrist.hash(e);
        }
    };

    int hManhattanWallPtr(const Etat& e, const DistanceMap& dMap) {
        int h_boxes = hManhattanWall(e, dMap);

        int min_dist_player = 1000;
        for (const auto& c : e.positionCaisse) {
            int d = std::abs(e.positionJoueur.x - c.x) + std::abs(e.positionJoueur.y - c.y);
            if (d < min_dist_player) min_dist_player = d;
        }

        return h_boxes + min_dist_player;
    }

    Rapport SolverAStar::resoudre(const Level& niveau, const Etat& etatInitial) {
        auto tStart = std::chrono::high_resolution_clock::now();
        g_zobrist.init(niveau.getWidth(), niveau.getHeight());

        /**
         * Vérification de solvabilité rapide
         */
        if (estBloque(niveau, etatInitial)) {
            auto tEnd = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> diff = tEnd - tStart;
            return {"A* (Impossible)", false, 0, 0, diff.count(), {}};
        }

        /**
            * On commence par créer nos structures pour stocker les structures node
            * et les etats au fur et à mesure qu'on avance
            */
        DistanceMap dMap = precalculerDistances(niveau);
        
        std::priority_queue<NodePtr, std::vector<NodePtr>, CompareNodePtr> openSet;
        std::unordered_map<Etat, int, EtatHash> dist_g;

        const int COUT_MARCHE = 1;
        const int COUT_POUSSEE = 1;

        NodePtr n = std::make_shared<Node>();
        n->etat = etatInitial;
        n->cout_g = 0;
        n->cout_h = hManhattanWallPtr(etatInitial, dMap) * COUT_POUSSEE;
        n->cout_f = n->cout_g + n->cout_h;
        n->parent = nullptr;

        openSet.push(n);
        dist_g[etatInitial] = 0;

        int explored = 0;
        int maxNodes = 1000000;
        Direction dirs[] = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        while(!openSet.empty()) {
            NodePtr current = openSet.top();
            openSet.pop();

            if (dist_g.count(current->etat) && dist_g[current->etat] < current->cout_g) {
                continue;
            }

            explored++;

            if (explored > maxNodes){
                return {"A*", false, 0, explored, 0.0, {}};
            } 

            // Victoire ?
            bool win = true;
            for(auto c : current->etat.positionCaisse) if (!niveau.isGoal(c)) win = false;

            if (win) {
                std::vector<Direction> cheminFinal;
                NodePtr temp = current;
                while (temp->parent != nullptr) {
                    cheminFinal.push_back(temp->actionDepuisParent);
                    temp = temp->parent;
                }

                std::reverse(cheminFinal.begin(), cheminFinal.end());

                auto tEnd = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> diff = tEnd - tStart;
                return {"A*", true, (int)cheminFinal.size(), explored, diff.count(), cheminFinal};
            }

            for (auto dir : dirs) {
                MoveResult res = simulerMouvement(niveau, current->etat, dir);
                if (res.valide) {
                    if (estBloque(niveau, res.nouvelEtat)) continue;

                    int cout_action = res.aPousse ? COUT_POUSSEE : COUT_MARCHE;
                    int nouveau_g = current->cout_g + cout_action;

                    if (dist_g.find(res.nouvelEtat) == dist_g.end() ||
                        nouveau_g < dist_g[res.nouvelEtat]) {
                        
                        dist_g[res.nouvelEtat] = nouveau_g;

                        NodePtr neighbor = std::make_shared<Node>();
                        neighbor->etat = res.nouvelEtat;
                        neighbor->cout_g = nouveau_g;
                        neighbor->cout_h = hManhattanWallPtr(res.nouvelEtat, dMap) * COUT_POUSSEE;
                        neighbor->cout_f = neighbor->cout_g + neighbor->cout_h;
                        neighbor->parent = current;
                        neighbor->actionDepuisParent = dir;

                        openSet.push(neighbor);
                    }
                }
            }
        }
        return {"A*", false, 0, explored, 0.0, {}};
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
                /**
                 * On initalise les variable pour la fonction recurssive
                 */
                std::set<Etat> etatVisite;
                std::list<Direction> cheminCurr;
                DistanceMap dMap = precalculerDistances(niveau);
                
                Rapport res;
                res.nomAlgo = "BT";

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

                    /**
                     * Cas où l'algo echoue a trouver une solution (trop de temps ou pas de solution)
                     */
                }else{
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
            bool SolverBackTracking::backTrackRec(const Level& niveau, const Etat& etatCurr, std::set<Etat> &etatVisite, std::list<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap){
                noeudExplore++;
                if(noeudExplore > 100000){
                    //empêche de boucler à l'infini
                    return false;
                }
                /**
                 * Condition de fin de la récursion
                 *  Si l'état courant est l'objectif on retourne vrai
                 */
                if(hManhattan(niveau, etatCurr) == 0){
                    return true;
                }
                /**
                 * On initialise une file de priorité qui va contenir nos configuration avec la meilleure en première position
                 */
                std::priority_queue<Node, std::vector<Node>, std::greater<Node>> confSuivant;
                std::vector<Direction> dir = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
                /**
                 * Pour toutes les directions on regarde la prochaine configuration du plateau
                 */
                for(Direction i : dir){
                    MoveResult currMove = simulerMouvement(niveau, etatCurr, i);
                    /**
                     * On insert seulement si : 
                     *  le coup est valide
                     *  la configuration n'a pas déjà été exploré
                     *  la configuration n'est pas bloquante
                     */
                    if(currMove.valide 
                    && etatVisite.count(currMove.nouvelEtat) == 0
                    && !estBloque(niveau, currMove.nouvelEtat)){

                        Node newConf;
                        newConf.etat = currMove.nouvelEtat;
                        newConf.chemin.push_back(i);
                        newConf.cout_h = hManhattanWall(newConf.etat, dMap);

                        confSuivant.push(newConf);
                    }
                }
                /**
                 * Tant que la file n'est pas vide on essaie recurssivement avec un parcours en profondeur tous les voisins
                 * 
                 */
                while(!confSuivant.empty()){
                    Node candidat;
                    candidat = confSuivant.top();
                    confSuivant.pop();
                    
                    if(etatVisite.count(candidat.etat) != 0){
                        continue;
                    }

                    etatVisite.insert(candidat.etat);
                    cheminCurr.push_back(candidat.chemin.front());
                    
                    if(backTrackRec(niveau, candidat.etat, etatVisite, cheminCurr, noeudExplore, dMap)){
                        return true;
                    }
                    
                    cheminCurr.pop_back();
                }
                return false;
            }


            /**
             * Principe : 
             *  BackTracking Limite croissante + heuristique
             */
             Rapport SolverIDAStar::resoudre(const Level& niveau, const Etat& etatInitial){
                /**
                 * On initalise les variable pour la fonction recurssive
                 */
                auto tStart = std::chrono::high_resolution_clock::now();
                DistanceMap dMap = precalculerDistances(niveau);
                Rapport res;
                res.nomAlgo = "IDA*";
                
                /**
                 * Boucle limite croissante
                 */
                std::map  <Etat, int> etatVisite;
                std::list<Direction> cheminCurr;
                for(int i = 0; i < 200; i+= 3){
                    etatVisite.clear();
                    cheminCurr.clear();
                    /**
                     * Cas où l'algo réussis
                     */
                    if(idaStarRec(niveau, etatInitial, etatVisite, cheminCurr, res.noeudsExplores, dMap, 0, i)){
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
            bool SolverIDAStar::idaStarRec(const Level& niveau, const Etat& etatCurr, std::map<Etat, int> &etatVisite, std::list<Direction> &cheminCurr, int& noeudExplore, const DistanceMap& dMap,int profondeurCurr, int limite){
                noeudExplore++;
                /**
                 * Condition de fin de la récursion
                 *  Si l'état courant est l'objectif on retourne vrai
                 */
                int h = hManhattanWall(etatCurr, dMap);
                if(h == 0){
                    return true;
                }
                /**
                 * Si l'heuristique est superieur à la limit --> Branche inutile
                 */
                if(profondeurCurr + h > limite){
                    return false;
                }
                /**
                 * Si on est déjà passé par cet état dans un chemin plus court ou egal --> Branche inutile
                 */
                if (etatVisite.count(etatCurr)) {
                    
                    if (etatVisite[etatCurr] <= profondeurCurr) {
                        return false;
                    }
                }
                /**
                 * Si la longueur atteint la limite on abandonne --> Pas de solution trouvée
                 */
                if(limite == profondeurCurr){
                    return false;
                }
                /**
                 * Limite du nombre de noeuds exploré --> Pas de solution trouvée
                 */
                if(noeudExplore > 100000){
                    //empêche de boucler à l'infini
                    return false;
                }
                /**
                 * On utilise une structure plus légère que Node pour stocker nos états avec l'heuristique 
                 * (évite les insertions inutiles dans un vecteur)
                 */
                struct Candidat{
                    Etat etat;
                    Direction dir;
                    int heuristique;
                    bool operator>(const Candidat& autre) const {
                        return heuristique > autre.heuristique;
                    }
                };

                etatVisite[etatCurr] = profondeurCurr;
                /**
                 * On initialise une file de priorité qui va contenir nos configuration avec la meilleure en première position
                 */
                std::priority_queue<Candidat, std::vector<Candidat>, std::greater<Candidat>> confSuivant;
                std::vector<Direction> dir = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
                /**
                 * Pour toutes les directions on regarde la prochaine configuration du plateau
                 */
                for(Direction i : dir){
                    MoveResult currMove = simulerMouvement(niveau, etatCurr, i);
                    /**
                     * On insert seulement si : 
                     *  le coup est valide
                     *  la configuration n'a pas déjà été exploré
                     *  la configuration n'est pas bloquante
                     */
                    if(currMove.valide && !estBloque(niveau, currMove.nouvelEtat)){

                        Candidat newConf;
                        newConf.etat = currMove.nouvelEtat;
                        newConf.dir = i;
                        newConf.heuristique = hManhattanWall(newConf.etat, dMap);

                        confSuivant.push(newConf);
                    }
                }
                /**
                 * Tant que la file n'est pas vide on essaie recurssivement avec un parcours en profondeur tous les voisins
                 */
                while(!confSuivant.empty()){
                    Candidat candidat;
                    candidat = confSuivant.top();
                    confSuivant.pop();

                    cheminCurr.push_back(candidat.dir);
                    if(idaStarRec(niveau, candidat.etat, etatVisite, cheminCurr, noeudExplore, dMap, profondeurCurr+1, limite)){
                        return true;
                    }
                    
                    cheminCurr.pop_back();
                }
                return false;
            }
}