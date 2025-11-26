#include "input_callbacks.h"

#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include "imgui_impl_glfw.h"
#include <glm/glm.hpp>

#include "types.h"

static int prev_window_x = 0;
static int prev_window_y = 0;
static int prev_window_width = 0;
static int prev_window_height = 0;

// Removes delay of REPEAT by storing the state ourselves
static bool wKeyPressed = false;
static bool aKeyPressed = false;
static bool sKeyPressed = false;
static bool dKeyPressed = false;
static bool spaceKeyPressed = false;
static bool leftShiftKeyPressed = false;
static bool leftCtrKeyPressed = false;

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (ImGui::GetIO().WantCaptureKeyboard) {
        ImGui_ImplGlfw_KeyCallback(window, key, scancode, action, mods);
        return;
    }
    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_W:
                wKeyPressed = true;
                break;
            case GLFW_KEY_A:
                aKeyPressed = true;
                break;
            case GLFW_KEY_S:
                sKeyPressed = true;
                break;
            case GLFW_KEY_D:
                dKeyPressed = true;
                break;
            case GLFW_KEY_SPACE:
                spaceKeyPressed = true;
                break;
            case GLFW_KEY_LEFT_SHIFT:
                leftShiftKeyPressed = true;
                break;
            case GLFW_KEY_LEFT_CONTROL:
                leftCtrKeyPressed = true;
                break;
        }
    }

    if (action == GLFW_RELEASE) {
        switch (key) {
            case GLFW_KEY_W:
                wKeyPressed = false;
                break;
            case GLFW_KEY_A:
                aKeyPressed = false;
                break;
            case GLFW_KEY_S:
                sKeyPressed = false;
                break;
            case GLFW_KEY_D:
                dKeyPressed = false;
                break;
            case GLFW_KEY_SPACE:
                spaceKeyPressed = false;
                break;
            case GLFW_KEY_LEFT_SHIFT:
                leftShiftKeyPressed = false;
                break;
            case GLFW_KEY_LEFT_CONTROL:
                leftCtrKeyPressed = false;
                break;
        }
    }

    if (key == GLFW_KEY_ENTER && action == GLFW_PRESS && mods & GLFW_MOD_ALT) {
        bool fullscreen = glfwGetWindowMonitor(window);
        if (!fullscreen) {
            glfwGetWindowPos(window, &prev_window_x, &prev_window_y);
            glfwGetWindowSize(window, &prev_window_width, &prev_window_height);
            GLFWmonitor *monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode *mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height,
                                 mode->refreshRate);
        } else {
            glfwSetWindowMonitor(window, NULL, prev_window_x, prev_window_y, prev_window_width,
                                 prev_window_height, 0);
        }
    }
}

static bool leftMouseButtonPressed = false;
static double lastX = 0.0;
static double lastY = 0.0;

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods) {
    if (ImGui::GetIO().WantCaptureMouse) {
        ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
        return;
    }

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (!leftMouseButtonPressed) {
            leftMouseButtonPressed = true;
            glfwGetCursorPos(window, &lastX, &lastY);
        }
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        leftMouseButtonPressed = false;
    }
}

void mouse_pos_callback(GLFWwindow *window, double xposIn, double yposIn) {
    ImGui_ImplGlfw_CursorPosCallback(window, xposIn, yposIn);

    if (leftMouseButtonPressed) {
        App *app = (App *) glfwGetWindowUserPointer(window);

        double xpos;
        double ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        float xoffset = lastX - xpos;
        float yoffset = lastY - ypos;
        lastX = xpos;
        lastY = ypos;

        app->camera.yaw += 0.1 * xoffset;
        if (app->camera.yaw > 360)
            app->camera.yaw -= 360;

        app->camera.pitch += 0.1 * yoffset;
        if (app->camera.pitch < -90)
            app->camera.pitch = -90;
        if (app->camera.pitch > 90)
            app->camera.pitch = 90;

        // Update camera front for correct movement
        glm::vec3 direction;
        float yaw_rad = app->camera.yaw * 3.141592 / 180;
        float cosY = cos(yaw_rad);
        float sinY = sin(yaw_rad);
        direction.x = -sinY;
        direction.y = 0;
        direction.z = -cosY;
        direction = glm::normalize(direction);

        app->camera.front = direction;
    }
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
    (void) window;
    (void) xoffset;
    App *app = (App *) glfwGetWindowUserPointer(window);

    app->camera.speed += yoffset / 100;
    if (app->camera.speed < 0.0)
        app->camera.speed = 0.0;
}

