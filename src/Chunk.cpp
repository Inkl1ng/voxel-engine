#include "Chunk.hpp"
#include "App.hpp"

#include <vector>

Chunk::Chunk()
{
}

auto Chunk::get_render_object() -> Render_object&
{
    return m_render_object;
}

auto Chunk::get_render_object() const -> const Render_object&
{
    return m_render_object;
}
