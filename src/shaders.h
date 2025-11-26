#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <string>
#include "types.h"

namespace shaders {
    std::string readFileAsString(const char *filepath);
    std::optional<GLuint> compile(GLsizei vertexCount, const GLchar **vertexShaderSource,
                                  GLsizei fragmentCount, const GLchar **fragmentShaderSource);

    Shader compileCube(void);
}// namespace shaders
