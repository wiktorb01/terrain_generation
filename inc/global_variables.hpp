#pragma once

#include "window.hpp"
#include <string_view>

enum class BuildType { Debug, Release };

consteval BuildType parseBuildType() noexcept {
    constexpr std::string_view preset = CMAKE_BUILD_TYPE;
    if (preset == "Debug") {
        return BuildType::Debug;
    }
    return BuildType::Release;
}

constexpr BuildType BUILD_TYPE = parseBuildType();

extern Window main_window;
