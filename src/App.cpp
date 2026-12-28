#include "App.hpp"

#include <iostream>
#include <functional>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Block.hpp"
#include "Chunk.hpp"
#include "Input_handler.hpp"
#include "debug.hpp"
#include "Shader.hpp"
#include "Player.hpp"

#include "graphics/meshing.hpp"
#include "graphics/render.hpp"

namespace {
    constexpr int window_width = 800;
    constexpr int window_height = 600;

    void terminate(const std::string& error_msg)
    {
        std::cerr << error_msg << '\n';
        glfwTerminate();
        std::exit(-1);
    }
}


App::App()
{
    // GLFW and window initialization
    glfwInit();
    // using version 4.3 so that we can use GLFW_OPENGL_DEBUG_CONTEXT for easier debugging
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef NDEBUG
    // nondebug
#else
    // debug code
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
#endif

    m_window = glfwCreateWindow(window_width, window_height, "Voxel engine", NULL, NULL);
    if (m_window == NULL) {
        terminate("Failed to create GLFW window");
    }
    glfwMakeContextCurrent(m_window);
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        terminate("Failed to initialize GLAD");
    }

    glViewport(0, 0, 800, 600);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    // debug
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(gl_debug_message_callback, NULL);
    std::cout << std::boolalpha;
}

App::~App()
{
    glfwTerminate();
}

void App::run()
{
    Shader shader("shaders/triangle.vert", "shaders/triangle.frag");

    Player player(glm::vec3(0.0f, 0.0f, -3.0f));
    Input_handler input_handler(m_window, player);

    // keybinds
    input_handler.add_keybind(
        GLFW_KEY_W,
        std::bind(&Player::move, &player, Player::Movement::forward),
        Keybind_type::repeat
    );
    input_handler.add_keybind(
        GLFW_KEY_S,
        std::bind(&Player::move, &player, Player::Movement::backward),
        Keybind_type::repeat
    );
    input_handler.add_keybind(
        GLFW_KEY_A,
        std::bind(&Player::move, &player, Player::Movement::left),
        Keybind_type::repeat
    );
    input_handler.add_keybind(
        GLFW_KEY_D,
        std::bind(&Player::move, &player, Player::Movement::right),
        Keybind_type::repeat
    );
    input_handler.add_keybind(
        GLFW_KEY_SPACE,
        std::bind(&Player::move, &player, Player::Movement::up),
        Keybind_type::repeat
    );
    input_handler.add_keybind(
        GLFW_KEY_LEFT_SHIFT,
        std::bind(&Player::move, &player, Player::Movement::down),
        Keybind_type::repeat
    );

    struct {
        bool draw_wireframes;
    } debug_toggles = { false };

    input_handler.add_keybind(
        GLFW_KEY_F1,
        [&debug_toggles]() {
            if (debug_toggles.draw_wireframes) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                debug_toggles.draw_wireframes = false;
            }
            else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                debug_toggles.draw_wireframes = true;
            }
        },
        Keybind_type::toggle
    );

    // rendering
    Renderer renderer;

    std::unordered_map<Chunk_pos, Render_object> chunks;
    GLuint cube_ebo{ create_shared_cube_ebo() };
    Chunk chunk {0, 0, 0};
    chunk.set_block(0, 0, 1, Block::block_2);
    chunk.set_block(0, 1, 0, Block::block_2);
    chunk.set_block(0, 1, 1, Block::block_2);
    chunk.set_block(1, 0, 0, Block::block_2);
    chunk.set_block(1, 0, 1, Block::block_2);
    chunk.set_block(1, 1, 0, Block::block_2);
    chunk.set_block(1, 1, 1, Block::block_2);
    chunks[chunk.get_pos()].mesh = mesh_chunk(chunk, cube_ebo);
    //chunks[chunk.get_pos()].mesh = mesh_cube(cube_ebo);
    
    int width;
    int height;
    int num_channels;
    unsigned char* data = stbi_load("assets/textures/block_1.jpg", &width, &height, &num_channels, 0);

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    // timing
    // fixed timestep
    constexpr float delta_time = 0.02f;
    float accumulator = 0.0f;
    float last_frame = 0.0f;

    // main loop
    while (!glfwWindowShouldClose(m_window)) {
        poll_events();

        const float current_frame = glfwGetTime();
        const float frame_time = current_frame - last_frame;
        last_frame = current_frame;
        accumulator += frame_time;
        while (accumulator >= delta_time) {
            input_handler.update(delta_time);
            accumulator -= delta_time;
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        constexpr float aspect_ratio = static_cast<float>(window_width) / static_cast<float>(window_height);
        glm::mat4 projection = glm::perspective(glm::radians(90.0f), aspect_ratio, 0.1f, 100.0f);
        shader.use();

        shader.set_mat4("projection", projection);
        shader.set_mat4("view", player.get_view_matrix());

        glBindTexture(GL_TEXTURE_2D, texture);
        renderer.draw(chunks[chunk.get_pos()]);

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::poll_events()
{
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(m_window, true);
    }
}

