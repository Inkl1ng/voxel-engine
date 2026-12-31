#pragma once

#include <string>

#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader {
public:
    Shader(const std::string& vert_path, const std::string& frag_path);

    Shader(const Shader& other) = delete;
    Shader(Shader&& other) noexcept;

    auto operator=(const Shader& other) -> Shader& = delete;
    auto operator=(Shader&& other) noexcept ->Shader&;

    ~Shader();

    void use() const;

    void set_mat4(const std::string& name, glm::mat4 value) const;

private:
    void release();

    GLuint m_program;
};
