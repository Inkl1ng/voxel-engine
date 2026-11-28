#include "meshing.hpp"

#include <array>
#include <vector>

#include "Chunk.hpp"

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

auto mesh_cube() -> Mesh
{
    Mesh mesh {};
    glGenVertexArrays(1, &mesh.vao);
    glBindVertexArray(mesh.vao);

    std::vector<float> vertices;
    for (auto x : pos_x_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }
    for (auto x : pos_y_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }
    for (auto x : pos_z_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }
    for (auto x : neg_x_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }
    for (auto x : neg_y_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }
    for (auto x : neg_z_face) {
        vertices.push_back(x);
        ++mesh.vertex_count;
    }

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    return mesh;
}

auto mesh_chunk() -> Mesh
{
    return Mesh {};
}