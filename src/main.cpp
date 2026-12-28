/**
 * @author Wiktor Biały
 */

#include "shader.hpp"
#include <glad/glad.h>
// GLFW must be after glad
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <global_variables.hpp>
#include <logger.hpp>
#include <memory>
#include <planet.hpp>

std::unique_ptr<Planet> planet;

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

    Shader planet_shader;
    planet_shader.add_shader("planet.vert.glsl", GL_VERTEX_SHADER);
    planet_shader.add_shader("planet.frag.glsl", GL_FRAGMENT_SHADER);
    planet_shader.compile_shader_program();

    planet = std::make_unique<Planet>(planet_shader);
    glViewport(0, 0, main_window.framebuffer_width, main_window.framebuffer_height);
}

void update() {
    main_window.update();

    const char *msg;
    glfwGetError(&msg);
    if (msg) {
        error(msg);
    }
}

void render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    planet->render();
}

void clean_up() {
    glfwTerminate();
}

int main() {
    info("Starting the application.");
    window_init();

    while (!glfwWindowShouldClose(main_window.window)) {
        update();
        main_window.pass_matrices(planet->planet_shader.id);
        render();

        glfwSwapBuffers(main_window.window);
        glfwPollEvents();
    }
}