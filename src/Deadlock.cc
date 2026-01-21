#include "../include/Deadlock.h"
#include <queue>

namespace sokoban {

    struct PositionHash {
        std::size_t operator()(const sokoban::Position& p) const {
            return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1);
        }
    };

    // =========================================================
    //                  SAFEMAP (BFS INVERSÉ)
    // =========================================================
    std::vector<bool> Deadlock::construireSafeMap(const Level& niveau) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        std::vector<bool> isSafe(w * h, false);
        std::queue<Position> q;

        // 1. Les buts sont sûrs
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

        // 2. On tire les caisses en arrière
        while(!q.empty()) {
            Position box = q.front();
            q.pop();

            for(int i=0; i<4; ++i) {
                Position prevBox = {box.x + dx[i], box.y + dy[i]};
                Position pullerPos = {box.x + 2*dx[i], box.y + 2*dy[i]};

                if (!niveau.inBounds(prevBox) || niveau.isWall(prevBox)) continue;
                if (isSafe[prevBox.y*w+prevBox.x]) continue; 
                if (!niveau.inBounds(pullerPos) || niveau.isWall(pullerPos)) continue;

                isSafe[prevBox.y*w+prevBox.x] = true;
                q.push(prevBox);
            }
        }
        return isSafe;
    }

    // =========================================================
    //              DEADLOCKS STATIQUES (COINS)
    // =========================================================
    std::vector<std::vector<bool>> Deadlock::construireDeadlockMap(const Level& niveau) {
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

    bool Deadlock::isCornerDeadlock(const Level& niveau, Position p) {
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

    bool Deadlock::isWallDeadlock(const Level& niveau, const Etat& e, Position p) {
        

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

        
        int dx[] = {0, 0, -1, 1}; // {2, 3} = changement en x
        int dy[] = {-1, 1, 0, 0}; // {0, 1} = changement en y

        for (int i = 0; i < 4; ++i) {
            Position murDir = {p.x + dx[i], p.y + dy[i]};

            if (niveau.isWall(murDir)) {
                std::vector<int> axeVoisins;

                if (dx[i] == 0) axeVoisins = {2, 3}; // pour le dx et dy
                else axeVoisins = {0, 1};

                for (int j : axeVoisins) {
                    Position voisin = {p.x + dx[j], p.y + dy[j]};

                    if (e.positionCaisse.count(voisin)) {
                        Position murVoisin = {voisin.x + dx[i], voisin.y + dy[i]};

                        if (niveau.isWall(murVoisin)) {
                            if (!niveau.isGoal(p) && !niveau.isGoal(voisin)) {
                                return true;
                            }
                        }
                    }
                }
            }
        }

        if (niveau.isGoal(p)) return false; 
        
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


    // =========================================================
    //    DEADLOCK DYNAMIQUE 2x2 (POUR A*)
    // =========================================================
    bool Deadlock::estDeadlock2x2(const Level& niveau, const Etat& e, Position p) {
        int x = p.x; int y = p.y;
        
        // On vérifie les 4 carrés adjacents à la position p
        int checkX[] = {x-1, x, x-1, x};
        int checkY[] = {y-1, y-1, y, y};

        auto estObs = [&](Position pos) {
            return niveau.isWall(pos) || e.positionCaisse.count(pos);
        };

        for(int k=0; k<4; ++k) {
            Position p0 = {checkX[k], checkY[k]};
            Position p1 = {checkX[k]+1, checkY[k]};
            Position p2 = {checkX[k], checkY[k]+1};
            Position p3 = {checkX[k]+1, checkY[k]+1};

            // Si le carré 2x2 est entièrement rempli d'obstacles
            if(estObs(p0) && estObs(p1) && estObs(p2) && estObs(p3)) {
                
                // Si l'une des positions bloquées contient une caisse qui n'est pas sur un but -> DEADLOCK
                auto estCaisseMorte = [&](Position pos) {
                    return e.positionCaisse.count(pos) && !niveau.isGoal(pos);
                };

                if(estCaisseMorte(p0) || estCaisseMorte(p1) || estCaisseMorte(p2) || estCaisseMorte(p3)) {
                    return true;
                }
            }
        }
        return false;
    }

    // =========================================================
    //    DEADLOCK GÉNÉRIQUE (POUR BFS/GREEDY)
    // =========================================================
    bool Deadlock::estBloque(const Level& niveau, const Etat& e) {
        for (const auto& c : e.positionCaisse) {
            if (isCornerDeadlock(niveau, c)) return true;

            if (Deadlock::isWallDeadlock(niveau, e, c)) return true;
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

    bool Deadlock::freezeDeadlockGlobal(const Level& niveau, const Etat& e) {
        std::unordered_set<Position, PositionHash> frozenBoxes;

        auto isFrozenObstacle = [&](Position p) {
            return niveau.isWall(p) || frozenBoxes.count(p);
        };

        bool changement = true;

        do {
            changement = false;
            for (const auto& c : e.positionCaisse) {
                bool blockL = isFrozenObstacle({c.x - 1, c.y});
                bool blockR = isFrozenObstacle({c.x + 1, c.y});
                bool blockU = isFrozenObstacle({c.x, c.y - 1});
                bool blockD = isFrozenObstacle({c.x, c.y + 1});

                bool stuckH = blockL && blockR;
                bool stuckV = blockU && blockD;

                if (stuckH && stuckV) {
                    if (!frozenBoxes.count(c)) {
                        frozenBoxes.insert(c);
                        changement = true;
                    }
                }
            }

        } while (changement);

        for (const auto& f : frozenBoxes) {
            if (!niveau.isGoal(f)) return true;
        }

        return false;
    }

    bool Deadlock::isCorridorDeadlock(const Level& niveau, const Etat& e, Position p) {
        int w = niveau.getWidth();
        int h = niveau.getHeight();
        
        // Vérifie si la caisse est dans un couloir horizontal ou vertical
        bool horizontalCorridor = (niveau.isWall({p.x, p.y - 1}) && 
                                niveau.isWall({p.x, p.y + 1}));
        bool verticalCorridor = (niveau.isWall({p.x - 1, p.y}) && 
                                niveau.isWall({p.x + 1, p.y}));
        
        if (!horizontalCorridor && !verticalCorridor)
            return false;
        
        // Si dans un couloir horizontal
        if (horizontalCorridor) {
            bool leftExit = false;
            for (int x = p.x - 1; x >= 0; x--) {
                if (niveau.isWall({x, p.y})) break;
                if (e.positionCaisse.count({x, p.y})) break;
                if (niveau.isGoal({x, p.y})) return false; // But trouvé
                if (!niveau.isWall({x, p.y - 1}) || !niveau.isWall({x, p.y + 1})) {
                    leftExit = true;
                    break;
                }
            }
            
            bool rightExit = false;
            for (int x = p.x + 1; x < w; x++) {
                if (niveau.isWall({x, p.y})) break;
                if (e.positionCaisse.count({x, p.y})) break;
                if (niveau.isGoal({x, p.y})) return false;
                if (!niveau.isWall({x, p.y - 1}) || !niveau.isWall({x, p.y + 1})) {
                    rightExit = true;
                    break;
                }
            }
            
            return !leftExit && !rightExit;
        }
        
        // Si dans un couloir vertical
        if (verticalCorridor) {
            bool topExit = false;
            for (int y = p.y - 1; y >= 0; y--) {
                if (niveau.isWall({p.x, y})) break;
                if (e.positionCaisse.count({p.x, y})) break;
                if (niveau.isGoal({p.x, y})) return false;
                if (!niveau.isWall({p.x - 1, y}) || !niveau.isWall({p.x + 1, y})) {
                    topExit = true;
                    break;
                }
            }
            
            bool bottomExit = false;
            for (int y = p.y + 1; y < h; y++) {
                if (niveau.isWall({p.x, y})) break;
                if (e.positionCaisse.count({p.x, y})) break;
                if (niveau.isGoal({p.x, y})) return false;
                if (!niveau.isWall({p.x - 1, y}) || !niveau.isWall({p.x + 1, y})) {
                    bottomExit = true;
                    break;
                }
            }
            
            return !topExit && !bottomExit;
        }
        
        return false;
    }


    


} // namespace sokoban