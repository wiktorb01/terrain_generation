#pragma once

#include <filesystem>

class Shader {
  public:
    unsigned int id{};

    /**
     * Creates a shader program from shader sources
     * @param vertexShaderSource -> path to vertex shader
     * @param fragmentShaderSource -> path to fragment shader
     */
    Shader(
        const std::filesystem::path &vertexShaderSource,
        const std::filesystem::path &fragmentShaderSource
    );

    // Activate the shader program
    void use();
};