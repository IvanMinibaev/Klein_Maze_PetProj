class Point{
public:
    Point(): _x(0), _y(0) {};
    Point(int x, int y): _x(x), _y(y) {};

    Point operator+ (const Point& other) const {return Point(this->_x + other._x, this->_y + other._y); }
    bool operator== (const Point& other) const {return (this->_x == other._x) && (this->_y == other._y);}
    int x_pos() {return _x;}
    int y_pos() {return _y;}

private:
    int _x;
    int _y;

};