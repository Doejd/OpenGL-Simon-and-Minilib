#include "../Headers/Polygon.h"

Polygon::Polygon(const std::vector<Point> &points, const Color col = Color(255, 255, 255)) {
    this->vertices = points;
    this->color = col;

    this->indices.reserve(points.size());

    if (vertices.size() < 3) throw std::runtime_error("Polygon received less than 3 points therefore not a valid polygon");

    for (size_t i{1}; i < vertices.size() - 1; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i+1);
    }
}

PolygonRenderer::PolygonRenderer() {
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

PolygonRenderer::~PolygonRenderer() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void PolygonRenderer::draw(const Polygon *polygon, GLuint colorID) {
    if (polygon->vertices.size() < 3 ) return;

    std::vector<float> glVertices;
    for (const auto& p : polygon->vertices) {
        glVertices.push_back(p.x);
        glVertices.push_back(p.y);
        glVertices.push_back(0.0f); // Z - since we're working in 2D
    }

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, glVertices.size() * sizeof(float), glVertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, polygon->indices.size() * sizeof(GLuint), polygon->indices.data(), GL_STATIC_DRAW);

    glUniform4f(colorID, polygon->color.r, polygon->color.g, polygon->color.b, polygon->color.a);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(polygon->indices.size()), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
}