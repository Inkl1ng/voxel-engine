#include "meshing.hpp"

#include <array>
#include <bitset>
#include <cassert>
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Block.hpp"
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
        glm::vec2 texture_coords;
    };

    constexpr int vertices_per_face{ 4 };
    constexpr int indices_per_face{ 6 };
    constexpr int faces_per_cube{ 6 };
    constexpr std::array<std::array<Cube_vertex, vertices_per_face>, faces_per_cube> cube_faces{ {
        //               positions
        { // pos x face
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        },
        { // pos y face
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        },
        { // pos z face
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 1.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        },
        { // neg x face
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 1.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        },
        { // neg y face
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 1.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 1.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        },
        { // neg z face
            Cube_vertex{ glm::vec3{ 1.0f, 0.0f, 0.0f }, glm::vec2{ 0.0f, 0.0f } }, // bottom left  index 0
            Cube_vertex{ glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec2{ 1.0f, 0.0f } }, // bottom right index 1
            Cube_vertex{ glm::vec3{ 0.0f, 1.0f, 0.0f }, glm::vec2{ 1.0f, 1.0f } }, // top right    index 2
            Cube_vertex{ glm::vec3{ 1.0f, 1.0f, 0.0f }, glm::vec2{ 0.0f, 1.0f } }, // top left     index 3
        }
    } };

    void add_face_vertices(std::vector<Cube_vertex>& vertices,
                           glm::ivec3 position,
                           glm::ivec3 size)
    {
        for (auto direction : face_directions) {
            const auto direction_index{ static_cast<int>(direction) };

            for (const auto& vertex: cube_faces[direction_index]) {
                vertices.push_back(vertex);
                vertices.back().pos *= size;
                vertices.back().pos += position;

                // need to multiply texture coordinates to allow textures to repeat
                switch (direction) {
                case Face_direction::pos_x:
                case Face_direction::neg_x:
                    vertices.back().texture_coords.s *= size.z;
                    vertices.back().texture_coords.t *= size.y;
                    break;
                case Face_direction::pos_y:
                case Face_direction::neg_y:
                    vertices.back().texture_coords.s *= size.z;
                    vertices.back().texture_coords.t *= size.x;
                    break;
                case Face_direction::pos_z:
                case Face_direction::neg_z:
                    vertices.back().texture_coords.s *= size.x;
                    vertices.back().texture_coords.t *= size.y;
                    break;
                }
            }
        }
    }

    auto pos_to_index(glm::ivec3 pos) -> int
    {
        return (pos.x * chunk_size * chunk_size) + (pos.y * chunk_size) + pos.z;
    }

    auto pos_to_index(int x, int y, int z) -> int
    {
        return (x * chunk_size * chunk_size) + (y * chunk_size) + z;
    }

    auto can_expand(Face_direction dir,
                    const Chunk& chunk,
                    const std::bitset<blocks_per_chunk>& visited,
                    glm::ivec3 pos,
                    glm::ivec3 size) -> bool
    {
        // note that each expansion direction has its ownn behavior
        // expansion is done in the order: x, z, y
        assert(dir == Face_direction::pos_x
               || dir == Face_direction::pos_y
               || dir == Face_direction::pos_z);
        auto is_valid = [pos, size, &chunk, &visited](glm::ivec3 new_pos) -> bool {
            const bool same_block_type{ chunk.get_block(pos) == chunk.get_block(new_pos) };
            const bool is_visited{ visited[pos_to_index(new_pos)] };

            return same_block_type && !is_visited;
        };

        if (dir == Face_direction::pos_x) {
            const int new_x{ pos.x + size.x + 1 };
            if (new_x >= chunk_size) {
                return false;
            }
            return is_valid(glm::ivec3{ new_x, pos.y, pos.z });
        }
        else if (dir == Face_direction::pos_z) {
            const int new_z{ pos.z + size.z + 1 };
            if (new_z >= chunk_size) {
                return false;
            }

            for (int x{ pos.x }; x < pos.x + size.x; ++x) {
                if (!is_valid(glm::ivec3{ x, pos.y, new_z })) {
                    return false;
                }
            }

            return true;
        }
        else { // dir == Face_direction::pos_y)
            const int new_y{ pos.y + size.y + 1 };
            if (new_y >= chunk_size) {
                return false;
            }

            for (int x{ pos.x }; x < pos.x + size.x; ++x) {
                for (int z{ pos.z }; z < pos.z + size.z; ++z) {
                    if (!is_valid(glm::ivec3{ x, new_y, z })) {
                        return false;
                    }
                }
            }
            return true;
        }
    }

    void mark_expansion(Face_direction dir,
                        std::bitset<blocks_per_chunk>& visited,
                        glm::ivec3 pos,
                        glm::ivec3 size) {
        assert(dir == Face_direction::pos_x
               || dir == Face_direction::pos_y
               || dir == Face_direction::pos_z);

        if (dir == Face_direction::pos_x) {
            visited[pos_to_index(pos + size)] = true;
        }
        else if (dir == Face_direction::pos_z) {
            for (int x{ pos.x }; x < pos.x + size.x; ++x) {
                visited[pos_to_index(x, pos.y, pos.z + size.z)] = true;
            }
        }
        else { // dir == Face_direction::pos_y
            for (int x{ pos.x }; x < pos.x + size.x; ++x) {
                for (int z{ pos.z }; z < pos.z + size.z; ++z) {
                    visited[pos_to_index(x, pos.y + size.y, z)] = true;
                }
            }
        }
    }
}

