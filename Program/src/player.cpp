#include "player.h"

Player::Player(double x, double y): _dir(Point(0.0, 1.0)) {
    _pos = Point(x, y); 

    Point step = Point(0, -2*std::sin(FOV/2)/(RAY_AMOUNT - 1));

    _view_rays.push_back(Point(std::cos(FOV/2), std::sin(FOV/2)));
    for(int i = 1; i < RAY_AMOUNT; i++){
        _view_rays.push_back((_view_rays[0] - (step * i)).norm());
    }

}