#pragma once

#include <glad/glad.h>

#include "Chunk.hpp"

struct Mesh {
    GLuint vao;
    GLuint vertex_count;
};

auto mesh_cube() -> Mesh;
auto mesh_chunk(const Chunk& chunk) -> Mesh;
