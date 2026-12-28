#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include <cstddef>
#include <format>
#include <global_variables.hpp>
#include <logger.hpp>
#include <string_view>
#include <window.hpp>

void Window::init() {
    // TODO: Consider maximizing the window right away because of bug:
    // https://github.com/microsoft/wslg/issues/914
    window_height = 600;
    window_width  = 800;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    if constexpr (BUILD_TYPE == BuildType::Debug) {
        glfwWindowHint(GLFW_CONTEXT_DEBUG, GLFW_TRUE);
    }
    glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_EGL_CONTEXT_API);

    window = glfwCreateWindow(window_width, window_height, "Map generation tool", NULL, NULL);
    if (!window) {
        error("Failed to create a window");
    }

    glfwSetFramebufferSizeCallback(window, on_framebuffer_resize);
    glfwSetWindowSizeCallback(window, on_window_resize);
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, cursor_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetWindowMaximizeCallback(window, maximize_callback);
    glfwSetErrorCallback(error_callback);

    glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);

    info(glfwGetVersionString());
    log_glfw_platform();
    info("Succesfully created the glfw window");
}

void Window::update() {
    glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);
    glfwGetWindowSize(window, &window_width, &window_height);
}

void Window::log_glfw_platform() {
    switch (glfwGetPlatform()) {
    case GLFW_PLATFORM_WAYLAND:
        info("GLFW platform: Wayland");
        break;
    case GLFW_PLATFORM_X11:
        info("GLFW platform: X11");
        break;
    case GLFW_PLATFORM_NULL:
        info("GLFW platform: Null");
        break;
    default:
        info("GLFW platform: Other");
        break;
    }
}

void Window::on_framebuffer_resize(GLFWwindow *, int new_heigth, int new_width) {
    glViewport(0, 0, new_width, new_heigth);
}

void Window::on_window_resize(GLFWwindow *, int, int) {}

void Window::key_callback(GLFWwindow *, int, int, int, int) {}

void Window::cursor_callback(GLFWwindow *, double, double) {}

void Window::scroll_callback(GLFWwindow *, double, double) {}

void Window::maximize_callback(GLFWwindow *, int maximized) {
    if (maximized) {
        // glfwSetWindowAttrib(main_window.window, GLFW_DECORATED, GLFW_FALSE);
    }
    else {
        // glfwSetWindowAttrib(main_window.window, GLFW_DECORATED, GLFW_TRUE);
    }
}

void Window::error_callback(int error_code, const char *description) {
    error(std::format("Exited with error {}: {}", error_code, std::string_view{description}));
}