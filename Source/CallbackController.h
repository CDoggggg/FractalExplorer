#pragma once

#include "Template/Window.h"

#include "RendererController.h"

class CallbackController final : public CallbackInterface {
public:
    explicit CallbackController(RendererController& rendererController, GLFWwindow* windowPtr) : rendererController(rendererController), windowPtr(windowPtr) {}

    void keyCallback(int key, int scancode, int action, int mods) override;
    void mouseButtonCallback(int button, int action, int mods) override;
    void cursorPosCallback(double xPos, double yPos) override;
    void scrollCallback(double xOffset, double yOffset) override;
    void windowSizeCallback(int width, int height) override;

private:
    RendererController& rendererController;
    GLFWwindow* windowPtr;
};