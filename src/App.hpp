#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <ft2build.h>
#include FT_FREETYPE_H

class App {
public:
	App();
	~App();

	void run();

private:
	void poll_events();

	GLFWwindow* m_window;
    FT_Library m_ft;
};

