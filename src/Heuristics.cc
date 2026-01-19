#include "../include/Heuristics.h"
#include <queue>
#include <limits>
#include <cmath>
#include <algorithm>

namespace sokoban {

    // ===============================================
    //      IMPLÉMENTATION ALGORITHME HONGROIS
    // ===============================================
    int Hungarian::solve(const std::vector<std::vector<int>>& costMatrix) {
        int n = costMatrix.size();
        if (n == 0) return 0;
        int m = costMatrix[0].size();

        std::vector<int> u(n+1, 0), v(m+1,0), p(m+1, 0), way(m+1, 0);

        for (int i = 1; i <= n; ++i) {
            p[0] = i;
            int j0 = 0;
            std::vector<int> minv(m + 1, std::numeric_limits<int>::max());
            std::vector<bool> used(m + 1, false);

            do {
                used[j0] = true;
                int i0 = p[j0];
                int delta = std::numeric_limits<int>::max();
                int j1 = 0;

                for (int j = 1; j <= m; ++j) {
                    if (!used[j]) {
                        int cur = costMatrix[i0 - 1][j - 1] - u[i0] - v[j];
                        if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                        if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                    }
                }
                
                for (int j = 0; j <= m; ++j) {
                    if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                    else minv[j] -= delta;
                }
                j0 = j1;
            } while (p[j0] != 0);
            
            do {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }
        return -v[0];
    }

    // ===============================================
    //            IMPLÉMENTATION HEURISTICS
    // ===============================================
    Heuristics::DistanceMap Heuristics::precalculerDistances(const Level& niveau) {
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

    std::vector<Heuristics::DistanceMap> Heuristics::precalculerDistancesVersButs(const Level& niveau) {
        std::vector<DistanceMap> maps;
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (niveau.isGoal({x, y})) {
                    DistanceMap dMap(h, std::vector<int>(w, 10000)); // 10000 = Infini
                    std::queue<Position> q;
                    
                    dMap[y][x] = 0;
                    q.push({x, y});
                    
                    int dx[] = {0, 0, -1, 1};
                    int dy[] = {-1, 1, 0, 0};
                    
                    while (!q.empty()) {
                        Position curr = q.front();
                        q.pop();
                        int dist = dMap[curr.y][curr.x];
                        
                        for (int i = 0; i < 4; ++i) {
                            Position next = {curr.x + dx[i], curr.y + dy[i]};
                            if (niveau.inBounds(next) && !niveau.isWall(next)) {
                                if (dMap[next.y][next.x] == 10000) {
                                    dMap[next.y][next.x] = dist + 1;
                                    q.push(next);
                                }
                            }
                        }
                    }
                    maps.push_back(dMap);
                }
            }
        }
        return maps;
    }

    



