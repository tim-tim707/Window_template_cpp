#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

typedef struct ImguiState {
    bool runLoop{true};
} ImguiState;

typedef struct Camera {
    glm::vec3 pos = {12.0, 0.0, 0.0};
    glm::vec3 front = {-0.99, 0, 0.0};
    glm::vec3 up = {0, 1, 0};
    float yaw = -280;
    float pitch = 0;
    float speed = 1.0;

    float fov{90.0};
    float aspect_ratio{1.0};
    float zNear{0.01};
    float zFar{1000.0};

    glm::mat4 projection{};
    glm::mat4 view{};
    glm::mat4 viewProjection{};

    void viewFromTransforms() {
        float yaw_rad = yaw * 3.141592 / 180.0;
        float pitch_rad = pitch * 3.141592 / 180.0;
        float sinY = sin(yaw_rad);
        float cosY = cos(yaw_rad);
        float sinP = sin(pitch_rad);
        float cosP = cos(pitch_rad);

        glm::vec3 xAxis = {cosY, 0, -sinY};
        glm::vec3 yAxis = {sinY * sinP, cosP, cosY * sinP};
        glm::vec3 zAxis = {sinY * cosP, -sinP, cosP * cosY};
        // Y UP !
        view = {
            {xAxis.x, yAxis.x, zAxis.x, 0},
            {xAxis.y, yAxis.y, zAxis.y, 0},
            {xAxis.z, yAxis.z, zAxis.z, 0},
            {-glm::dot(xAxis, pos), -glm::dot(yAxis, pos), -glm::dot(zAxis, pos), 1},
        };
    };

    void update() {
        projection = glm::perspective(fov, aspect_ratio, zNear, zFar);
        viewFromTransforms();
        viewProjection = projection * view;
    }
} Camera;

typedef struct Shader {
    GLuint handle{0};
    GLint view_proj_matrix_pos{-1};
} Shader;

typedef struct Geometry_gl {
    Shader shader{};
    GLuint VAO{0};
    GLuint VBO{0};
    size_t nb_indices{0};
    GLuint EBO{0};
} Geometry_gl;

typedef struct App {
    ImguiState guiState{};
    Geometry_gl geometryState{};
    Camera camera{};
} App;