void moveCamera(Camera &camera) {
    float localCameraSpeed = camera.speed;
    if (wKeyPressed) {
        camera.pos = camera.pos + camera.front * localCameraSpeed;
    }
    if (aKeyPressed) {
        glm::vec3 tmp = glm::cross(camera.front, camera.up);
        tmp = glm::normalize(tmp);
        camera.pos = camera.pos + tmp * (-localCameraSpeed);
    }
    if (sKeyPressed) {
        camera.pos = camera.pos + camera.front * (-localCameraSpeed);
    }
    if (dKeyPressed) {
        glm::vec3 tmp = glm::cross(camera.front, camera.up);
        tmp = glm::normalize(tmp);
        camera.pos = camera.pos + tmp * localCameraSpeed;
    }
    if (spaceKeyPressed) {
        camera.pos = camera.pos + camera.up * localCameraSpeed;
    }
    if (leftShiftKeyPressed) {
        camera.pos = camera.pos + camera.up * -localCameraSpeed;
    }

    camera.update();
}

void GLAPIENTRY glDebugMessageCallback_fun(GLenum source, GLenum type, GLuint id, GLenum severity,
                                           GLsizei length, const GLchar *message,
                                           const void *userParam) {
    (void) length;
    (void) userParam;
    const char *source_str = "UNKNOWN";

    switch (source) {
        case GL_DEBUG_SOURCE_API:
            source_str = "API";
            break;

        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
            source_str = "WINDOW SYSTEM";
            break;

        case GL_DEBUG_SOURCE_SHADER_COMPILER:
            source_str = "SHADER COMPILER";
            break;

        case GL_DEBUG_SOURCE_THIRD_PARTY:
            source_str = "THIRD PARTY";
            break;

        case GL_DEBUG_SOURCE_APPLICATION:
            source_str = "APPLICATION";
            break;
    }

    const char *type_str = "UNKNOWN";
    switch (type) {
        case GL_DEBUG_TYPE_ERROR:
            type_str = "ERROR";
            break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
            type_str = "DEPRECATED_BEHAVIOR";
            break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
            type_str = "UNDEFINED_BEHAVIOR";
            break;
        case GL_DEBUG_TYPE_PORTABILITY:
            type_str = "PORTABILITY";
            break;
        case GL_DEBUG_TYPE_PERFORMANCE:
            type_str = "PERFORMANCE";
            break;
        case GL_DEBUG_TYPE_OTHER:
            type_str = "OTHER";
            break;
        case GL_DEBUG_TYPE_MARKER:
            type_str = "MARKER";
            break;
    }

    const char *severity_str = "UNKNOWN";
    switch (severity) {
        case GL_DEBUG_SEVERITY_LOW:
            severity_str = "LOW";
            break;
        case GL_DEBUG_SEVERITY_MEDIUM:
            severity_str = "MEDIUM";
            break;
        case GL_DEBUG_SEVERITY_HIGH:
            severity_str = "HIGH";
            break;
        case GL_DEBUG_SEVERITY_NOTIFICATION:
            severity_str = "NOTIFICATION";
            break;
    }

    // Filter out OTHER NOTIFICATION API
    if (type == GL_DEBUG_TYPE_OTHER && severity == GL_DEBUG_SEVERITY_NOTIFICATION &&
        source == GL_DEBUG_SOURCE_API) {
        return;
    }
    // Filter out debugGroupMarker NOTIFICATION API
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION && source == GL_DEBUG_SOURCE_APPLICATION) {
        return;
    }
    // Filter out PERFORMANCE MEDIUM API (usually shader recompilation)
    if (type == GL_DEBUG_TYPE_PERFORMANCE && severity == GL_DEBUG_SEVERITY_MEDIUM &&
        source == GL_DEBUG_SOURCE_API) {
        return;
    }

    printf("[OpenGL](%d, %s) %s (%s): %s\n", id, type_str, severity_str, source_str, message);
}
