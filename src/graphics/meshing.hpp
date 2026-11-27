#pragma once

#include <glad/glad.h>

struct Mesh {
    GLuint vao;
    GLuint vertex_count;
};

auto mesh_cube() -> Mesh;
