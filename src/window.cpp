#include <cstdlib>
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/geometric.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <format>
#include <global_variables.hpp>
#include <logger.hpp>
#include <string_view>
#include <window.hpp>

static std::array<bool, 350> keystate{};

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

    window = glfwCreateWindow(window_width, window_height, "Map generation tool", NULL, NULL);
    if (!window) {
        error("Failed to create a window");
        return;
    }
    glfwSetWindowUserPointer(window, this);

    glfwSetFramebufferSizeCallback(window, on_framebuffer_resize);
    glfwSetWindowSizeCallback(window, on_window_resize);
    glfwSetKeyCallback(window, key_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetWindowMaximizeCallback(window, maximize_callback);
    glfwSetErrorCallback(error_callback);

    glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);
    if (framebuffer_width > 0 && framebuffer_height > 0) {
        this->aspectRatio =
            static_cast<float>(framebuffer_width) / static_cast<float>(framebuffer_height);
    }

    this->lastFrameTime = glfwGetTime();
    this->recalculate_vectors();
    this->view_matrix = this->get_view_matrix();
    this->update_projection_matrix();

    info(glfwGetVersionString());
    log_glfw_platform();
    info("Succesfully created the glfw window");
}

void Window::set_projection_perspective(
    float fov, float min_fov, float max_fov, float near_plane, float far_plane
) {
    this->currentFov     = fov;
    this->minFov         = min_fov;
    this->maxFov         = max_fov;
    this->nearPlane      = near_plane;
    this->farPlane       = far_plane;
    this->projectionType = ProjectionType::PERSPECTIVE;
    this->update_projection_matrix();
}

// void Window::set_projection_orthographic(float near_plane, float far_plane, float ortho_height) {
//     this->nearPlane      = near_plane;
//     this->farPlane       = far_plane;
//     this->orthoHeightVal = ortho_height;
//     this->projectionType = ProjectionType::ORTHOGRAPHIC;
//     this->update_projection_matrix();
// }

void Window::recalculate_vectors() {
    glm::vec3 front;
    front.x        = std::cos(glm::radians(this->yaw)) * std::cos(glm::radians(this->pitch));
    front.y        = std::sin(glm::radians(this->pitch));
    front.z        = std::sin(glm::radians(this->yaw)) * std::cos(glm::radians(this->pitch));
    this->camFront = glm::normalize(front);
}

void Window::update_projection_matrix() {
    if (this->projectionType == ProjectionType::ORTHOGRAPHIC) {
        float halfHeight        = this->orthoHeightVal * 0.5f;
        float halfWidth         = halfHeight * this->aspectRatio;
        this->projection_matrix = glm::ortho(
            -halfWidth, halfWidth, -halfHeight, halfHeight, this->nearPlane, this->farPlane
        );
    }
    else {
        this->projectionType    = ProjectionType::PERSPECTIVE;
        this->projection_matrix = glm::perspective(
            glm::radians(this->currentFov), this->aspectRatio, this->nearPlane, this->farPlane
        );
    }
}

void Window::update() {
    double currentFrame = glfwGetTime();
    float deltaTime     = static_cast<float>(currentFrame - this->lastFrameTime);
    this->lastFrameTime = currentFrame;

    double xpos         = 0.0;
    double ypos         = 0.0;
    glfwGetCursorPos(this->window, &xpos, &ypos);
    this->process_mouse_movement(xpos, ypos);

    if (this->scrollYOffset != 0.0) {
        this->process_mouse_scroll(this->scrollYOffset);
        this->scrollYOffset = 0.0;
    }

    this->recalculate_vectors();

    float speedMultiplier = 1.0f;
    if (keystate.at(GLFW_KEY_LEFT_CONTROL)) {
        speedMultiplier = 4.0f;
    }
    else if (keystate.at(GLFW_KEY_LEFT_ALT)) {
        speedMultiplier = 0.25f;
    }

    glfwGetFramebufferSize(window, &framebuffer_width, &framebuffer_height);
    glfwGetWindowSize(window, &window_width, &window_height);

    glm::vec3 moveDir{0.0f};
    const glm::vec3 camRight = glm::normalize(glm::cross(this->camFront, this->camUp));

    if (keystate.at(GLFW_KEY_W)) {
        moveDir += this->camFront;
    }
    if (keystate.at(GLFW_KEY_S)) {
        moveDir -= this->camFront;
    }
    if (keystate.at(GLFW_KEY_D)) {
        moveDir += camRight;
    }
    if (keystate.at(GLFW_KEY_A)) {
        moveDir -= camRight;
    }
    if (keystate.at(GLFW_KEY_SPACE)) {
        moveDir += this->camUp;
    }
    if (keystate.at(GLFW_KEY_LEFT_SHIFT)) {
        moveDir -= this->camUp;
    }

    if (glm::dot(moveDir, moveDir) > 0.0f) {
        float velocity = MOVEMENT_SPEED * speedMultiplier * deltaTime;
        this->camPos += glm::normalize(moveDir) * velocity;
    }

    this->view_matrix = this->get_view_matrix();
}

