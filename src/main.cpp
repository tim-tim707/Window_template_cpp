#include "main.h"

#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <glm/glm.hpp>

#include "types.h"
#include "graphics.h"
#include "geometry.h"
#include "input_callbacks.h"
#include "debug_gui.h"

int main(void) {
    if (graphics::init() != 0)
        return 1;

    GLFWwindow *window = glfwGetCurrentContext();

    App app{
        .geometryState = geometry::init(),
    };

    glfwSetWindowUserPointer(window, &app);

    while (glfwWindowShouldClose(window) != GLFW_TRUE) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        main_loop(app);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Something weird with swap buffers performances when camera is close to 0-0-0. NaNs ?
        glfwSwapBuffers(window);
    }

    graphics::shutdown(window);

    return 0;
}

void main_loop(App &app) {
    if (!app.guiState.runLoop) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        debug_gui::draw(app);// Still run the gui
        return;
    }

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    moveCamera(app.camera);

    graphics::draw(app.camera, app.geometryState);

    debug_gui::draw(app);
}
