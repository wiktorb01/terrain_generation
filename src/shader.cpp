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

int checkShaderCompilation(unsigned int shader_id) {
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

int checkProgramLinking(unsigned int program_id) {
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

std::optional<std::string> readFile(const std::filesystem::path &filePath) {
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

Shader::Shader(
    const std::filesystem::path &vertexShaderSource,
    const std::filesystem::path &fragmentShaderSource
) {
    // Read shaders from files and compile them
    unsigned int vertexShader{glCreateShader(GL_VERTEX_SHADER)},
        fragmentShader{glCreateShader(GL_FRAGMENT_SHADER)};
    auto vertSrc = readFile(vertexShaderSource);
    auto fragSrc = readFile(fragmentShaderSource);
    if (!vertSrc.has_value() || !fragSrc.has_value()) {
        return;
    }

    const char *vertSrcPtr = vertSrc->c_str();
    const char *fragSrcPtr = fragSrc->c_str();
    glShaderSource(vertexShader, 1, &vertSrcPtr, NULL);
    glShaderSource(fragmentShader, 1, &fragSrcPtr, NULL);
    glCompileShader(vertexShader);
    glCompileShader(fragmentShader);
    if (checkShaderCompilation(vertexShader) || checkShaderCompilation(fragmentShader)) {
        return;
    }

    // Create a program and link it with relevant shaders attached
    unsigned int shaderProgram{glCreateProgram()};
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    if (checkProgramLinking(shaderProgram)) {
        return;
    }

    // Update this shaders id if all succeeded
    this->id = shaderProgram;
    // Clear shaders
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::use() {
    glUseProgram(this->id);
}