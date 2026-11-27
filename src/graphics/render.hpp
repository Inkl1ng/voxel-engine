#pragma once

#include <glad/glad.h>

#include "meshing.hpp"

struct Render_object {
    Mesh mesh;
};

class Renderer {
public:
    void draw(const Render_object& render_object);

private:
};
