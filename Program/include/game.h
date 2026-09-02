#ifndef GAME_H
#define GAME_H

#include "maze.h"
#include "player.h"
#include "graphics.h"

class Game {
public:
    Game(int size): _maze(Maze(size)), _player(Player()) {

        //TODO
    }
  
   /* shoot_frame(){
        _maze;
    }*/

private:
    Player _player;
    Maze _maze;
};

#endif