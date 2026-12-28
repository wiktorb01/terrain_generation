#pragma once

#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>

struct Window {
    enum class ProjectionType {
        PERSPECTIVE  = 0,
        ORTHOGRAPHIC = 1,
        UNSPECIFIED  = 2,
    };

    GLFWwindow *window{nullptr};

    int window_height{600};
    int window_width{800};
    int framebuffer_height{600};
    int framebuffer_width{800};

    ProjectionType projectionType{ProjectionType::PERSPECTIVE};
    float currentFov{45.0f};
    float minFov{1.0f};
    float maxFov{90.0f};
    float orthoHeightVal{10.0f};
    float minOrthoHeight{0.5f};
    float maxOrthoHeight{100.0f};
    float nearPlane{0.1f};
    float farPlane{100.0f};
    float aspectRatio{800.0f / 600.0f};
    glm::mat4 projection_matrix{1.0f};

    glm::vec3 camPos{0.0f, 0.0f, 3.0f};
    glm::vec3 camFront{0.0f, 0.0f, -1.0f};
    glm::vec3 camUp{0.0f, 1.0f, 0.0f};
    float yaw{-90.0f};
    float pitch{0.0f};
    glm::mat4 view_matrix{1.0f};

    double lastMouseX{0.0};
    double lastMouseY{0.0};
    bool hasLastMousePos{false};
    double scrollYOffset{0.0};
    double lastFrameTime{0.0};

    static constexpr float MOVEMENT_SPEED     = 2.5f;
    static constexpr float MOUSE_SENSITIVITY  = 0.1f;
    static constexpr float SCROLL_SENSITIVITY = 2.0f;

    void init();

    void update();

    void set_projection_perspective(
        float fov, float min_fov, float max_fov, float near_plane = 0.1f, float far_plane = 100.0f
    );

    void set_projection_orthographic(
        float near_plane = -100.0f, float far_plane = 100.0f, float ortho_height = 10.0f
    );

    void recalculate_vectors();

    void update_projection_matrix();

    void process_mouse_movement(double xpos, double ypos);

    void process_mouse_scroll(double yoffset);

    void pass_matrices(unsigned int shader_program_id);

    glm::mat4 get_view_matrix() const;

    glm::mat4 get_projection_matrix() const;

    static void log_glfw_platform();

    static void on_framebuffer_resize(GLFWwindow *, int, int);

    static void on_window_resize(GLFWwindow *, int, int);

    static void key_callback(GLFWwindow *, int, int, int, int);

    static void scroll_callback(GLFWwindow *, double, double);

    static void maximize_callback(GLFWwindow *, int);

    static void error_callback(int, const char *);
};