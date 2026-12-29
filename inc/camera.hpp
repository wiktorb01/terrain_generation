#pragma once

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <type_traits>

using FREE_ROAM_CAMERA_TYPE     = std::integral_constant<int, 1>;
using PINPOINTED_CAMERA_TYPE    = std::integral_constant<int, 2>;
using PERSPECTIVE_PROJECTION    = std::integral_constant<int, 1>;
using ORTHOGRAPHIC_PROJECTION   = std::integral_constant<int, 2>;

using DEFAULT_CAMERA_TYPE       = PINPOINTED_CAMERA_TYPE;
using DEFAULT_CAMERA_PROJECTION = PERSPECTIVE_PROJECTION;

template <
    typename CameraType     = DEFAULT_CAMERA_TYPE,
    typename ProjectionType = DEFAULT_CAMERA_PROJECTION>
class Camera {
    static constexpr float MOVEMENT_SPEED     = 2.5f;
    static constexpr float MOUSE_SENSITIVITY  = 0.1f;
    static constexpr float SCROLL_SENSITIVITY = 2.0f;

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
    double scrollYOffset{0.0};
    double lastFrameTime{0.0};

    void recalculate_vectors();

    void update_projection_matrix();

    void process_mouse_movement(double xpos, double ypos);

    void process_mouse_scroll(double yoffset);

    void pass_matrices(unsigned int shader_program_id);

    glm::mat4 get_view_matrix() const;

    glm::mat4 get_projection_matrix() const;

    void init();
};