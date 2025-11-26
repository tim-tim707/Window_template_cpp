#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "types.h"

namespace graphics {
    int init(void);
    void shutdown(GLFWwindow *window);
    void draw(Camera &camera, Geometry_gl &state);
}// namespace graphics
