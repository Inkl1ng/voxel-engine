#include "text.hpp"
#include "graphics/Font.hpp"

#include <cassert>
#include <string>

#include <ft2build.h>
#include FT_FREETYPE_H
#include <glad/glad.h>

Text_collection::Text_collection(const Font& font)
    : m_font{ font }
{
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
}

void Text_collection::clear_text()
{
    m_vertices.clear();
}

auto Text_collection::add_text(const std::string& text, int x, int y) -> Text_collection&
{
    int x_offset{ 0 };
    for (char ch : text) {
        const Font::Character& ch_data{ m_font.get_character(ch) };
        const int x_pos{ x + ch_data.bearing.x + x_offset };
        const int y_pos{ y + ch_data.size.y - ch_data.bearing.y };
        const int character_width{ ch_data.size.x };
        const int character_height{ ch_data.size.y };
        //const int character_width{ 800 };
        //const int character_height{ 600 };
        const float tex_coord_width{ static_cast<float>(ch_data.size.x) / m_font.get_atlas_width() };
        const float tex_coord_height{ static_cast<float>(ch_data.size.y) / m_font.get_atlas_height() };

        const Text_vertex bot_left{
            .pos{ x_pos, y_pos + character_height },
            .tex_coord{ ch_data.tex_coord_x, 0 }
        };
        const Text_vertex bot_right{
            .pos{ x_pos + character_width, y_pos + character_height },
            .tex_coord{ ch_data.tex_coord_x + tex_coord_width, 0 }
        };
        const Text_vertex top_left{
            .pos{ x_pos, y_pos },
            .tex_coord{ ch_data.tex_coord_x, tex_coord_height }
        };
        const Text_vertex top_right{
            .pos { x_pos + character_width, y_pos },
            .tex_coord{ ch_data.tex_coord_x + tex_coord_width, tex_coord_height }
        };

        m_vertices.push_back(bot_left);
        m_vertices.push_back(bot_right);
        m_vertices.push_back(top_right);

        m_vertices.push_back(bot_left);
        m_vertices.push_back(top_right);
        m_vertices.push_back(top_left);

        x_offset += ch_data.advance >> 6;
    }

    return *this;
}

void Text_collection::finish_text()
{
    glBindVertexArray(m_vao);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(Text_vertex) * m_vertices.size(),
        m_vertices.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glEnableVertexAttribArray(0);
}

void Text_collection::draw()
{
    glBindTexture(GL_TEXTURE_2D, m_font.get_texture_id());
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, m_vertices.size());
}
