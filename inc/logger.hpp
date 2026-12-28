#pragma once

#include <chrono>
#include <source_location>
#include <string_view>

void error(
    const std::string_view msg,
    const std::source_location call_location = std::source_location::current(),
    const std::chrono::sys_time<std::chrono::nanoseconds> timestamp =
        std::chrono::system_clock::now()
);

void warning(
    const std::string_view msg,
    const std::source_location call_location = std::source_location::current(),
    const std::chrono::sys_time<std::chrono::nanoseconds> timestamp =
        std::chrono::system_clock::now()
);

void info(
    const std::string_view msg,
    const std::chrono::sys_time<std::chrono::nanoseconds> timestamp =
        std::chrono::system_clock::now()
);