#include "graphics.h"

#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include "types.h"

#include "input_callbacks.h"

namespace graphics {
    static void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
        (void) window;
        glViewport(0, 0, width, height);
    }

    int init(void) {
        glfwInit();
        {// Core compatibility for RenderDocs
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
            glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);// OpenGL debug callback
        }

        constexpr int width = 640;
        constexpr int height = 480;

        GLFWwindow *window = glfwCreateWindow(width, height, "default window", NULL, NULL);
        if (!window) {
            return 1;
        }
        glfwMakeContextCurrent(window);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init();

        glfwSwapInterval(1);
        gladLoadGLLoader((GLADloadproc) glfwGetProcAddress);
        const GLubyte *glRenderer = glGetString(GL_RENDERER);
        const GLubyte *glVersion = glGetString(GL_VERSION);
        printf("GL Renderer: %s \nGL Version: %s\n", glRenderer, glVersion);

        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(glDebugMessageCallback_fun, 0);

        glfwSetKeyCallback(window, key_callback);
        glfwSetMouseButtonCallback(window, mouse_button_callback);
        glfwSetCursorPosCallback(window, mouse_pos_callback);
        glfwSetScrollCallback(window, scroll_callback);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

        glfwMaximizeWindow(window);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        return 0;
    }

    void shutdown(GLFWwindow *window) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        glfwDestroyWindow(window);
        glfwTerminate();
    }

    void draw(Camera &camera, Geometry_gl &state) {
        glUseProgram(state.shader.handle);

        glUniformMatrix4fv(state.shader.view_proj_matrix_pos, 1, GL_FALSE,
                           (float *) &camera.viewProjection);

        glBindVertexArray(state.VAO);

        glDrawElementsInstanced(GL_TRIANGLES, state.nb_indices, GL_UNSIGNED_INT, 0, 1);

        glBindVertexArray(0);
        glUseProgram(0);
    }
}// namespace graphics
