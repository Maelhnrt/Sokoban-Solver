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

// pour annuler un solver :
// return {};
// à mettre au début d'un solver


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
        Position posJoueurAvantPoussee;
        Direction directionPoussee;
        int nbPasPoussee = 1;
    };

    struct CompareNodeAStar {
        bool operator()(const std::shared_ptr<NodeAStar>& a, const std::shared_ptr<NodeAStar>& b) const {
          

          if (a->cout_f != b->cout_f) return a->cout_f > b->cout_f;
          if (a->cout_h != b->cout_h) return a->cout_h > b->cout_h;
          return a->cout_g > b->cout_g;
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

  std::vector<Direction> reconstruireCheminComplet(const Level& niveau, std::shared_ptr<NodeAStar> gagnant) {
    std::vector<Direction> cheminFinal;
    std::vector<std::shared_ptr<NodeAStar>> pileNoeuds;

    // 1. Remonter jusqu'à la racine
    auto temp = gagnant;
    while (temp->parent != nullptr) {
        pileNoeuds.push_back(temp);
        temp = temp->parent;
    }

    // 2. Pour chaque étape, trouver la marche + la poussée
    Etat etatCourant = temp->etatReel; // L'état initial
    for (int i = pileNoeuds.size() - 1; i >= 0; --i) {
        auto nextNode = pileNoeuds[i];
        
        // Trouver le chemin pour que le joueur aille de sa position actuelle 
        // à la position d'où il doit pousser la caisse
        auto marche = trouverCheminMarche(niveau, etatCourant, nextNode->posJoueurAvantPoussee);
        
        cheminFinal.insert(cheminFinal.end(), marche.chemin.begin(), marche.chemin.end());
        cheminFinal.push_back(nextNode->directionPoussee);
        
        etatCourant = nextNode->etatReel;
    }
    return cheminFinal;
  }



    // =========================================================
    //                  SOLVER A* ADAPTATIF
    // =========================================================

  Rapport SolverAStar::resoudre(const Level &niveau, const Etat &etatInitial) {
    auto tStart = std::chrono::high_resolution_clock::now(); // chrono start

    {
      std::lock_guard<std::mutex> lock(zobristMutex); // verouille l'accès à Zobrist
      g_zobrist.init(niveau.getWidth(), niveau.getHeight()); // lance le hashing
    }

    auto isSafeGrid = Deadlock::construireSafeMap(niveau); // repère toutes les cases où la caisse ne doit pas aller
    auto mapsDistances = Heuristics::precalculerDistancesVersButs(niveau); // on calcule les distances de chaque caisse vers les objectifs distincts
    int w = niveau.getWidth(); // la largeur du niveau

    for (const auto &c : etatInitial.positionCaisse) {
      if (!isSafeGrid[c.y * w + c.x])
        return {"A* (Deadlock Init)", false, 0, 0, 0, {}};
    }

    for(const auto& c : etatInitial.positionCaisse) {
        if (Deadlock::estDeadlock2x2(niveau, etatInitial, c)) {
            return {"A* (Deadlock Init - 2x2)", false, 0, 0, 0, {}};
        }
    }

    int nbCaisses = etatInitial.positionCaisse.size();
    int POIDS_H = 5;
    int POIDS_G = 2;
    int hDesordre = 0;

    // Si peu de caisses, on force l'algo à être très glouton
    // On sacrifie la longueur du chemin pour trouver une solution vite
    if (nbCaisses >= 8)
        hDesordre = Heuristics::getOrganisePenalty(niveau, etatInitial);

    std::priority_queue<std::shared_ptr<NodeAStar>,
                              std::vector<std::shared_ptr<NodeAStar>>,
                              CompareNodeAStar>
                                openSet;
    std::unordered_map<size_t, int> closedSet;

    auto n = std::make_shared<NodeAStar>();
    n->etatReel = etatInitial;

    // Canonisation
    Etat etatCanon = etatInitial;
    etatCanon.positionJoueur = getCanonicalPos(niveau, etatInitial);
    n->hashCanonique = g_zobrist.hash(etatCanon);
    n->cout_g = 0;
    n->cout_h = Heuristics::scoreHungarian(etatInitial, mapsDistances) + hDesordre;
    n->cout_f = (POIDS_G * n->cout_g) + (POIDS_H * n->cout_h);
    n->parent = nullptr;

    openSet.push(n);
    closedSet[n->hashCanonique] = 0;

    int explored = 0;
    int maxNodes = 2000000;
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    Direction dirs[] = {Direction::Haut, Direction::Bas, Direction::Gauche,
                        Direction::Droite};

    static std::vector<bool> isAccessibleMap;
    if (isAccessibleMap.size() != (size_t)(w * niveau.getHeight()))
      isAccessibleMap.resize(w * niveau.getHeight());

    while (!openSet.empty()) {
        if (Solver::arretDemande)
                break; // Arrêt immédiat si demandé
      auto current = openSet.top();
      openSet.pop();

      // Lazy Removal avec Hash Canonique (Si on a déjà mieux, on saute)
      if (closedSet.count(current->hashCanonique) &&
          closedSet[current->hashCanonique] < current->cout_g)
        continue;

      explored++;
      
      if (explored > maxNodes)
        return {"A* (Timeout)", false, 0, explored, 0.0, {}};

      bool win = true;

      for (auto c : current->etatReel.positionCaisse)
        if (!niveau.isGoal(c))
          win = false;

      if (win) {
        std::vector<Direction> cheminFinal;
        std::vector<std::shared_ptr<NodeAStar>> pileNoeuds;

        auto temp = current;
        while (temp->parent != nullptr) {
          pileNoeuds.push_back(temp);
          temp = temp->parent;
        }
        Etat etatPourMarche = etatInitial;
        for (int i = pileNoeuds.size() - 1; i >= 0; --i) {
            auto node = pileNoeuds[i];
            // On calcule le BFS de marche UNIQUEMENT ici (quelques dizaines de fois max)
            auto marche = trouverCheminMarche(niveau, etatPourMarche, node->posJoueurAvantPoussee);
            
            cheminFinal.insert(cheminFinal.end(), marche.chemin.begin(), marche.chemin.end());
            cheminFinal.push_back(node->directionPoussee);
            
            etatPourMarche = node->etatReel;
          }
        auto tEnd = std::chrono::high_resolution_clock::now();
        return {"A*",
                true,
                (int)cheminFinal.size(),
                explored,
                std::chrono::duration<double>(tEnd - tStart).count(),
                cheminFinal};
      }

      // Expansion

      std::fill(isAccessibleMap.begin(), isAccessibleMap.end(), false);
      auto &accessibleRef = getReachablePositions(niveau, current->etatReel);
      for (const auto &p : accessibleRef)
        isAccessibleMap[p.y * w + p.x] = true;

      for (const auto &box : current->etatReel.positionCaisse) {

        for (int i = 0; i < 4; ++i) {

          Position pushFrom = {box.x - dx[i], box.y - dy[i]};
          Position pushTo = {box.x + dx[i], box.y + dy[i]};

          if (!niveau.inBounds(pushTo) || niveau.isWall(pushTo))
            continue;

          if (current->etatReel.positionCaisse.count(pushTo))
            continue;

          if (!isSafeGrid[pushTo.y * w + pushTo.x])
            continue;

          if (!isAccessibleMap[pushFrom.y * w + pushFrom.x])
            continue;

          if (!niveau.isGoal(pushTo) && Heuristics::minDistToAnyGoal(mapsDistances, pushTo) >= 10000)
            continue;

          Etat nextState = current->etatReel;
          nextState.positionCaisse.erase(box);
          nextState.positionCaisse.insert(pushTo);
          nextState.positionJoueur = box;

          bool impossible = false;
          for (const auto& c : nextState.positionCaisse) {
            if (!niveau.isGoal(c) && Heuristics::minDistToAnyGoal(mapsDistances, c) >= 10000) {
              impossible = true; break;
            }
          }
          if (impossible) continue;

          for (const auto& c : nextState.positionCaisse) {
            if (Deadlock::estDeadlock2x2(niveau, nextState, c)) {
                continue;
            }
          }

          if (Deadlock::estBloque(niveau, nextState))
            continue;

          if (Deadlock::freezeDeadlockGlobal(niveau, nextState))
            continue;

          if (Deadlock::isWallDeadlock(niveau, nextState, pushTo))
            continue;

          if (Deadlock::isCorridorDeadlock(niveau, nextState, pushTo))
            continue;

          // CANONISATION ICI
          Etat nextCanon = nextState;
          nextCanon.positionJoueur = getCanonicalPos(niveau, nextState);
          size_t newHash = g_zobrist.hash(nextCanon);

          // On ne compte que les poussées dans G pour aller vite
          int newG = current->cout_g + 1;

          if (closedSet.find(newHash) == closedSet.end() ||
              newG < closedSet[newHash]) {

            closedSet[newHash] = newG;

            auto neighbor = std::make_shared<NodeAStar>();

            neighbor->etatReel = nextState;
            neighbor->hashCanonique = newHash;
            neighbor->cout_g = newG;

            hDesordre = 0;
            if (nbCaisses > 7) {
                hDesordre = Heuristics::getOrganisePenalty(niveau, nextState);
            }

            neighbor->cout_h =
                Heuristics::scoreHungarian(nextState, mapsDistances) + hDesordre;
            neighbor->cout_f = (POIDS_G * neighbor->cout_g) + (POIDS_H * neighbor->cout_h);
            neighbor->parent = current;
            neighbor->posJoueurAvantPoussee = pushFrom;
            neighbor->directionPoussee = dirs[i];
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
            if (Solver::arretDemande)
                break; // Arrêt immédiat si demandé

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
                if (Solver::arretDemande)
                    return false; // Arrêt immédiat si demandé

                /**
                 * Noeud Maximale que l'algo parcours avant d'abandonner
                 */
                if(noeudExplore > 15000000){
                    return false;
                }
                if(cheminCurr.size() > 2000){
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
    Rapport SolverIDAStar::resoudre(const Level &niveau, const Etat &etatInitial)
    {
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
        std::unordered_map<uint64_t, int> etatVisite;
        std::vector<Direction> cheminCurr;
        cheminCurr.reserve(2000);
        int limite = Heuristics::hManhattanWallPlayer(etatInitial, dMap);
        /**
         * Boucle limite croissante
         */
        while (limite < 2000)
        {
            if (Solver::arretDemande)
                break; // Arrêt immédiat si demandé
            etatVisite.clear();
            cheminCurr.clear();
            int resultat = idaStarRec(niveau, etatInitial, etatVisite, cheminCurr, res.noeudsExplores, dMap, 0, limite);
            if (resultat == -1)
            {
                res.resolu = true;
                res.nbActions = cheminCurr.size();
                for (const auto &dir : cheminCurr)
                {
                    res.chemin.push_back(dir);
                }
                auto tEnd = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> diff = tEnd - tStart;
                res.tempsExecution = diff.count();
                return res;
            }
            if (resultat == INT16_MAX)
            {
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
    int SolverIDAStar::idaStarRec(const Level &niveau, const Etat &etatCurr,
                                  std::unordered_map<u_int64_t, int> &etatVisite,
                                  std::vector<Direction> &cheminCurr,
                                  int &noeudExplore, const DistanceMap &dMap, int profondeurCurr, int limite)
    {

        noeudExplore++;
        int h = Heuristics::hManhattanWallPlayer(etatCurr, dMap);
        int f = profondeurCurr + h;
        /**
         * Condition de fin de la récursion
         *  Si l'état courant est l'objectif on retourne vrai
         */
        if (h == 0)
        {
            return -1;
        }
        /**
         * Si l'heuristique est superieur à la limit --> Branche inutile
         */
        if (profondeurCurr + h > limite)
        {
            return f;
        }
        /**
         * Si on est déjà passé par cet état dans un chemin plus court ou egal --> Branche inutile
         */
        u_int64_t hash = g_zobrist.hash(etatCurr);
                auto it = etatVisite.find(hash);
                if (it != etatVisite.end()) {
                    
                    if (it->second <= profondeurCurr) {
                        return INT16_MAX;
                    }
                }
                etatVisite[hash] = {profondeurCurr};
        /**
         * Limite du nombre de noeuds exploré --> Pas de solution trouvée
         */
        if (noeudExplore > 15000000)
        {
            return INT16_MAX;
        }
        etatVisite[hash] = profondeurCurr;
        /**
         * On initialise un tableau pour stocker les 4 voisin de l'état courant
         */
        std::array<Candidat, 4> confSuivant;
        std::vector<Direction> dir = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};
        int nbCandidat = 0;
        /**
         * Pour toutes les directions on regarde la prochaine configuration du plateau
         */
        for (Direction i : dir)
        {
            if (Solver::arretDemande)
                break; // Arrêt immédiat si demandé

            MoveResult currMove = simulerMouvement(niveau, etatCurr, i);
            /**
             * On insert seulement si :
             *  le coup est valide
             *  la configuration n'est pas bloquante
             */
            if (!currMove.valide)
            {
                continue;
            }
            if (currMove.aPousse)
            {
                if (Deadlock::estBloque(niveau, currMove.nouvelEtat))
                {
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
        for (int k = 0; k < nbCandidat; k++)
        {
            cheminCurr.push_back(confSuivant[k].dir);
            int resEnfant = idaStarRec(niveau, confSuivant[k].etat, etatVisite, cheminCurr, noeudExplore, dMap, profondeurCurr + 1, limite);
            if (resEnfant == -1)
            {
                return -1;
            }
            if (resEnfant < minDepassement)
            {
                minDepassement = resEnfant;
            }
            cheminCurr.pop_back();
        }
        return minDepassement;
    }

    // algo greedy : glouton
    // Il choisit toujours l'état qui a la meilleure Heuristique 
    // il fonce vers l'objectif sans regarder le chemin parcouru.
    // la solution trouvée n'est pas le chemin le plus court,
    // mais il trouve une victoire rapidement.
    Rapport SolverGreedy::resoudre(const Level& niveau, const Etat& etatInitial) {
        auto debut = std::chrono::steady_clock::now();
        Rapport r;
        r.nomAlgo = "Greedy";
        r.resolu = false;
        r.noeudsExplores = 0;
        int maxNodes = 5000000;

        // Initialisations
        {
            std::lock_guard<std::mutex> lock(zobristMutex);
            g_zobrist.init(niveau.getWidth(), niveau.getHeight());

        }
        // Précalcule toutes les cases interdites
        auto isSafeGrid = Deadlock::construireSafeMap(niveau);
        // ne détecte que les coins
        auto staticDeadlocks = Deadlock::construireDeadlockMap(niveau);
        auto mapsDistances = Heuristics::precalculerDistancesVersButs(niveau);  
        int w = niveau.getWidth();

        std::unordered_set<Etat, EtatHash> visites;
        visites.insert(etatInitial);

        // File de Priorité 
        auto cmp = [](const NodePtr& a, const NodePtr& b) {
            return a->cout_h > b->cout_h; 
        };

        std::priority_queue<NodePtr, std::vector<NodePtr>, decltype(cmp)> file(cmp);

        auto calculerHeuristique = [&](const Etat& e) -> int {
            int hBoxes = Heuristics::scoreHungarian(e, mapsDistances);
            
            int minPlayer = 10000;
            if (e.positionCaisse.empty()) minPlayer = 0;
            else {
                for (const auto& c : e.positionCaisse) {
                    int d = std::abs(e.positionJoueur.x - c.x) + std::abs(e.positionJoueur.y - c.y);
                    if (d < minPlayer) minPlayer = d;
                }
            }
            return (hBoxes * 2) + minPlayer;
        };

        NodePtr racine = std::make_shared<Node>();
        racine->etat = etatInitial;
        racine->cout_g = 0;
        racine->cout_h = calculerHeuristique(etatInitial);
        file.push(racine);

        std::vector<Direction> directions = {Direction::Haut, Direction::Bas, Direction::Gauche, Direction::Droite};

        int dx[] = {0, 0, -1, 1}; 
        int dy[] = {-1, 1, 0, 0};
        auto estGagne = [&](const Etat& e) {
            for (const auto& box : e.positionCaisse) if (!niveau.isGoal(box)) return false;
            return true;
        };

        if (estGagne(etatInitial)) { r.resolu = true; return r; }

       while (!file.empty()) {
            if (Solver::arretDemande) break; 
            if (r.noeudsExplores > maxNodes) break;

            NodePtr actuel = file.top();
            file.pop();
            r.noeudsExplores++;

            for (int i = 0; i < 4; ++i) {
                MoveResult res = simulerMouvement(niveau, actuel->etat, directions[i]);

                if (res.valide) {
                    if (visites.find(res.nouvelEtat) == visites.end()) {
                        
                        bool mouvementInterdit = false;
                        if (res.aPousse) {
                            Position newBoxPos = {
                                res.nouvelEtat.positionJoueur.x + dx[i],
                                res.nouvelEtat.positionJoueur.y + dy[i]
                            };                            
                            // SafeMap
                            if (!isSafeGrid[newBoxPos.y * w + newBoxPos.x]) mouvementInterdit = true;
                            
                            // Coins statiques
                            else if (staticDeadlocks[newBoxPos.y][newBoxPos.x]) mouvementInterdit = true;

                            else if (Deadlock::freezeDeadlockGlobal(niveau, res.nouvelEtat)) mouvementInterdit = true;

                            // Carré 2x2 local
                            else if (Deadlock::estDeadlock2x2(niveau, res.nouvelEtat, newBoxPos)) mouvementInterdit = true;

                            if (!mouvementInterdit && Deadlock::estBloque(niveau, res.nouvelEtat)) {
                                mouvementInterdit = true;
                            }
                        }
                        if (mouvementInterdit) continue;

                        // Victoire 
                        if (estGagne(res.nouvelEtat)) {
                            std::vector<Direction> cheminFinal;
                            cheminFinal.push_back(directions[i]);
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
                        suivant->sequenceActions = {directions[i]}; 
                        
                        suivant->cout_h = calculerHeuristique(res.nouvelEtat);
                        suivant->cout_g = actuel->cout_g + 1;
                        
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

