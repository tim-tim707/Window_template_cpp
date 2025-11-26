# mkdir build && cd build && set CC=C:\msys64\clang64\bin\clang.exe && set CXX=C:\msys64\clang64\bin\clang++.exe && cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_USER_MAKE_RULES_OVERRIDE=ClangOverrides.txt .. && ninja && \ window_template.exe
cmake_minimum_required(VERSION 3.16)
project(window_template)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

set(CMAKE_C_FLAGS_DEBUG          "-g")
set(CMAKE_C_FLAGS_RELEASE        "-O3 -DNDEBUG")
set(CMAKE_C_FLAGS_MINSIZEREL     "-Os -DNDEBUG")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O2 -g")

set(CMAKE_CXX_FLAGS_DEBUG          "-g")
set(CMAKE_CXX_FLAGS_RELEASE        "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_MINSIZEREL     "-Os -DNDEBUG")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O2 -g")

add_link_options(-static -static-libgcc)

set(MyDebugger "OFF")   # or ON manually

if (MyDebugger)
    message(STATUS "Debugger mode enabled — sanitizers OFF")
else()
    message(STATUS "Sanitizers enabled (ASan)")
    add_compile_options(-fsanitize=address)
    add_link_options(-fsanitize=address)
endif()

add_library(glad STATIC glad/src/glad.c)
target_include_directories(glad PUBLIC glad/include)

add_subdirectory(glfw-master)

add_subdirectory(glm)

file(GLOB IMGUI_SOURCES imgui-1.91.1/*.cpp)
add_library(imgui STATIC
    ${IMGUI_SOURCES}
    imgui-1.91.1/backends/imgui_impl_glfw.cpp
    imgui-1.91.1/backends/imgui_impl_opengl3.cpp
    imgui-1.91.1/misc/cpp/imgui_stdlib.cpp
)
target_include_directories(imgui PUBLIC
    imgui-1.91.1
    imgui-1.91.1/misc/cpp
    imgui-1.91.1/backends
)
target_link_libraries(imgui PUBLIC glfw)

set(SOURCES
    src/debug_gui.cpp
    src/input_callbacks.cpp
    src/geometry.cpp
    src/shaders.cpp
    src/graphics.cpp
    src/main.cpp
)

add_executable(window_template ${SOURCES})

target_link_libraries(window_template PRIVATE
    imgui
    opengl32
    glad
    glfw
    glm::glm
)

target_link_options(window_template PRIVATE "-Wl,--kill-at")
