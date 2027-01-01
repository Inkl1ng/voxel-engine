#pragma once

#include <string>

#include <glm/glm.hpp>

#include "graphics/Font.hpp"

class Text_collection {
private:
    struct Text_vertex {
        glm::vec2 pos;
        glm::vec2 tex_coord;
    };

    std::vector<Text_vertex> m_vertices{};
    const Font& m_font;
    GLuint m_vao;

public:
    Text_collection(const Font& font);

    void clear_text();
    auto add_text(const std::string& text, int x, int y) -> Text_collection&;
    void finish_text();
    void draw();
};

