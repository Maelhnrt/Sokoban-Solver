#include "../include/Level.h"
#include <cstddef> 

namespace sokoban {

    Level::Level()
        : w_(0), h_(0) {}

    Level::Level(int width, int height)
        : w_(width),
          h_(height),
          walls_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), false),
          goals_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), false),
          floor_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), false) {}

    int Level::getWidth() const {
        return w_;
    }

    int Level::getHeight() const {
        return h_;
    }

    bool Level::inBounds(Position p) const {
        return p.x >= 0 && p.x < w_ && p.y >= 0 && p.y < h_;
    }

    int Level::index(Position p) const {
        return p.y * w_ + p.x;
    }

    bool Level::isWall(Position p) const {
        return walls_[static_cast<std::size_t>(index(p))];
    }

    bool Level::isGoal(Position p) const {
        return goals_[static_cast<std::size_t>(index(p))];
    }

    bool Level::isFloor(Position p) const {
        return floor_[static_cast<std::size_t>(index(p))];
    }

    void Level::setWall(Position p, bool value) {
        walls_[static_cast<std::size_t>(index(p))] = value;
    }

    void Level::setGoal(Position p, bool value) {
        goals_[static_cast<std::size_t>(index(p))] = value;
    }

    void Level::setFloor(Position p, bool value) {
        floor_[static_cast<std::size_t>(index(p))] = value;
    }

} // namespace sokoban