#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "game.h"
#include "../minifb/include/MiniFB.h"
#include <cstdint>

class Graphics
{
public:
    Graphics(Maze& maze, int width, int height, mfb_window* window): 
    _maze(&maze), _width(width), _height(height), _window(window) {  
        _buffer = new uint32_t[width * height];
        create_buffer();
    };

    Graphics(int width, int height){
        _buffer = new uint32_t[width * height];
        create_buffer();

        _maze = new Maze(20);
    };

    void create_buffer();

    void render(std::vector<double> ray_depths);

    void draw_wall(int i, double h);

    void update() {}

    uint32_t* buffer(){
        return _buffer;
    }

private:
Maze* _maze;
int _width;
int _height;
mfb_window* _window;
std::vector<double> ray_distances;
uint32_t *_buffer;

 
const int32_t CLR_WALL = 0xFFC8C0B8;
const int32_t CLR_GRASS = 0xFF00BB00;
const int32_t CLR_AIR = 0xFF0000BB;

};

#endif