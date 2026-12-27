#pragma once

#include <map>
#include <functional>

#include <GLFW/glfw3.h>

#include "Player.hpp"

enum class Keybind_type {
    repeat,
    toggle
};

class Input_handler {
public:
    Input_handler(GLFWwindow* window, Player& player);

    void add_keybind(int key, std::function<void()> cmd, Keybind_type type);
    void remove_keybind(int key);

    void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    void cursor_position_callback(GLFWwindow* window, double x_pos, double y_pos);

    void update(float delta_time);

private:
    struct Keybind {
        std::function<void()> func;
        Keybind_type type;
    };

    std::map<int, bool> m_keys_pressed;
    // only used with toggles
    std::map<int, bool> m_activated_since_last_press;
    std::map<int, Keybind> m_keybinds;
    float last_x_pos;
    float last_y_pos;
    Player& m_player;
};
