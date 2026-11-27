#pragma once

#include "graphics/render.hpp"

class Chunk {
public:
    Chunk();

    auto get_render_object() -> Render_object&;
    auto get_render_object() const -> const Render_object&;

private:
    constexpr static int chunk_size = 8;

    Render_object m_render_object;
};
