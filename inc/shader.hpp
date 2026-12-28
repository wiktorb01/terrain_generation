#pragma once

#include <filesystem>
#include <glad/glad.h>
#include <vector>

class Shader {
  public:
    unsigned int id{};

    void add_shader(const std::filesystem::path &, GLenum);

    void compile_shader_program();

    // Activate the shader program
    void use();

  private:
    std::vector<unsigned int> shaders;
};