auto create_shared_cube_ebo() -> GLuint
{
    constexpr int indices_per_cube{ 6 * 6 };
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
    add_face_vertices(vertices, glm::ivec3{ 0, 0, 0 }, glm::ivec3{ 1, 1, 1 });
    mesh.index_count = 6 * indices_per_face;

    glGenVertexArrays(1, &mesh.vao);
    glBindVertexArray(mesh.vao);

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(Cube_vertex) * vertices.size(),
                 vertices.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    return mesh;
}

auto mesh_chunk(const Chunk& chunk, GLuint ebo) -> Mesh
{
    Mesh mesh { };
    std::vector<Cube_vertex> vertices;
    std::bitset<blocks_per_chunk> visited;

    // this code isn't very pretty but...
    for (int y{ 0 }; y < chunk_size; ++y) {
        for (int z{ 0 }; z < chunk_size; ++z) {
            for (int x{ 0 }; x < chunk_size; ++x) {
                const int index{ pos_to_index(x, y, z) };
                if (visited[index] || block_transparent(chunk.get_block(x, y, z))) {
                    continue;
                }
                else {
                    visited[index] = true;
                }

                const glm::ivec3 pos{ x, y, z };
                glm::ivec3 size{ 0, 0, 0 };

                // Expansion is specifically coded to go in the order of x, z,
                // y. The sizes are incremented once more after the loops
                // becuase before the increment size holds the amount that the
                // cube has expanded. The actual size of the cube is needed
                // for mark_expansion for the next axis to work correctly.

                // tdlr: I feel like there's a more elegant way to do this
                //       BUT
                //       it works :D
                
                while (can_expand(Face_direction::pos_x, chunk, visited, pos, size)) {
                    ++size.x;
                    mark_expansion(Face_direction::pos_x, visited, pos, size);
                }
                ++size.x;

                while (can_expand(Face_direction::pos_z, chunk, visited, pos, size)) {
                    ++size.z;
                    mark_expansion(Face_direction::pos_z, visited, pos, size);
                }
                ++size.z;

                while (can_expand(Face_direction::pos_y, chunk, visited, pos, size)) {
                    ++size.y;
                    mark_expansion(Face_direction::pos_y, visited, pos, size);
                }
                ++size.y;


                add_face_vertices(vertices, pos, size);
                mesh.index_count += 6 * indices_per_face;
            }
        }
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    return mesh;
}

