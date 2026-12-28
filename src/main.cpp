/**
 * @author Wiktor Biały
 */

#include <glad/glad.h>
// GLFW must be after glad
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <global_variables.hpp>
#include <logger.hpp>

void window_init() {
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
    if (!glfwInit()) {
        error("GLFW failed to initialize");
    }

    main_window.init();
    glfwMakeContextCurrent(main_window.window);
    glfwSwapInterval(0);

    int version = gladLoadGL();
    if (version == 0) {
        error("Failed to initialize OpenGL context");
    }

    info("Succesfully loaded OpenGL context");
}

void update() {
    main_window.update();
}

void render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void clean_up() {
    glfwTerminate();
}

int main() {
    info("Starting the application.");
    window_init();

    while (!glfwWindowShouldClose(main_window.window)) {
        render();

        glfwSwapBuffers(main_window.window);
        glfwPollEvents();
    }
}