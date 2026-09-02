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

double Maze::touching_depth(Point pos, Point ray){
    double x1 = pos.x_pos();
    double y1 = pos.y_pos();
    double x2 = ray.x_pos();
    double y2 = ray.y_pos();

    bool x_wall_found = false;
    bool y_wall_found = false;

    double a = y1 - y2;
    if(a == 0) a = EPSILON;
    double b = x2 - x1;
    if(b == 0) b = EPSILON;
    double c = -a * x1 - b * y1;

    Point x_touch;
    Point y_touch;

    double y;
    double x;

    for(int i = floor(x1) + (x1 < x2); (i < _size) && (i >= 0); i += (x1 < x2)? 1 : -1){
        y = -(a*i + c)/b;
        if((Point(i, y) - pos).length() > VIEW_RANGE) {
            break;
        }

        if(_x_walls[i].touched(y)){
            x_wall_found = true;
            x_touch = Point(i, y) - pos;
            break;
        }
    }

    for(int i = floor(y1) + (y1 < y2); (i < _size) && (i >= 0); i += (y1 < y2)? 1 : -1){
        x = -(b*i + c)/a;
        if((Point(x, i) - pos).length() > VIEW_RANGE) {
            break;
        }

        if(_y_walls[i].touched(x)){
            y_wall_found = true;
            y_touch = Point(x, i) - pos;
            break;
        }
    }

    double res = MAXFLOAT;
    if(x_wall_found || y_wall_found){
        if(x_wall_found) res = std::min(res, x_touch.length());
        if(y_wall_found) res = std::min(res, y_touch.length());
        return res;
    }
    else
    return -1;
}