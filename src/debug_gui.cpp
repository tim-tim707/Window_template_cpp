#include "debug_gui.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include "types.h"

namespace debug_gui {
    void draw(App &app) {
        ImGui::Checkbox("Run main loop", &app.guiState.runLoop);

        ImGui::Text("FPS %f", ImGui::GetIO().Framerate);
        ImGui::Text("Camera params: pos(%2f, %2f, %2f), yaw,pitch (%2f, %2f)", app.camera.pos.x,
                    app.camera.pos.y, app.camera.pos.z, app.camera.yaw, app.camera.pitch);
    }
}// namespace debug_gui
