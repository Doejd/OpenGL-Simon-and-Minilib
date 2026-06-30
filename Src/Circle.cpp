#include "../Headers/Circle.h"

#include <cmath>

Circle::Circle(float radius, Point center, Color color) : radius(radius), center(center), color(color) {
    vertices.push_back(center.x);
    vertices.push_back(center.y);
    vertices.push_back(0.0f);

    for (int i{0}; i <= segments; i++) {
        float theta = 2.0f * 3.14159265359f * float(i) / float(segments);
        float x = radius * cosf(theta) + center.x;
        float y = radius * sinf(theta) + center.y;

        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(0.0f); // Z - since we're working in 2D
    }

}

CircleRenderer::CircleRenderer() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

CircleRenderer::~CircleRenderer() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void CircleRenderer::draw(const Circle *circle, GLuint colorID) {
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, circle->vertices.size() * sizeof(float), circle->vertices.data(), GL_STATIC_DRAW);

    glUniform4f(colorID, circle->color.r, circle->color.g, circle->color.b, circle->color.a);
    glDrawArrays(GL_TRIANGLE_FAN, 0, circle->segments + 2);

    glBindVertexArray(0);
}
