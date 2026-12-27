#include "Input_handler.hpp"

#include <functional>

#include <GLFW/glfw3.h>

static Input_handler* get_input_handler_pointer(GLFWwindow* window)
{
    return reinterpret_cast<Input_handler*>(glfwGetWindowUserPointer(window));
}

static void static_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    get_input_handler_pointer(window)->key_callback(window, key, scancode, action, mods);
}

static void static_cursor_position_callback(GLFWwindow* window,  double x_pos, double y_pos)
{
    get_input_handler_pointer(window)->cursor_position_callback(window, x_pos, y_pos);
}

Input_handler::Input_handler(GLFWwindow* window, Player& player)
    : m_player (player)
{
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, static_key_callback);
    glfwSetCursorPosCallback(window, static_cursor_position_callback);

    int window_width;
    int window_height;
    glfwGetWindowSize(window, &window_width, &window_height);
    last_x_pos = static_cast<float>(window_width) / 2;
    last_y_pos = static_cast<float>(window_height) / 2;
}

void Input_handler::add_keybind(int key, std::function<void()> cmd, Keybind_type type)
{
    m_keys_pressed[key] = false;
    m_keybinds[key] = Keybind{ cmd, type };
}

void Input_handler::remove_keybind(int key)
{
    m_keys_pressed.erase(key);
    m_keybinds.erase(key);
}

void Input_handler::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    const bool bound = m_keybinds.find(key) != m_keybinds.end();

    if (!bound) {
        return;
    }

    // need to ignore repeat
    // not ignoring repeat means that the state of the key will always be stored as not pressed
    if (action == GLFW_REPEAT) {
        return;
    }
    if (m_keybinds[key].type == Keybind_type::toggle && action == GLFW_RELEASE) {
        m_activated_since_last_press[key] = false;
    }

    m_keys_pressed[key] = action == GLFW_PRESS;
}

void Input_handler::cursor_position_callback(GLFWwindow* window, double x_pos, double y_pos)
{
    constexpr float sensitivity = 0.01f;
    static bool first_run = true;

    const float x_offset = x_pos - last_x_pos;
    // without the multiplication moving the mouse pitches the camera up
    // most people are used to moving the mouse up to pitch the camera up
    const float y_offset = -1 * (y_pos - last_y_pos);
    if (first_run) {
        m_player.receive_cursor_offset(0.0f, 0.0f);
        first_run = false;
    }
    else {
        m_player.receive_cursor_offset(x_offset, y_offset);
    }

    last_x_pos = x_pos;
    last_y_pos = y_pos;
}

void Input_handler::update(float delta_time)
{
    for (auto& [key, pressed] : m_keys_pressed) {
        if (!pressed) {
            continue;
        }

        if (m_keybinds[key].type == Keybind_type::repeat) {
            m_keybinds[key].func();
        }
        else if (m_keybinds[key].type == Keybind_type::toggle &&
                 !m_activated_since_last_press[key]) {
           m_keybinds[key].func();
           m_activated_since_last_press[key] = true;
        }
    }

    m_player.update(delta_time);
}
