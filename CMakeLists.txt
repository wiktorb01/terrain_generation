cmake_minimum_required(VERSION 4.2)
project(MapGeneration LANGUAGES C CXX)

# Enforce standard standards
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "debug")
endif()

# -----------------------------------------------------------------------------
# Dependency Configuration
# -----------------------------------------------------------------------------


include(FetchContent)

find_package(glfw 3.5.1 QUIET)
if(NOT glfw_FOUND)
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.5.1
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(glfw)
endif()

# Disable GLFW unnecessary extras (docs, tests, examples) to speed up builds
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

find_package(glm CONFIG QUIET)
if(NOT glm_FOUND)
    FetchContent_Declare(
        glm
        GIT_REPOSITORY	https://github.com/g-truc/glm.git
        GIT_TAG 	1.0.3 #refs/tags/1.0.1
    )
    FetchContent_MakeAvailable(glm)
endif()

add_subdirectory("thirdparty/glad")

# Locate system OpenGL libraries (creates the imported target OpenGL::GL)
find_package(OpenGL REQUIRED)

# Collect sources
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

# Define executable target (MUST be declared before target_* commands)
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Include project headers
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# Project root path macro for asset resolution
target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    RESOURCES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources"
    SHADERS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources/shaders"
    CMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
)

# Link dependencies
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw            # Exported by thirdparty/glfw CMakeLists
    glad            # Exported by thirdparty/glad CMakeLists
    glm             # Exported by thirdparty/glm CMakeLists
    OpenGL::GL      # Platform OpenGL context (links libGL / opengl32 / Cocoa)
)