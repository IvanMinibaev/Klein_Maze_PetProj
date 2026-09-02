#ifndef MAZE_H
#define MAZE_H

#include "point.h"
#include <vector>
#include <cmath>

class Wall{
public:
    Wall(int length){
        _has_door.assign(length, 1);
    }

    char& operator[] (int d){
        return _has_door[d];
    }

    bool touched(double d){
        //d check?
        return _has_door[static_cast<int>(floor(d))];
    }

private:
    std::vector<char> _has_door;
};

class Maze
{
public:
    Maze(int size);

    double touching_depth(Point pos, Point ray);

private:
    void dfs_step(int x, int y, std::vector<std::vector<bool>>& visited);
    int _size;
    std::vector<Wall> _x_walls;
    std::vector<Wall> _y_walls;

    const double VIEW_RANGE = 5;
    const double EPSILON = 0.000001;
};

#endif