#include "render.hpp"

#include <algorithm>
#include <array>
#include <vector>

constexpr std::array<float, 18> pos_x_face = {
    1.0f, 0.0f, 1.0f, // BL
    1.0f, 0.0f, 0.0f, // BR
    1.0f, 1.0f, 0.0f, // TR

    1.0f, 0.0f, 1.0f, // BL
    1.0f, 1.0f, 0.0f, // TR
    1.0f, 1.0f, 1.0f, // TL
};
constexpr std::array<float, 18> neg_x_face = {
    0.0f, 0.0f, 0.0f, // BL
    0.0f, 0.0f, 1.0f, // BR
    0.0f, 1.0f, 1.0f, // TR

    0.0f, 0.0f, 0.0f, // BL
    0.0f, 1.0f, 1.0f, // TR
    0.0f, 1.0f, 0.0f, // TL
};
constexpr std::array<float, 18> pos_y_face = {
    0.0f, 1.0f, 0.0f, // BL
    0.0f, 1.0f, 1.0f, // BR
    1.0f, 1.0f, 1.0f, // TR

    0.0f, 1.0f, 0.0f, // BL
    1.0f, 1.0f, 1.0f, // TR
    1.0f, 1.0f, 0.0f, // TL
};
constexpr std::array<float, 18> neg_y_face = {
    0.0f, 0.0f, 1.0f, // BL
    0.0f, 0.0f, 0.0f, // BR
    1.0f, 0.0f, 0.0f, // TR

    0.0f, 0.0f, 1.0f, // BL
    1.0f, 0.0f, 0.0f, // TR
    1.0f, 0.0f, 1.0f, // TL
};
constexpr std::array<float, 18> pos_z_face = {
    0.0f, 0.0f, 1.0f, // BL
    1.0f, 0.0f, 1.0f, // BR
    1.0f, 1.0f, 1.0f, // TR

    0.0f, 0.0f, 1.0f, // BL
    1.0f, 1.0f, 1.0f, // TR
    0.0f, 1.0f, 1.0f, // TL
};
constexpr std::array<float, 18> neg_z_face = {
    1.0f, 0.0f, 0.0f, // BL
    0.0f, 0.0f, 0.0f, // BR
    0.0f, 1.0f, 0.0f, // TR

    1.0f, 0.0f, 0.0f, // BL
    0.0f, 1.0f, 0.0f, // TR
    1.0f, 1.0f, 0.0f, // TL
};

auto mesh_cube() -> Render_object
{
    Render_object render_object {};
    glGenVertexArrays(1, &render_object.VAO);
    glBindVertexArray(render_object.VAO);

    std::vector<float> vertices;
    for (auto x : pos_x_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }
    for (auto x : pos_y_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }
    for (auto x : pos_z_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }
    for (auto x : neg_x_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }
    for (auto x : neg_y_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }
    for (auto x : neg_z_face) {
        vertices.push_back(x);
        ++render_object.vertex_count;
    }

    glGenBuffers(1, &render_object.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, render_object.VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    return render_object;
}