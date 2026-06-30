#ifndef MINILIB_RECT_H
#define MINILIB_RECT_H
#include <glad/glad.h>
#include <vector>
#include "Point.h"
#include "Color.h"

class Rect {
public:
    float x = 0.0f, y = 0.0f, width = 0.0f, height = 0.0f;
    Color color = Color(255, 255, 255);
    Rect(float x, float y, float width, float height, const Color &color);
    Rect(const Point *top_left_point, const Point *bottom_right_point, const Color &color);
    bool colliderect(const Rect *other);
    bool collidepoint(const Point *point);
};

class RectRenderer {
    GLuint VAO, VBO, EBO;
    public:
    RectRenderer();
    ~RectRenderer();
    void draw(const Rect *rect, GLuint colorID);

};

#endif //MINILIB_RECT_H