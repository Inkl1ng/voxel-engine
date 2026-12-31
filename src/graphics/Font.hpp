#pragma once

#include <array>
#include <string>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H 

class Font {
public:
    struct Character {
        glm::ivec2 size;
        glm::ivec2 bearing;
        int advance;
        float tex_coord_x;
    };

private:
    void release();

    GLuint m_texture_id;
    std::array<Character, 128> m_characters{};
    int m_atlas_width{ 0 };
    int m_atlas_height{ 0 };

public:
    Font(FT_Library ft, const std::string& font_path);

    Font(const Font& other) = delete;
    Font(Font&& other) noexcept;

    auto operator=(const Font& other) -> Font& = delete;
    auto operator=(Font&& other) noexcept -> Font&;

    auto get_texture_id() const -> GLuint;
    auto get_character(unsigned char ch) const -> const Character&;
    auto get_atlas_width() const -> int;
    auto get_atlas_height() const -> int;

    ~Font();
};

