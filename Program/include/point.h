#ifndef POINT_H
#define POINT_H

#include <cmath>

class Point{
public:
    Point(): _x(0), _y(0) {};
    Point(double x, double y): _x(x), _y(y) {};
    Point(const Point& other): _x(other._x), _y(other._y){};

    Point operator+ (const Point& other) const {return Point(this->_x + other._x, this->_y + other._y); }
    Point operator- (const Point& other) const {return Point(-(this->_x) + other._x, -(this->_y) + other._y); }
    double operator^ (const Point& other) const {return this->_x * other._x + this->_y * other._y; }
    bool operator== (const Point& other) const {return (this->_x == other._x) && (this->_y == other._y); }
    Point operator* (const Point& other) const {
      return Point(this->_x * other._x - this->_y * other._y, this->_x * other._y + this->_y * other._x); 
    }
    
    double length() const {return sqrt((*this) ^ (*this)); }
    Point conjure() const {return Point(this->_x, -this->_y); }
    Point norm() const {return Point(_x / length(), _y / length()); }
    double x_pos() {return _x;}
    double y_pos() {return _y;}

private:
    double _x;
    double _y;

};

Point operator*(Point& point, double scalar){ return Point(scalar * point.x_pos(), scalar * point.y_pos()); }
Point operator*(double scalar, Point& point){ return Point(scalar * point.x_pos(), scalar * point.y_pos()); }
Point operator/(Point& point, double scalar){ return Point(point.x_pos() / scalar, point.y_pos() / scalar); }

#endif