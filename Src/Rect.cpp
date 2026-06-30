#include "../Headers/Rect.h"

#include <vector>

Rect::Rect(float x, float y, float width, float height, const Color &color) {
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->color = color;
}

Rect::Rect(const Point *top_left_point, const Point *bottom_right_point, const Color &color) {
    this->x = top_left_point->x;
    this->y = top_left_point->y;
    this->width = bottom_right_point->x - top_left_point->x;
    this->height = bottom_right_point->y - top_left_point->y;
    this->color = color;
}

bool Rect::colliderect(const Rect *other) {
    bool overlapX = (this->x < other->x + other->width) && (this->x + this->width > other->x);;
    bool overlapY = (this->y < other->y + other->height) && (this->y + this->height > other->y);

    return overlapX && overlapY;
}

bool Rect::collidepoint(const Point *point) {
    bool overlapX = this->x < point->x && this->x + this->width > point->x;
    bool overlapY = this->y < point->y && this->y + this->height > point->y;

    return overlapX && overlapY;
}

RectRenderer::RectRenderer() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBindVertexArray(0);
}

RectRenderer::~RectRenderer() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void RectRenderer::draw(const Rect *rect, GLuint colorID) {
    std::vector<float> vertices = {
        rect->x, rect->y, 0.0f,
        rect->x + rect->width, rect->y, 0.0f,
        rect->x, rect->y + rect->height, 0.0f,
        rect->x + rect->width, rect->y + rect->height, 0.0f,
    };

    std::vector<GLuint> indices = {
        0, 1, 2,
        1, 2, 3
    };

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

    glUniform4f(colorID, rect->color.r, rect->color.g, rect->color.b, rect->color.a);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
}