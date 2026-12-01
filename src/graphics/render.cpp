#include "render.hpp"

#include <glad/glad.h>

void Renderer::draw(const Render_object& render_object)
{
    glBindVertexArray(render_object.mesh.vao);
    glDrawElements(GL_TRIANGLES, render_object.mesh.index_count, GL_UNSIGNED_INT, 0);
}
