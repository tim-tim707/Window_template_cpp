#include "shaders.h"

#include <optional>
#include <string>
#include <fstream>
#include <sstream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace shaders {

    std::optional<GLuint> compile(GLsizei vertexCount, const GLchar **vertexShaderSource,
                                  GLsizei fragmentCount, const GLchar **fragmentShaderSource) {
        GLuint program = glCreateProgram();

        GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex_shader, vertexCount, vertexShaderSource, nullptr);
        glCompileShader(vertex_shader);
        GLint status = 0;
        glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &status);
        if (status != GL_TRUE) {
            int length = 0;
            glGetShaderiv(vertex_shader, GL_INFO_LOG_LENGTH, &length);
            std::string error(length, '\0');
            glGetShaderInfoLog(vertex_shader, error.size(), nullptr, error.data());

            printf("vertex shader: %s\n", error.c_str());

            return std::nullopt;
        }

        GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment_shader, fragmentCount, fragmentShaderSource, nullptr);
        glCompileShader(fragment_shader);
        glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &status);
        if (status != GL_TRUE) {
            int length = 0;
            glGetShaderiv(fragment_shader, GL_INFO_LOG_LENGTH, &length);

            std::string error(length, '\0');
            glGetShaderInfoLog(fragment_shader, error.size(), nullptr, error.data());

            printf("fragment shader: %s\n", error.c_str());

            return std::nullopt;
        }

        glAttachShader(program, vertex_shader);
        glAttachShader(program, fragment_shader);
        glLinkProgram(program);

        glGetProgramiv(program, GL_LINK_STATUS, &status);
        if (status != GL_TRUE) {
            int length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

            std::string error(length, '\0');
            glGetProgramInfoLog(program, error.size(), nullptr, error.data());

            printf("shader linking: %s\n", error.c_str());
            return std::nullopt;
        }

        return program;
    }

    Shader compileCube(void) {
        std::string vertex_shader_source_s = readFileAsString("../assets/shaders/simpleCube.vert");
        std::string fragment_shader_source_s =
            readFileAsString("../assets/shaders/simpleCube.frag");
        const char *vertex_shader_source = vertex_shader_source_s.c_str();
        const char *fragment_shader_source = fragment_shader_source_s.c_str();

        const std::string defines = std::string("");

        const char *vertex_sources[]{"#version 430\n", defines.c_str(), vertex_shader_source};
        const char *fragment_sources[]{"#version 430\n", defines.c_str(), fragment_shader_source};

        std::optional<GLuint> program_opt = compile(std::size(vertex_sources), vertex_sources,
                                                    std::size(fragment_sources), fragment_sources);
        if (!program_opt.has_value()) {
            printf("Could not compile simple cube shader\n");
            std::abort();
        }
        GLuint program = program_opt.value();

        Shader shader{
            .handle = program,
            .view_proj_matrix_pos = glGetUniformLocation(program, "viewProjMatrix"),
        };

        return shader;
    }

    std::string readFileAsString(const char *filepath) {
        std::ifstream stream(filepath);
        if (!stream.is_open()) {
            printf("Cannot open %s. Does the file exist ?\n", filepath);
            std::abort();
        }
        std::stringstream buffer;
        buffer << stream.rdbuf();

        return buffer.str();
    }
}// namespace shaders
