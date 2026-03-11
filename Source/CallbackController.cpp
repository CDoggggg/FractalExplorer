#include "CallbackController.h"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

void CallbackController::keyCallback(const int key, const int scancode, const int action, const int mods) {
    ImGui_ImplGlfw_KeyCallback(windowPtr, key, scancode, action, mods);
    if (!ImGui::GetIO().WantCaptureKeyboard) {
        bool doComputeNewData = false;

        if (key == GLFW_KEY_LEFT && action == GLFW_PRESS)  doComputeNewData = rendererController.PreviousIteration();
        if (key == GLFW_KEY_RIGHT && action == GLFW_PRESS) doComputeNewData = rendererController.NextIteration();

        if (key == GLFW_KEY_DOWN && action == GLFW_PRESS) doComputeNewData = rendererController.PreviousScene();
        if (key == GLFW_KEY_UP && action == GLFW_PRESS)	  doComputeNewData = rendererController.NextScene();

        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) rendererController.ToggleImGUI();

        if (doComputeNewData) rendererController.ComputeAllAndPush();
    }
}

void CallbackController::mouseButtonCallback(const int button, const int action, const int mods) {
    ImGui_ImplGlfw_MouseButtonCallback(windowPtr, button, action, mods);
}

void CallbackController::cursorPosCallback(const double xPos, const double yPos) {
    ImGui_ImplGlfw_CursorPosCallback(windowPtr, xPos, yPos);
}

void CallbackController::scrollCallback(const double xOffset, const double yOffset) {
    ImGui_ImplGlfw_ScrollCallback(windowPtr, xOffset, yOffset);
}

void CallbackController::windowSizeCallback(const int width, const int height) {
    CallbackInterface::windowSizeCallback(width, height);

    rendererController.ResizeVertices(width, height);
    rendererController.ComputeVertexData();
    rendererController.PushVertexDataToGPU();
}