#ifndef MINILIB_TRIANGLE_H
#define MINILIB_TRIANGLE_H
#include <glad/glad.h>
#include "Point.h"
#include "Color.h"
#include <vector>

class Polygon {
public:
    std::vector<Point> vertices = {};
    std::vector<GLuint> indices = {};
    Color color = Color(255, 255, 255);

    Polygon(const std::vector<Point> &points, Color col);
};

class PolygonRenderer {
    GLuint VAO, VBO, EBO;

public:
    PolygonRenderer();
    ~PolygonRenderer();
    void draw(const Polygon *polygon, GLuint colorID);

};



#endif //MINILIB_TRIANGLE_H