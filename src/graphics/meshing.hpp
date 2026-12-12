#pragma once

#include <glad/glad.h>

#include "Chunk.hpp"

struct Mesh {
    GLuint vao;
    // meshes use EBOs
    GLuint index_count;
};

auto create_shared_cube_ebo() -> GLuint;
auto mesh_cube(GLuint ebo) -> Mesh;
auto mesh_chunk(const Chunk& chunk, GLuint ebo) -> Mesh;
