#ifndef MINILIB_POINT_H
#define MINILIB_POINT_H

struct Point {
    float x = 0.0f, y = 0.0f;
    Point(float _x, float _y) : x(_x), y(_y) {}
    Point(double _x, double _y) : x(static_cast<float>(_x)), y(static_cast<float>(_y)) {}
};

#endif //MINILIB_POINT_H