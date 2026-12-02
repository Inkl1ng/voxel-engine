#include "meshing.hpp"

#include <array>
#include <bitset>
#include <vector>
#include <algorithm>

#include <glad/glad.h>

#include "Chunk.hpp"

namespace {
    enum class Face_direction {
        pos_x,
        pos_y,
        pos_z,
        neg_x,
        neg_y,
        neg_z
    };

    constexpr std::array<Face_direction, 6> face_directions = {
        Face_direction::pos_x,
        Face_direction::pos_y,
        Face_direction::pos_z,
        Face_direction::neg_x,
        Face_direction::neg_y,
        Face_direction::neg_z
    };

    struct Cube_vertex {
        glm::vec3 pos;
    };

    constexpr int vertices_per_face{ 4 };
    constexpr int indices_per_face{ 6 };
    constexpr int faces_per_cube{ 6 };
    constexpr std::array<std::array<Cube_vertex, vertices_per_face>, faces_per_cube> cube_faces{ {
            //               positions
            { // pos x face
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f } }, // top left     index 3
            },
            { // pos y face
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f } }, // top left     index 3
            },
            { // pos z face
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f } }, // top left     index 3
            },
            { // neg x face
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f } }, // top left     index 3
            },
            { // neg y face
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f } }, // top left     index 3
            },
            { // neg z face
                Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f } }, // bottom left  index 0
                Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f } }, // bottom right index 1
                Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f } }, // top right    index 2
                Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f } }, // top left     index 3
            }
        } };

    void add_face_vertices(std::vector<Cube_vertex>& vertices,
                           Face_direction direction,
                           glm::ivec3 position,
                           glm::ivec3 size)
    {
        const auto direction_index{ static_cast<int>(direction) };
        const auto add_vertex = [&vertices, position, size](const Cube_vertex& c) {
            vertices.push_back(c);
            vertices.back().pos *= size;
            vertices.back().pos += position;
        };
        std::ranges::for_each(cube_faces[direction_index], add_vertex);
    }
}

auto create_shared_cube_ebo() -> GLuint
{
    constexpr int indices_per_cube{ 6 };
    constexpr int max_individual_cubes_per_chunk{ blocks_per_chunk / 2 };
    constexpr int max_possible_indices{ indices_per_cube * max_individual_cubes_per_chunk };
    std::vector<GLuint> indices(max_possible_indices);
    std::array<GLuint, 6> pattern{ 0, 1, 2, 0, 2, 3 };
    for (int i{ 0 }; i < max_possible_indices; ++i) {
        indices[i] = pattern[i % 6] + (4 * (i / 6));
    }

    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 sizeof(GLuint) * indices.size(),
                 indices.data(),
                 GL_STATIC_DRAW);
    return ebo;
}

auto mesh_cube(GLuint ebo) -> Mesh
{
    Mesh mesh {};
    std::vector<Cube_vertex> vertices;
    for (auto direction : face_directions) {
        add_face_vertices(vertices, direction, glm::ivec3{ 0, 0, 0 }, glm::ivec3{ 1, 1, 1 });
        mesh.index_count += indices_per_face;
    }

    glGenVertexArrays(1, &mesh.vao);
    glBindVertexArray(mesh.vao);

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(Cube_vertex) * vertices.size(),
                 vertices.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    return mesh;
}

auto mesh_chunk(const Chunk& chunk) -> Mesh
{
    Mesh mesh { };

    return mesh;
}
