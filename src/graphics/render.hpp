#pragma once

#include <glad/glad.h>

struct Render_object {
    GLuint VAO;
    GLuint VBO;
    GLuint vertex_count;
};

class Renderer {
public:
    void draw(const Render_object& render_object);

private:
};
