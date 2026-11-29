cmake_minimum_required(VERSION 3.20)
project(NeuralViewer LANGUAGES CXX)

#CONFIG
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#PACKAGES
find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(Stb REQUIRED)

#FILE GLOBBING
file(GLOB_RECURSE CPP_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CPP_H   CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp")

#EXECUTABLE
add_executable(${PROJECT_NAME}
    ${CPP_SRC}
    ${CPP_H}
)

#PCH
target_precompile_headers(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/PCH.hpp")

#HEADER INCLUDES
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${Stb_INCLUDE_DIR}
)

#LINKING
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    imgui::imgui
)

#CONFORMANCE FLAGS - for GCC CLANG compatibility hate you Microsoft
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /permissive-
        /Zc:__cplusplus
        /Zc:preprocessor
        /Zc:lambda
        /Zc:inline
        /volatile:iso
        /utf-8
        /W4
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()