#include <chrono>
#include <format>
#include <iostream>
#include <ratio>
#include <source_location>
#include <string_view>

#include <global_variables.hpp>
#include <logger.hpp>

/**
 * @brief Underneath is the message system implementation.
 */
static inline constexpr std::string_view ERROR = "[ERROR] [{:%F %H:%M:%S}] [{} at {}:{}:{}] {}\n";
static inline constexpr std::string_view WARNING =
    "[WARNING] [{:%F %H:%M:%S}] [{} at {}:{}:{}] {}\n";
static inline constexpr std::string_view INFO = "[INFO] [{:%F %H:%M:%OS}] {}\n";

void error(
    const std::string_view msg,
    const std::source_location call_location,
    const std::chrono::sys_time<std::chrono::nanoseconds> timestamp
) {
    if constexpr (BUILD_TYPE == BuildType::Debug) {
        using centiseconds = std::chrono::duration<std::chrono::system_clock::rep, std::centi>;
        std::cerr << std::format(
            ERROR,
            std::chrono::floor<centiseconds>(timestamp),
            call_location.file_name(),
            call_location.function_name(),
            call_location.line(),
            call_location.column(),
            msg
        );
    }
}

void warning(
    const std::string_view msg,
    const std::source_location call_location,
    const std::chrono::sys_time<std::chrono::nanoseconds> timestamp
) {
    if constexpr (BUILD_TYPE == BuildType::Debug) {
        using centiseconds = std::chrono::duration<std::chrono::system_clock::rep, std::centi>;
        std::cerr << std::format(
            WARNING,
            std::chrono::floor<centiseconds>(timestamp),
            call_location.file_name(),
            call_location.function_name(),
            call_location.line(),
            call_location.column(),
            msg
        );
    }
}

void info(
    const std::string_view msg, const std::chrono::sys_time<std::chrono::nanoseconds> timestamp
) {
    if constexpr (BUILD_TYPE == BuildType::Debug) {
        using centiseconds = std::chrono::duration<std::chrono::system_clock::rep, std::centi>;
        std::cout << std::format(INFO, std::chrono::floor<centiseconds>(timestamp), msg);
    }
}