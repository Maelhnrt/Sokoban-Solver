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
#include <mutex>//pour la synchronisaton 

namespace sokoban {

    static Zobrist g_zobrist;
    // g_zobrist est une variable globale partagée par les solveurs.
    // Si BFS et A* essaient de l'initialiser en même temps -> Crash donc utilisation de mutex
    static std::mutex zobristMutex;

    struct EtatHash {
        std::size_t operator()(const Etat& e) const {
            return g_zobrist.hash(e);
        }
    };

    // ===================================================
    //                  OUTILS ET DISTANCES
    // ===================================================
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
    
    // ===================================================
    //                DETECTION DEADLOCKS
    // ===================================================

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

    static std::vector<bool> construireSafeMap(const Level& niveau) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<bool> isSafe(w * h, false);
        std::queue<Position> q;

        // 1. Tous les objectifs sont sûrs par définition
        for(int y=0; y<h; ++y) {
            for(int x=0; x<w; ++x) {
                if (niveau.isGoal({x, y})) {
                    if (!isSafe[y*w+x]) {
                        isSafe[y*w+x] = true;
                        q.push({x, y});
                    }
                }
            }
        }

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        // 2. BFS Inversé : On "Tire" les caisses depuis les buts
        while(!q.empty()) {
            Position box = q.front();
            q.pop();

            for(int i=0; i<4; ++i) {
                // Pour tirer une caisse qui est en 'box', elle devait venir de 'prevBox'
                // Et le joueur devait être en 'pullerPos' pour pouvoir la tirer.
                Position prevBox = {box.x + dx[i], box.y + dy[i]};
                Position pullerPos = {box.x + 2*dx[i], box.y + 2*dy[i]};

                // Vérifications de base
                if (!niveau.inBounds(prevBox) || niveau.isWall(prevBox)) continue;
                if (isSafe[prevBox.y * w + prevBox.x]) continue; // Déjà marqué sûr

                // CRUCIAL : Le joueur avait-il de la place pour tirer ?
                if (!niveau.inBounds(pullerPos) || niveau.isWall(pullerPos)) continue;

                // Si on arrive ici, c'est que 'prevBox' est une case valide pour une caisse
                isSafe[prevBox.y * w + prevBox.x] = true;
                q.push(prevBox);
            }
        }
        return isSafe;
    }

    // =====================================================
    //                      LOGIQUE A*
    // =====================================================
    struct Node {
        Etat etat;
        int cout_g; // cout reel depuis le depart
        int cout_h; // heuristique (estimation)
        int cout_f; // f = g + h

        std::shared_ptr<Node> parent;
        std::vector<Direction> sequenceActions;
        std::vector<Direction> chemin;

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

    // Heuristique Manhattan qui prends en compte les murs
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


    // Heuristique Manhattan Wall fait pour le pointeur
    int hManhattanWallPtr(const Etat& e, const DistanceMap& dMap) {
        int h_boxes = hManhattanWall(e, dMap);

        int min_dist_player = 1000;
        for (const auto& c : e.positionCaisse) {
            int d = std::abs(e.positionJoueur.x - c.x) + std::abs(e.positionJoueur.y - c.y);
            if (d < min_dist_player) min_dist_player = d;
        }

        return h_boxes + min_dist_player;
    }

    struct WalkResult {
        bool possible;
        std::vector<Direction> chemin;
    };

    static WalkResult trouverCheminMarche(const Level& niveau, const Etat& e, Position target) {
        if (e.positionJoueur.x == target.x && e.positionJoueur.y == target.y) {
            return {true, {}};
        }

        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<bool> visited(w * h, false);
        std::vector<int> parent(w * h, -1);
        std::vector<Direction> action(w * h);

        std::queue<Position> q;
        q.push(e.positionJoueur);
        visited[e.positionJoueur.y * w + e.positionJoueur.x] = true;

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};
        Direction dirs[] = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        bool found = false;
        while (!q.empty()) {
            Position curr = q.front();
            q.pop();

            if (curr.x == target.x && curr.y == target.y) {
                found = true;
                break;
            }

            for (int i = 0; i < 4; ++i) {
                Position next = {curr.x + dx[i], curr.y + dy[i]};

                if (niveau.inBounds(next) && !niveau.isWall(next)) {
                    if (e.positionCaisse.find(next) == e.positionCaisse.end()) {
                        int idx = next.y * w + next.x;
                        if (!visited[idx]) {
                            visited[idx] = true;
                            parent[idx] = curr.y * w + curr.x;
                            action[idx] = dirs[i];
                            q.push(next);
                        }
                    }
                }
            }
        }

        if (!found) return {false, {}};

        std::vector<Direction> path;
        int currIdx = target.y * w + target.x;
        int startIdx = e.positionJoueur.y * w + e.positionJoueur.x;
        while (currIdx != startIdx) {
            path.push_back(action[currIdx]);
            currIdx = parent[currIdx];
        }
        std::reverse(path.begin(), path.end());
        return {true, path};
    }

    static std::vector<Position> getReachablePositions(const Level& niveau, const Etat& e) {
        std::vector<Position> reach;
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<bool> visited(w * h, false);
        std::queue<Position> q;

        q.push(e.positionJoueur);
        visited[e.positionJoueur.y * w + e.positionJoueur.x] = true;
        reach.push_back(e.positionJoueur);

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};
        
        while(!q.empty()) {
            Position curr = q.front();
            q.pop();

            for (int i = 0; i < 4; ++i) {
                Position next = {curr.x + dx[i], curr.y + dy[i]};
                if (niveau.inBounds(next) && !niveau.isWall(next)) {
                    if (e.positionCaisse.find(next) == e.positionCaisse.end()) {
                        int idx = next.y * w + next.x;
                        if (!visited[idx]) {
                            visited[idx] = true;
                            reach.push_back(next);
                            q.push(next);
                        }
                    }
                }
            }
        }
        return reach;
    }

    // =======================================================
    //                  SIMULATION MOUVEMENT
    // =======================================================
    MoveResult Solver::simulerMouvement(const Level& niveau, const Etat& courant, Direction dir) {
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




    

    

    Rapport SolverAStar::resoudre(const Level& niveau, const Etat& etatInitial) {
        auto tStart = std::chrono::high_resolution_clock::now();

        {// On verrouille l'accès : Si un autre (ex: BFS) utilise déjà zobristMutex,
            //mis en pause ici jusqu'à ce que ce soit libre.
            std::lock_guard<std::mutex> lock(zobristMutex);
            g_zobrist.init(niveau.getWidth(), niveau.getHeight());
        }
        auto isSafeGrid = construireSafeMap(niveau);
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
        DistanceMap dMap = precalculerDistances(niveau);
        std::priority_queue<NodePtr, std::vector<NodePtr>, CompareNodePtr> openSet;
        std::unordered_set<Etat, EtatHash> closedSet;

        const int POIDS_G = 1;
        const int POIDS_H = 5;

        // creation racine
        NodePtr n = std::make_shared<Node>();
        n->etat = etatInitial;
        n->cout_g = 0;
        n->cout_h = hManhattanWallPtr(etatInitial, dMap);
        n->cout_f = (n->cout_g * POIDS_G) + (n->cout_h * POIDS_H);
        n->parent = nullptr;
        n->sequenceActions = {};

        openSet.push(n);
        closedSet.insert(etatInitial);

        int explored = 0;
        int maxNodes = 1000000;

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

                    if (estBloque(niveau, nouvelEtat)) continue;

                    if (closedSet.find(nouvelEtat) == closedSet.end()) {
                        closedSet.insert(nouvelEtat);

                        // Calcul du chemin de marche
                        WalkResult marche = trouverCheminMarche(niveau, current->etat, caseJoueurNecessaire);
                        
                        NodePtr neighbor = std::make_shared<Node>();
                        neighbor->etat = nouvelEtat;
                        
                        // CALCUL DU COUT EXACT : (Nb Pas de Marche * Cout) + (1 Poussée * Cout)
                        int coutMarche = marche.chemin.size();
                        neighbor->cout_g = current->cout_g + coutMarche + 1;

                        neighbor->cout_h = hManhattanWallPtr(nouvelEtat, dMap);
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
                if(hManhattanWall(etatCurr, dMap) == 0){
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
            /*------------------------------------------------------------------------------*/
            /*-------------------------------------IDA--------------------------------------*/
            /*------------------------------------------------------------------------------*/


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
        auto deadlockMap = construireDeadlockMap(niveau);
        DistanceMap dMap = precalculerDistances(niveau); 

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
        racine->cout_h = hManhattanWall(etatInitial, dMap); 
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
                        suivant->cout_h = hManhattanWall(res.nouvelEtat, dMap);
                        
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