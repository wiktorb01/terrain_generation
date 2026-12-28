#include <shader.hpp>

#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <glad/glad.h>
#include <iostream>
#include <optional>
#include <string>
#include <system_error>

#include <logger.hpp>

int check_shader_compilation(unsigned int shader_id) {
    int success;
    char infoLog[512];
    glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader_id, 512, NULL, infoLog);
        error(std::format("Shader compilation unsuccesful with error: {}", infoLog));
        return 1;
    }
    return 0;
}

int check_program_linking(unsigned int program_id) {
    int success;
    char infoLog[512];
    glGetProgramiv(program_id, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program_id, 512, NULL, infoLog);
        error(std::format("Program linking unsuccesful with error: {}", infoLog));
        return 1;
    }

    return 0;
}

std::optional<std::string> read_file(const std::filesystem::path &filePath) {
    // If relative path, resolve against the compile-time project root directory
    // this value is defined in cmake
    std::filesystem::path resolvedPath =
        filePath.is_absolute() ? filePath : std::filesystem::path(SHADERS_DIR) / filePath;

    std::error_code ec;
    if (!std::filesystem::exists(resolvedPath, ec) || ec) {
        error(
            std::format(
                "File at '{}' does not exist. Error: {}", resolvedPath.string(), ec.message()
            )
        );
        return std::nullopt;
    }

    const auto fileSize = std::filesystem::file_size(resolvedPath, ec);
    if (ec) {
        error(
            std::format(
                "Failed to get size of '{}'. Error: {}", resolvedPath.string(), ec.message()
            )
        );
        return std::nullopt;
    }

    // Open in binary mode so byte count matches file_size on Windows
    std::ifstream file(resolvedPath, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        error(std::format("Failed to open file at '{}'", resolvedPath.string()));
        return std::nullopt;
    }

    // Why resize_and_overwrite? its because it is like std::move for strings and enables less heap
    // allocation
    std::string buffer;
    buffer.resize_and_overwrite(fileSize, [&](char *buf, std::size_t size) {
        file.read(buf, static_cast<std::streamsize>(size));
        return static_cast<std::size_t>(file.gcount());
    });

    return buffer;
}

void Shader::add_shader(const std::filesystem::path &shader_path, GLenum type) {
    unsigned int shader_id{glCreateShader(type)};
    auto shader_src = read_file(shader_path);
    if (!shader_src.has_value()) {
        error(std::format("Failed to find shader in {}", shader_path.c_str()));
        return;
    }

    const char *shader_src_ptr = shader_src->c_str();
    glShaderSource(shader_id, 1, &shader_src_ptr, NULL);
    glCompileShader(shader_id);
    if (check_shader_compilation(shader_id)) {
        error(std::format("Failed to compile shader from {}", shader_path.c_str()));
        return;
    }

    this->shaders.push_back(shader_id);
}

void Shader::compile_shader_program() {
    unsigned int shader_program{glCreateProgram()};
    for (auto shader_id : this->shaders) {
        glAttachShader(shader_program, shader_id);
    }

    glLinkProgram(shader_program);
    if (check_program_linking(shader_program)) {
        error("Failed to compile shader program");
        return;
    }
    this->id = shader_program;

    for (auto shader_id : shaders) {
        glDeleteShader(shader_id);
    }
}

void Shader::use() {
    glUseProgram(this->id);
}