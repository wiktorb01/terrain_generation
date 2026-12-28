#pragma once

#include <glad/glad.h>

#include <GLFW/glfw3.h>

struct Window {
    GLFWwindow *window;
    int window_height;
    int window_width;
    int framebuffer_height;
    int framebuffer_width;

    void init();

    void update();

    static void log_glfw_platform();

    static void on_framebuffer_resize(GLFWwindow *, int, int);

    static void on_window_resize(GLFWwindow *, int, int);

    static void key_callback(GLFWwindow *, int, int, int, int);

    static void cursor_callback(GLFWwindow *, double, double);

    static void scroll_callback(GLFWwindow *, double, double);

    static void maximize_callback(GLFWwindow *, int);

    static void error_callback(int, const char *);
};