#include "Font.hpp"

#include <algorithm>
#include <string>

#include "debug.hpp"

Font::Font(FT_Library ft, const std::string& font_path)
{
    FT_Face face{};
    if (FT_New_Face(ft, font_path.c_str(), 0, &face)) {
        terminate_program("Failed to load font" + font_path);
    }
    FT_Set_Pixel_Sizes(face, 0, 48);
    FT_GlyphSlot glyph{ face->glyph };

    for (int ch { 32 }; ch < 128; ++ch) {
        if (FT_Load_Char(face, ch, FT_LOAD_RENDER)) {
            terminate_program("Failed to load character " + std::to_string(ch) +
                    " from font " + font_path);
        }

        m_atlas_width += glyph->bitmap.width;
        m_atlas_height = std::max(m_atlas_height, static_cast<int>(glyph->bitmap.rows));
    }
    
    glGenTextures(1, &m_texture_id);
    glBindTexture(GL_TEXTURE_2D, m_texture_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RED,
        m_atlas_width,
        m_atlas_height,
        0,
        GL_RED,
        GL_UNSIGNED_BYTE,
        0
    );

    int x_offset{ 0 };
    for (int ch{ 32 }; ch < 128; ++ch) {
        if (FT_Load_Char(face, ch, FT_LOAD_RENDER)) {
            terminate_program("Failed to load character " + std::to_string(ch) +
                    " from font " + font_path);
        }

        glTexSubImage2D(
            GL_TEXTURE_2D,
            0,
            x_offset,
            0,
            glyph->bitmap.width,
            glyph->bitmap.rows,
            GL_RED,
            GL_UNSIGNED_BYTE,
            glyph->bitmap.buffer
        );

        m_characters[ch] = {
            .size{ glyph->bitmap.width, glyph->bitmap.rows },
            .bearing{ glyph->bitmap_left, glyph->bitmap_top },
            .advance = static_cast<int>(glyph->advance.x),
            .tex_coord_x = static_cast<float>(x_offset) / m_atlas_width
        };

        x_offset += glyph->bitmap.width;
    }

    FT_Done_Face(face);
    // reset to default value
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}

Font::Font(Font&& other) noexcept
    : m_texture_id{ other.m_texture_id }
    , m_characters{ other.m_characters }
{
    other.m_texture_id = 0;

}

auto Font::operator=(Font&& other) noexcept -> Font&
{
    std::swap(m_texture_id, other.m_texture_id);
    m_characters = other.m_characters;
    return *this;
}

Font::~Font()
{
    glDeleteTextures(1, &m_texture_id);
}

auto Font::get_texture_id() const -> GLuint
{
    return m_texture_id;
}

auto Font::get_character(unsigned char ch) const -> const Character&
{
    assert(0 <= ch && ch <= 127 && "Querried character ch must be within [0, 127]");
    return m_characters[ch];
}

auto Font::get_atlas_width() const -> int
{
    return m_atlas_width;
}

auto Font::get_atlas_height() const -> int
{
    return m_atlas_height;
}

