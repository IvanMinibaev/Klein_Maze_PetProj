#ifndef MAZE_H
#define MAZE_H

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

    char touched(double d){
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

private:
    void dfs_step(int x, int y, std::vector<std::vector<bool>>& visited);
    int _size;
    std::vector<Wall> _x_walls;
    std::vector<Wall> _y_walls;
};

#endif