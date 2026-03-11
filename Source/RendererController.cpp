#include "RendererController.h"

#include "ImGUIHelper/ImGUIHelper.h"

Scene RendererController::GetCurrentScene() const {return currentScene;}

bool RendererController::NextScene() {
    bool doComputeNewData = true;

    switch (currentScene) {
        case SierpinskiTriangle:
            currentScene = SierpinskiCarpet;
            break;
        case SierpinskiCarpet:
            currentScene = KochAntiSnowflake;
            break;
        case KochAntiSnowflake:
            currentScene = RosetteFractal;
            break;
        case RosetteFractal:
            currentScene = FractalTree;
            break;
        case FractalTree:
            doComputeNewData = false;
    }

    return doComputeNewData;
}

bool RendererController::PreviousScene() {
    bool doComputeNewData = true;

    switch (currentScene) {
        case SierpinskiTriangle:
            doComputeNewData = false;
            break;
        case SierpinskiCarpet:
            currentScene = SierpinskiTriangle;
            break;
        case KochAntiSnowflake:
            currentScene = SierpinskiCarpet;
            break;
        case RosetteFractal:
            currentScene = KochAntiSnowflake;
            break;
        case FractalTree:
            currentScene = RosetteFractal;
    }

    return doComputeNewData;
}

bool RendererController::NextIteration() {
    bool isRenderingNecessary = false;

    switch (currentScene) {
        case SierpinskiTriangle:
            isRenderingNecessary = stController.GoToNextIteration();
            break;
        case SierpinskiCarpet:
            isRenderingNecessary = scController.GoToNextIteration();
            break;
        case KochAntiSnowflake:
            isRenderingNecessary = kasController.GoToNextIteration();
            break;
        case RosetteFractal:
            isRenderingNecessary = rfController.GoToNextIteration();
            break;
        case FractalTree:
            isRenderingNecessary = ftController.GoToNextIteration();
    }

    return isRenderingNecessary;
}

bool RendererController::PreviousIteration()  {
    bool isRenderingNecessary = false;

    switch (currentScene) {
        case SierpinskiTriangle:
            isRenderingNecessary = stController.GoToPreviousIteration();
            break;
        case SierpinskiCarpet:
            isRenderingNecessary = scController.GoToPreviousIteration();
            break;
        case KochAntiSnowflake:
            isRenderingNecessary = kasController.GoToPreviousIteration();
            break;
        case RosetteFractal:
            isRenderingNecessary = rfController.GoToPreviousIteration();
            break;
        case FractalTree:
            isRenderingNecessary = ftController.GoToPreviousIteration();
    }

    return isRenderingNecessary;
}

void RendererController::ToggleImGUI() {doShowImGUI = !doShowImGUI;}

void RendererController::ComputeVertexData()  {
    switch (currentScene) {
        case SierpinskiTriangle:
            stController.GenerateVertexData(cpuGeom.verts);
            break;
        case SierpinskiCarpet:
            scController.GenerateVertexData(cpuGeom.verts);
            break;
        case KochAntiSnowflake:
            kasController.GenerateVertexData(cpuGeom.verts);
            break;
        case RosetteFractal:
            rfController.GenerateVertexData(cpuGeom.verts);
            break;
        case FractalTree:
            ftController.GenerateVertexData(cpuGeom.verts);
    }
}

void RendererController::ComputeColorData()  {
    switch (currentScene) {
        case SierpinskiTriangle:
            stController.GenerateColorData(cpuGeom.cols);
            break;
        case SierpinskiCarpet:
            scController.GenerateColorData(cpuGeom.cols);
            break;
        case KochAntiSnowflake:
            kasController.GenerateColorData(cpuGeom.cols);
            break;
        case RosetteFractal:
            rfController.GenerateColorData(cpuGeom.cols);
            break;
        case FractalTree:
            ftController.GenerateColorData(cpuGeom.cols);
    }
}

void RendererController::ComputeAll() {
    ComputeVertexData();
    ComputeColorData();
}

void RendererController::PushVertexDataToGPU()  {
    gpuGeom.setVerts(cpuGeom.verts);
}

void RendererController::PushColorDataToGPU()  {
    gpuGeom.setCols(cpuGeom.cols);
}