    int Heuristics::scoreHungarian(const Etat& e, const std::vector<DistanceMap>& distToGoals) {
        // Copie des positions dans un vecteur pour l'accès indexé
        std::vector<Position> caisses(e.positionCaisse.begin(), e.positionCaisse.end());
        int n = caisses.size();
        int m = distToGoals.size();
        
        if (n == 0) return 0;

        // Construction de la matrice de coûts
        // costMatrix[i][j] = distance de la caisse i vers le but j
        std::vector<std::vector<int>> costMatrix(n, std::vector<int>(m));

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int d = distToGoals[j][caisses[i].y][caisses[i].x];
                // Si inatteignable (10000), on met un coût très élevé
                costMatrix[i][j] = (d >= 10000) ? 100000 : d;
            }
        }

        return Hungarian::solve(costMatrix);
    }

    int Heuristics::hManhattanWall(const Etat& e, const DistanceMap& dMap) {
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

    int Heuristics::hManhattanWallPlayer(const Etat& e, const DistanceMap& dMap) {
        int h_boxes = 0;
        int h = dMap.size();
        if (h == 0) return 0;
        int w = dMap[0].size();

        for (const auto& box : e.positionCaisse) {
            if (box.x < 0 || box.x >= w || box.y < 0 || box.y >= h) return 100000;
            
            int d = dMap[box.y][box.x];
            if (d == -1) return 100000;
            
            h_boxes += d;
        }

        int min_dist_player = 10000;
        if (h_boxes == 0) {
            min_dist_player = 0;
        } else {
            for (const auto& c : e.positionCaisse) {
                int d = std::abs(e.positionJoueur.x - c.x) + std::abs(e.positionJoueur.y - c.y);
                if (d < min_dist_player) min_dist_player = d;
            }
            if (min_dist_player == 10000) min_dist_player = 0;
        }
        return h_boxes + min_dist_player;
    }

    std::vector<Position> Heuristics::getGoalPositionsInMapsOrder(const Level& niveau) {
        std::vector<Position> goals;

        int w = niveau.getWidth();
        int h = niveau.getHeight();

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (niveau.isGoal({x, y})) {
                    goals.push_back({x, y});
                }
            }
        }
        return goals;
    }

    bool Heuristics::hasPerfectGoalMatching(const Etat& e, const std::vector<DistanceMap>& distToGoals) {
        const int INF = 10000;

        std::vector<Position> boxes(e.positionCaisse.begin(), e.positionCaisse.end());
        int n = (int)boxes.size();
        int m = (int)distToGoals.size();

        if (n == 0) return true;
        if (m < n) return false;

        HopcroftKarp hk(n, m);

        for (int i = 0; i < n; ++i) {
            const auto& b = boxes[i];

            for (int j = 0; j < m; ++j) {
                if (distToGoals[j][b.y][b.x] < INF) {
                    hk.addEdge(i, j);
                }
            }

            // Prune immédiat : une caisse n'a aucun objectif atteignable
            if (hk.degreeLeft(i) == 0) return false;
        }

        return hk.maxMatching() == n;
    }

    int Heuristics::minDistToAnyGoal(const std::vector<sokoban::Heuristics::DistanceMap>& maps,
                                   const sokoban::Position& p) {
        int best = 10000;
        for (const auto& m : maps) {
            best = std::min(best, m[p.y][p.x]);
        }
        return best;
    }

    int Heuristics::getOrganisePenalty(const Level& niveau, const Etat& e) {
        int penalty = 0;
        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        for (const auto& box : e.positionCaisse) {
            if (!niveau.isGoal(box)) {
                for (int i = 0; i < 4; ++i) {
                    Position voisin = {box.x + dx[i], box.y + dy[i]};

                    if (e.positionCaisse.count(voisin) && !niveau.isGoal(voisin)) {
                        penalty = penalty + 2;
                    } else if (niveau.isWall(voisin)) {
                        penalty++;
                    }
                }
            }
        }

        return penalty;
    }


    HopcroftKarp::HopcroftKarp(int leftSize, int rightSize)
        : nL(leftSize), nR(rightSize),
          adj(leftSize),
          dist(leftSize, -1),
          matchL(leftSize, -1),
          matchR(rightSize, -1) {}

    void HopcroftKarp::addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    int HopcroftKarp::degreeLeft(int u) const {
        return (u >= 0 && u < nL) ? (int)adj[u].size() : 0;
    }

    bool HopcroftKarp::bfs() {
        std::queue<int> q;
        bool foundFreeRight = false;

        for (int u = 0; u < nL; ++u) {
            if (matchL[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int u2 = matchR[v];
                if (u2 == -1) {
                    foundFreeRight = true;
                } else if (dist[u2] == -1) {
                    dist[u2] = dist[u] + 1;
                    q.push(u2);
                }
            }
        }
        return foundFreeRight;
    }

    bool HopcroftKarp::dfs(int u) {
        for (int v : adj[u]) {
            int u2 = matchR[v];
            if (u2 == -1 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }

    int HopcroftKarp::maxMatching() {
        int matching = 0;
        while (bfs()) {
            for (int u = 0; u < nL; ++u) {
                if (matchL[u] == -1 && dfs(u)) {
                    matching++;
                }
            }
        }
        return matching;
    }

} // namespace sokoban