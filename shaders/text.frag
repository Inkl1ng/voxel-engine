#version 430 core

in vec2 tex_coords;

uniform sampler2D text;

out vec4 color;

void main()
{
    color = vec4(1.0, 1.0, 1.0, texture(text, tex_coords).r);
}