void RendererController::PushAllToGPU() {
    PushVertexDataToGPU();
    PushColorDataToGPU();
}

void RendererController::ComputeAllAndPush() {
    ComputeAll();
    PushAllToGPU();
}

void RendererController::ResizeVertices(const int width, const int height) {
    stController.ResizeVertices(width, height);
    scController.ResizeVertices(width, height);
    kasController.ResizeVertices(width, height);
    rfController.ResizeVertices(width, height);
    ftController.ResizeVertices(width, height);
}

void RendererController::Render()  {
    gpuGeom.bind();

    glEnable(GL_FRAMEBUFFER_SRGB); // Expect Colour to be encoded in sRGB standard (as opposed to RGB)
    // https://www.viewsonic.com/library/creative-work/srgb-vs-adobe-rgb-which-one-to-use/
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear render screen (all zero) and depth (all max depth)

    switch (currentScene) {
        case SierpinskiTriangle:
            if (doShowImGUI) {
                ImGUIHelper::ImGUIStart();

                if (stController.DrawAndCheckImGUIFractalControls()) ComputeAllAndPush();
                glDrawArrays(GL_TRIANGLES, 0, stController.GetNumberOfVertexGroups() * stController.GetVertexGroupSize());

                ImGUIHelper::ImGUIEnd();
            } else {
                glDrawArrays(GL_TRIANGLES, 0, stController.GetNumberOfVertexGroups() * stController.GetVertexGroupSize());
            }
            break;
        case SierpinskiCarpet:
            if (doShowImGUI) {
                ImGUIHelper::ImGUIStart();

                if (scController.DrawAndCheckImGUIFractalControls()) ComputeAllAndPush();
                for (int squareInd = 0; squareInd < scController.GetNumberOfVertexGroups(); squareInd++) {
                    glDrawArrays(GL_TRIANGLE_STRIP, squareInd * scController.GetVertexGroupSize(), scController.GetVertexGroupSize());
                }

                ImGUIHelper::ImGUIEnd();
            } else {
                for (int squareInd = 0; squareInd < scController.GetNumberOfVertexGroups(); squareInd++) {
                    glDrawArrays(GL_TRIANGLE_STRIP, squareInd * scController.GetVertexGroupSize(), scController.GetVertexGroupSize());
                }
            }
            break;
        case KochAntiSnowflake:
            if (doShowImGUI) {
                ImGUIHelper::ImGUIStart();

                if (kasController.DrawAndCheckImGUIFractalControls()) ComputeAllAndPush();
                glDrawArrays(GL_LINE_LOOP, 0, kasController.GetNumberOfVertexGroups());

                ImGUIHelper::ImGUIEnd();
            } else {
                glDrawArrays(GL_LINE_LOOP, 0, kasController.GetNumberOfVertexGroups());
            }
            break;
        case RosetteFractal:
            if (doShowImGUI) {
                ImGUIHelper::ImGUIStart();

                if (rfController.DrawAndCheckImGUIFractalControls()) ComputeAllAndPush();
                for (int squareInd = 0; squareInd < rfController.GetNumberOfVertexGroups(); squareInd++) {
                    glDrawArrays(GL_TRIANGLE_STRIP, squareInd * rfController.GetVertexGroupSize(), rfController.GetVertexGroupSize());
                }

                ImGUIHelper::ImGUIEnd();
            } else {
                for (int squareInd = 0; squareInd < rfController.GetNumberOfVertexGroups(); squareInd++) {
                    glDrawArrays(GL_TRIANGLE_STRIP, squareInd * rfController.GetVertexGroupSize(), rfController.GetVertexGroupSize());
                }
            }
            break;
        case FractalTree:
            if (doShowImGUI) {
                ImGUIHelper::ImGUIStart();

                if (ftController.DrawAndCheckImGUIFractalControls()) ComputeAllAndPush();
                glDrawArrays(GL_LINES, 0, ftController.GetNumberOfVertexGroups() * ftController.GetVertexGroupSize());

                ImGUIHelper::ImGUIEnd();
            } else {
                glDrawArrays(GL_LINES, 0, ftController.GetNumberOfVertexGroups() * ftController.GetVertexGroupSize());
            }
    }

    glDisable(GL_FRAMEBUFFER_SRGB); // disable sRGB for things like imgui (if used)
}