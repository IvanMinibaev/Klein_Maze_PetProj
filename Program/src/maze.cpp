#include "maze.h"

#include <numeric>
#include <vector>
#include <random>
#include <algorithm>

enum Direction {
    UP, DOWN, RIGHT, LEFT
};

void Maze::dfs_step(int x, int y, std::vector<std::vector<bool>>& visited){
    if(! visited[x][y])
    {
        visited[x][y] = 1;

        std::vector<Direction> ord = {Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT};

        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(ord.begin(), ord.end(), gen);

        for (auto dir : ord)
        {
            if(dir == Direction::UP){
                _x_walls[y][x] = 0;
                dfs_step(x, y > 0? y - 1 : _size - 1, visited);

            } else if(dir == Direction::DOWN){
                _x_walls[(y + 1) % _size][x] = 0;
                dfs_step(x, (y + 1) % _size, visited);

            } else if(dir == Direction::LEFT){
                _y_walls[x][y] = 0;
                dfs_step(x > 0? x - 1 : _size - 1, y, visited);

            } else{
                _y_walls[(x + 1) % _size][y] = 0;
                dfs_step((x + 1) % _size, y, visited);

            }
        }
    }
    
}

Maze::Maze(int size): _size(size){

    _x_walls = std::vector<Wall>(size, Wall(size));
    _y_walls = std::vector<Wall>(size, Wall(size));

    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, 0));

    dfs_step(0, 0, visited);

}