#pragma once

#include "Template/Geometry.h"
#include "Fractals/Controllers/SierpinskiTriangle/SierpinskiTriangleController.h"
#include "Fractals/Controllers/SierpinskiCarpet/SierpinskiCarpetController.h"
#include "Fractals/Controllers/KochAntiSnowflake/KochAntiSnowflakeController.h"
#include "Fractals/Controllers/RosetteFractal/RosetteFractalController.h"
#include "Fractals/Controllers/FractalTree/FractalTreeController.h"

enum Scene {
    SierpinskiTriangle,
    SierpinskiCarpet,
    KochAntiSnowflake,
    RosetteFractal,
    FractalTree
};

class RendererController {
public:
    RendererController(const int windowWidth, const int windowHeight) : kasController(windowWidth, windowHeight), ftController(windowWidth, windowHeight) {}
    ~RendererController() = default;

    [[nodiscard]] Scene GetCurrentScene() const;

    bool NextScene();
    bool PreviousScene();

    [[nodiscard]] bool NextIteration();
    [[nodiscard]] bool PreviousIteration();

    void ToggleImGUI();

    void ComputeVertexData();
    void ComputeColorData();
    void ComputeAll();

    void PushVertexDataToGPU();
    void PushColorDataToGPU();
    void PushAllToGPU();

    void ComputeAllAndPush();

    void ResizeVertices(int width, int height);

    void Render();

private:
    CPU_Geometry cpuGeom;
    GPU_Geometry gpuGeom;
    SierpinskiTriangleController stController;
    SierpinskiCarpetController scController;
    KochAntiSnowflakeController kasController;
    RosetteFractalController rfController;
    FractalTreeController ftController;

    Scene currentScene = SierpinskiTriangle;

    bool doShowImGUI = true;
};
