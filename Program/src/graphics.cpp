#include "graphics.h"
#include <algorithm>
#include <cmath>

void Graphics::render(std::vector<double> ray_depths){

    //TODO if vetor_size != screen width !!!!remake formula, though correct
    double h;

    for(int i = 0; i < _width; i++){
        if(ray_depths[i] > 0)
        {
            h = 1 - std::max(0.0, (1 - 1/ray_depths[i]));
            draw_wall(i, h);
        }
    }

}

void Graphics::draw_wall(int x, double h){

    int wall_height = static_cast<int>(h * _height / 2);

    for(int y = _height / 2 - wall_height; y < _height / 2 + wall_height; y++){
        _buffer[y * _width + x] = CLR_WALL;
    }
}

void Graphics::create_buffer(){

    for(int i = 0; i < (_width + _height) / 2; i++){
        _buffer[i] = CLR_AIR;
    }

    for(int i = (_width + _height) / 2; i < _width * _height; i++){
        _buffer[i] = CLR_GRASS;
    }
};