#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <cmath>
#include "point.h"

enum Movement{
    BACK, FORWARD
};

enum Rotation{
    LEFT, RIGHT
};

class Player{
public:

    Player() { Player(0, 0); }
    Player(double x, double y);
    
    void move_forward(Movement movement) {
        if(_vel < 0){
            stop();
        }
        else{
            _vel = std::min(MAX_SPEED, _vel + total_acceleration(movement));
            _pos = _pos + _vel * _dir;
        }
    }

    void move_back(Movement movement) {
        if(_vel > 0){
            stop();
        }
        else{
            _vel = std::max(-MAX_SPEED, _vel - total_acceleration(movement));
            _pos = _pos + _vel * _dir;
        }
    }

    void stop() {
        _vel = _vel >std::max(0.0, _vel - BREAK);
        _pos = _pos + _vel * _dir;
    }

    void rotate(Rotation rotation) {
        Point r = total_rotation(rotation);
        _dir = _dir * r;

        for(int i = 0; i < RAY_AMOUNT; i++){
            _view_rays[i] = _view_rays[i] * r;
        }
    }

private:
    Point _pos;
    double _vel = 0;
    Point _dir;
    std::vector<Point> _view_rays;

    double total_acceleration(Movement e) {return (e == Movement::FORWARD)? ACCELERATION : -ACCELERATION; }
    Point total_rotation(Rotation e) {return (e == Rotation::LEFT)? BASIC_ROTATION : BASIC_ROTATION.conjure(); }

    const double BREAK = 0.15;
    const double ACCELERATION = 0.05;
    const double MAX_SPEED = 0.3;
    const double ROTATION_ANGLE = std::acos(-1)/36.0;
    const Point BASIC_ROTATION = Point(std::cos(ROTATION_ANGLE), std::sin(ROTATION_ANGLE)); 
    const int RAY_AMOUNT = 720;
    const double FOV = std::acos(-1)/2;
    const double VIEW_DIST = 4;
    
    


};

#endif