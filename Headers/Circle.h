#ifndef MINILIB_CIRCLE_H
#define MINILIB_CIRCLE_H
#include <glad/glad.h>
#include <vector>
#include "Color.h"
#include "Point.h"


class Circle {
public:
    float radius = 0.0f;
    Point center = {0.0f, 0.0f};
    Color color = Color(0, 0, 0);
    std::vector<float> vertices = {};
    int segments = 64;

    Circle(float radius, Point center, Color color);
};

class CircleRenderer {
    GLuint VAO, VBO;

public:
    CircleRenderer();
    ~CircleRenderer();
    void draw(const Circle *circle, GLuint colorID);
};


#endif //MINILIB_CIRCLE_H