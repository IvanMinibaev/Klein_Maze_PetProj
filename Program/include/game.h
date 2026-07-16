#ifndef GAME_H
#define GAME_H

#include "maze.h"
#include "player.h"

class Game {
public:
    Game(int size){
        _player = Player();
        _maze = Maze(size);
        //TODO
    }

private:
    Player _player;
    Maze _maze;
};

#endif