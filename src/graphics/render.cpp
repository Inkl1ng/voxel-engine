#include "render.hpp"

#include <glad/glad.h>

void Renderer::draw(const Render_object& render_object)
{
    glBindVertexArray(render_object.VAO);
    glDrawArrays(GL_TRIANGLES, 0, render_object.vertex_count);
}