void Window::process_mouse_movement(double xpos, double ypos) {
    if (glfwGetMouseButton(this->window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        if (glfwGetInputMode(this->window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL) {
            if (std::getenv("WSL_DISTRO_NAME") == nullptr) {
                glfwSetInputMode(this->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            }
            else {
                glfwSetInputMode(this->window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
            }
            this->lastMouseX = xpos;
            this->lastMouseY = ypos;
            return;
        }

        double xoffset   = (xpos - this->lastMouseX) * MOUSE_SENSITIVITY;
        double yoffset   = (this->lastMouseY - ypos) * MOUSE_SENSITIVITY;
        this->lastMouseX = xpos;
        this->lastMouseY = ypos;

        this->yaw += static_cast<float>(xoffset);
        this->pitch += static_cast<float>(yoffset);
        this->pitch = std::clamp(this->pitch, -89.0f, 89.0f);
        return;
    }
    if (glfwGetInputMode(this->window, GLFW_CURSOR) != GLFW_CURSOR_NORMAL) {
        glfwSetInputMode(this->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
    this->lastMouseX = xpos;
    this->lastMouseY = ypos;
}

void Window::process_mouse_scroll(double yoffset) {
    if (this->projectionType == ProjectionType::PERSPECTIVE) {
        this->currentFov -= SCROLL_SENSITIVITY * static_cast<float>(yoffset);
        this->currentFov = std::clamp(this->currentFov, this->minFov, this->maxFov);
        this->update_projection_matrix();
    }
    else if (this->projectionType == ProjectionType::ORTHOGRAPHIC) {
        this->orthoHeightVal -= SCROLL_SENSITIVITY * static_cast<float>(yoffset);
        this->orthoHeightVal =
            std::clamp(this->orthoHeightVal, this->minOrthoHeight, this->maxOrthoHeight);
        this->update_projection_matrix();
    }
}

void Window::pass_matrices(unsigned int shader_program_id) {
    this->view_matrix = this->get_view_matrix();
    glUniformMatrix4fv(
        glGetUniformLocation(shader_program_id, "view"),
        1,
        GL_FALSE,
        glm::value_ptr(this->view_matrix)
    );
    glUniformMatrix4fv(
        glGetUniformLocation(shader_program_id, "projection"),
        1,
        GL_FALSE,
        glm::value_ptr(this->projection_matrix)
    );
}

glm::mat4 Window::get_view_matrix() const {
    return glm::lookAt(this->camPos, this->camPos + this->camFront, this->camUp);
}

glm::mat4 Window::get_projection_matrix() const {
    return this->projection_matrix;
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

void Window::on_framebuffer_resize(GLFWwindow *win, int new_width, int new_height) {
    glViewport(0, 0, new_width, new_height);

    auto *self = static_cast<Window *>(glfwGetWindowUserPointer(win));
    if (self && new_width > 0 && new_height > 0) {
        self->framebuffer_width  = new_width;
        self->framebuffer_height = new_height;
        self->aspectRatio        = static_cast<float>(new_width) / static_cast<float>(new_height);
        self->update_projection_matrix();
    }
}

void Window::on_window_resize(GLFWwindow *, int, int) {}

void Window::key_callback(GLFWwindow *, int key, int, int action, int) {
    if (key < 0 || static_cast<std::size_t>(key) >= keystate.size()) {
        return;
    }

    if (action == GLFW_PRESS) {
        keystate.at(static_cast<std::size_t>(key)) = true;
    }
    else if (action == GLFW_RELEASE) {
        keystate.at(static_cast<std::size_t>(key)) = false;
    }
}

void Window::scroll_callback(GLFWwindow *win, double, double yoffset) {
    auto *self = static_cast<Window *>(glfwGetWindowUserPointer(win));
    if (self) {
        self->scrollYOffset += yoffset;
    }
}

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