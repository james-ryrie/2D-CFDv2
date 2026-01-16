cmake_minimum_required(VERSION 3.16)
project(grid_app LANGUAGES C CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Gather sources
file(GLOB SRC_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

# Executable
add_executable(${PROJECT_NAME} ${SRC_FILES})

# GLAD (static library)
add_library(glad STATIC "${CMAKE_SOURCE_DIR}/lib/glad/src/glad.c")
target_include_directories(glad PUBLIC "${CMAKE_SOURCE_DIR}/lib/glad/include")
target_include_directories(grid_app PRIVATE "${CMAKE_SOURCE_DIR}/lib/glm")

# OpenGL
find_package(OpenGL REQUIRED)

# GLFW: try CMake config first, then pkg-config fallback
find_package(glfw3 QUIET CONFIG)
if(glfw3_FOUND)
    # The GLFW CMake config typically provides an imported target named 'glfw'
    set(GLFW_TARGET glfw)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GLFW3 REQUIRED IMPORTED_TARGET glfw3)
    set(GLFW_TARGET PkgConfig::GLFW3)
endif()

# Project includes (if you have headers under include/)
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Link everything
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glad
        OpenGL::GL
        ${GLFW_TARGET}
)

# Optional: stricter warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    target_compile_options(glad PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(glad PRIVATE -Wall -Wextra -Wpedantic)
endif()
