#include "SierpinskiCarpetController.h"

#include "backends/imgui_impl_opengl3.h"
#include "../../../ImGUIHelper/ImGUIHelper.h"

int SierpinskiCarpetController::GetVertexGroupSize() const {
    return vertexGroupSize;
}

void SierpinskiCarpetController::ResizeVertices(const int width, const int height) {
    rootTopLeftVertex     = glm::vec3(-1.0f,  1.0f, 0.0f);
    rootBottomLeftVertex  = glm::vec3(-1.0f, -1.0f, 0.0f);
    rootBottomRightVertex = glm::vec3( 1.0f, -1.0f, 0.0f);
    rootTopRightVertex    = glm::vec3( 1.0f,  1.0f, 0.0f);

    const float aspectRatio = width >= height
        ? static_cast<float>(height) / static_cast<float>(width)
        : static_cast<float>(width)  / static_cast<float>(height);

    if (width >= height) {
        rootTopLeftVertex.x     = -aspectRatio;
        rootBottomLeftVertex.x  = -aspectRatio;
        rootTopRightVertex.x    =  aspectRatio;
        rootBottomRightVertex.x =  aspectRatio;
    } else {
        rootTopLeftVertex.y     =  aspectRatio;
        rootTopRightVertex.y    =  aspectRatio;
        rootBottomLeftVertex.y  = -aspectRatio;
        rootBottomRightVertex.y = -aspectRatio;
    }
}

bool SierpinskiCarpetController::DrawAndCheckImGUIFractalControls() {
    bool didSomethingChange = false;
    {
        int id = 0;
        ImGui::Begin(SC_IMGUI_TITLE);

        ImGui::Text(SC_COLORS_TITLE);
        ImGui::BeginChild(SC_COLORS_TITLE, ImVec2(0, SC_COLORS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, SC_COLORS_TL_TITLE, rootTopLeftColor, nullptr, [this]{this->ResetTopLeftColor();}, SC_COLORS_TL_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, SC_COLORS_BL_TITLE, rootBottomLeftColor, nullptr, [this]{this -> ResetBottomLeftColor();}, SC_COLORS_BL_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, SC_COLORS_BR_TITLE, rootBottomRightColor, nullptr, [this]{this -> ResetBottomRightColor();}, SC_COLORS_BR_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, SC_COLORS_TR_TITLE, rootTopRightColor, nullptr, [this]{this -> ResetTopRightColor();}, SC_COLORS_TR_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, SC_RESET_ALL_TITLE, [this]{this->ResetAllColors();});
        ImGui::EndChild();

        bool dummy;
        ImGui::Text(SC_ITERS_TITLE);
        ImGui::BeginChild(SC_ITERS_TITLE, ImVec2(0, SC_ITERS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, SC_ITERS_CI_TITLE, currentIteration, SC_ITERS_CI_MIN,
            maxNumberOfIterations, SC_INT_FORMAT, [this]{this->UpdateNumberOfVertexGroups();}, [this]{this->ResetCurrentIteration();}, SC_ITERS_CI_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(dummy, id++, SC_ITERS_MI_TITLE, maxNumberOfIterations,
            currentIteration, SC_ITERS_MI_MAX, SC_INT_FORMAT, nullptr, [this]{this->ResetMaxIterations();}, SC_ITERS_MI_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id, SC_RESET_ALL_TITLE, [this]{this->ResetIterations();});
        ImGui::EndChild();

        ImGui::Text(SC_TOGGLE_MSG);

        ImGui::End();
    }
    return didSomethingChange;
}

void SierpinskiCarpetController::GenerateVertexData(std::vector<glm::vec3>& vertexData) {
    vertexData.clear();
    GenerateSierpinskiCarpetVertices(vertexData, 0, currentIteration, rootTopLeftVertex, rootBottomLeftVertex, rootBottomRightVertex, rootTopRightVertex);
}

void SierpinskiCarpetController::GenerateColorData(std::vector<glm::vec3>& colorData) {
    colorData.clear();
    GenerateSierpinskiCarpetColors(colorData, 0, currentIteration, rootTopLeftColor, rootBottomLeftColor, rootBottomRightColor, rootTopRightColor);
}

// Private methods
void SierpinskiCarpetController::UpdateNumberOfVertexGroups() {
    numberOfVertexGroups = static_cast<int>(std::pow(8, currentIteration));
}

void SierpinskiCarpetController::ResetTopLeftColor() {rootTopLeftColor = SC_COLORS_TL_DEFAULT;}
void SierpinskiCarpetController::ResetBottomLeftColor() {rootBottomLeftColor = SC_COLORS_BL_DEFAULT;}
void SierpinskiCarpetController::ResetBottomRightColor() {rootBottomRightColor = SC_COLORS_BR_DEFAULT;}
void SierpinskiCarpetController::ResetTopRightColor() {rootTopRightColor = SC_COLORS_TR_DEFAULT;}
void SierpinskiCarpetController::ResetAllColors() {
    ResetTopLeftColor();
    ResetBottomLeftColor();
    ResetBottomRightColor();
    ResetTopRightColor();
}

void SierpinskiCarpetController::ResetCurrentIteration() {currentIteration = SC_ITERS_CI_DEFAULT;}
void SierpinskiCarpetController::ResetMaxIterations() {maxNumberOfIterations = SC_ITERS_MI_DEFAULT;}
void SierpinskiCarpetController::ResetIterations() {
    ResetCurrentIteration();
    ResetMaxIterations();
}

void SierpinskiCarpetController::GenerateSierpinskiCarpetVertices(std::vector<glm::vec3>& vertexData, int currentIteration, const int maxIterations, const glm::vec3 topLeftVertex, const glm::vec3 bottomLeftVertex, const glm::vec3 bottomRightVertex, const glm::vec3 topRightVertex) {
    if (maxIterations == 0) {
        vertexData = std::vector{bottomLeftVertex, topLeftVertex, bottomRightVertex, topRightVertex};
        return;
    }

    const glm::vec3 newVertexGrid[4][4] = {
        {   // Top row of vertices
            topLeftVertex, Vec3Ops::Vec3Lerp(topLeftVertex, topRightVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(topRightVertex, topLeftVertex, vertexLerpProportion), topRightVertex
        },
        {   // Second row of vertices (this row is incident with the top face of the square that is removed in this iteration)
            Vec3Ops::Vec3Lerp(topLeftVertex, bottomLeftVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(topLeftVertex, bottomRightVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(topRightVertex, bottomLeftVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(topRightVertex, bottomRightVertex, vertexLerpProportion)
        },
        {   // Third row of vertices (this row is incident with the bottom face of the square that is removed in this iteration)
            Vec3Ops::Vec3Lerp(bottomLeftVertex, topLeftVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(bottomLeftVertex, topRightVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(bottomRightVertex, topLeftVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(bottomRightVertex, topRightVertex, vertexLerpProportion)
        },
        {   // Bottom row of vertices
            bottomLeftVertex, Vec3Ops::Vec3Lerp(bottomLeftVertex, bottomRightVertex, vertexLerpProportion),
            Vec3Ops::Vec3Lerp(bottomRightVertex, bottomLeftVertex, vertexLerpProportion), bottomRightVertex
        }
    };

    currentIteration++;
    for (int rowInd = 0; rowInd < 3; rowInd++) {
        for (int colInd = 0; colInd < 3; colInd++) {
            if (rowInd != 1 || colInd != 1) {
                if (currentIteration < maxIterations)
                    GenerateSierpinskiCarpetVertices(vertexData, currentIteration, maxIterations,
                        newVertexGrid[rowInd][colInd],         newVertexGrid[rowInd + 1][colInd],
                        newVertexGrid[rowInd + 1][colInd + 1], newVertexGrid[rowInd][colInd + 1]);
                else
                    vertexData.insert(vertexData.end(), {
                        newVertexGrid[rowInd + 1][colInd],     newVertexGrid[rowInd][colInd],
                        newVertexGrid[rowInd + 1][colInd + 1], newVertexGrid[rowInd][colInd + 1]});
            }
        }
    }
}

void SierpinskiCarpetController::GenerateSierpinskiCarpetColors(std::vector<glm::vec3>& colorData, int currentIteration, const int maxIterations, const glm::vec3 topLeftColor, const glm::vec3 bottomLeftColor, const glm::vec3 bottomRightColor, const glm::vec3 topRightColor) {
    if (maxIterations == 0) {
        colorData = std::vector{bottomLeftColor, topLeftColor, bottomRightColor, topRightColor};
        return;
    }

    currentIteration++;

    if (currentIteration < maxIterations) {
        constexpr float negativeColorLerpProportion = vertexLerpProportion - colorSeparationThreshold;
        constexpr float positiveColorLerpProportion = vertexLerpProportion + colorSeparationThreshold;

        const glm::vec3 topLeftNeg     = Vec3Ops::Vec3Lerp(topLeftColor,     topRightColor,    negativeColorLerpProportion);
        const glm::vec3 topLeftPos     = Vec3Ops::Vec3Lerp(topLeftColor,     topRightColor,    positiveColorLerpProportion);
        const glm::vec3 bottomLeftNeg  = Vec3Ops::Vec3Lerp(bottomLeftColor,  bottomRightColor, negativeColorLerpProportion);
        const glm::vec3 bottomLeftPos  = Vec3Ops::Vec3Lerp(bottomLeftColor,  bottomRightColor, positiveColorLerpProportion);
        const glm::vec3 bottomRightNeg = Vec3Ops::Vec3Lerp(bottomRightColor, bottomLeftColor,  negativeColorLerpProportion);
        const glm::vec3 bottomRightPos = Vec3Ops::Vec3Lerp(bottomRightColor, bottomLeftColor,  positiveColorLerpProportion);
        const glm::vec3 topRightNeg    = Vec3Ops::Vec3Lerp(topRightColor,    topLeftColor,     negativeColorLerpProportion);
        const glm::vec3 topRightPos    = Vec3Ops::Vec3Lerp(topRightColor,    topLeftColor,     positiveColorLerpProportion);

        /* For each square, the vertex order is:
         * 0 - Top left
         * 1 - Bottom left
         * 2 - Bottom right
         * 3 - Top right
        */
        const glm::vec3 nextColors[3][3][4] = {
            {   // Row 0
                {   // Row 0, Column 0 (top left)
                    topLeftColor,
                    Vec3Ops::Vec3Lerp(topLeftColor, bottomLeftColor, negativeColorLerpProportion),
                    Vec3Ops::Vec3Lerp(topLeftNeg, bottomLeftNeg, negativeColorLerpProportion),
                    topLeftNeg
                },
                {   // Row 0, Column 1 (top middle)
                    topLeftPos,
                    Vec3Ops::Vec3Lerp(topLeftPos, bottomLeftPos, negativeColorLerpProportion),
                    Vec3Ops::Vec3Lerp(topRightPos, bottomRightPos, negativeColorLerpProportion),
                    topRightPos
                },
                {   // Row 0, Column 2 (top right)
                    topRightNeg,
                    Vec3Ops::Vec3Lerp(topRightNeg, bottomRightNeg, negativeColorLerpProportion),
                    Vec3Ops::Vec3Lerp(topRightColor, bottomRightColor, negativeColorLerpProportion),
                    topRightColor
                }
            },
            {   // Row 1
                {   // Row 1, Column 0 (middle left)
                    Vec3Ops::Vec3Lerp(topLeftColor, bottomLeftColor, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(bottomLeftColor, topLeftColor, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(bottomLeftNeg, topLeftNeg, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(topLeftNeg, bottomLeftNeg, positiveColorLerpProportion)
                },
                {glm::vec3(), glm::vec3(), glm::vec3(), glm::vec3()},
                {   // Row 1, Column 2 (middle right)
                    Vec3Ops::Vec3Lerp(topRightNeg, bottomRightNeg, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(bottomRightNeg, topRightNeg, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(bottomRightColor, topRightColor, positiveColorLerpProportion),
                    Vec3Ops::Vec3Lerp(topRightColor, bottomRightColor, positiveColorLerpProportion)
                }
            },
            {   // Row 2
                {   // Row 2, Column 0 (bottom left)
                    Vec3Ops::Vec3Lerp(bottomLeftColor, topLeftColor, negativeColorLerpProportion),
                    bottomLeftColor,
                    bottomLeftNeg,
                    Vec3Ops::Vec3Lerp(bottomLeftNeg, topLeftNeg, negativeColorLerpProportion)
                },
                {   // Row 2, Column 1 (bottom middle)
                    Vec3Ops::Vec3Lerp(bottomLeftPos, topLeftPos, negativeColorLerpProportion),
                    bottomLeftPos,
                    bottomRightPos,
                    Vec3Ops::Vec3Lerp(bottomRightPos, topRightPos, negativeColorLerpProportion)
                },
                {   // Row 2, Column 2 (bottom right)
                    Vec3Ops::Vec3Lerp(bottomRightNeg, topRightNeg, negativeColorLerpProportion),
                    bottomRightNeg,
                    bottomRightColor,
                    Vec3Ops::Vec3Lerp(bottomRightColor, topRightColor, negativeColorLerpProportion)
                }
            }
        };

        for (int rowInd = 0; rowInd < 3; rowInd++) {
            for (int colInd = 0; colInd < 3; colInd++) {
                if (rowInd != 1 || colInd != 1)
                    GenerateSierpinskiCarpetColors(colorData, currentIteration, maxIterations,
                        nextColors[rowInd][colInd][0], nextColors[rowInd][colInd][1],
                        nextColors[rowInd][colInd][2], nextColors[rowInd][colInd][3]);
            }
        }
    } else {
        glm::vec3 topMiddleColor    = Vec3Ops::Vec3Lerp(topLeftColor,    topRightColor,    0.5f);
        glm::vec3 middleLeftColor   = Vec3Ops::Vec3Lerp(topLeftColor,    bottomLeftColor,  0.5f);
        glm::vec3 middleRightColor  = Vec3Ops::Vec3Lerp(topRightColor,   bottomRightColor, 0.5f);
        glm::vec3 bottomMiddleColor = Vec3Ops::Vec3Lerp(bottomLeftColor, bottomRightColor, 0.5f);

        for (glm::vec3 color : {topLeftColor, topMiddleColor, topRightColor, middleLeftColor, middleRightColor, bottomLeftColor, bottomMiddleColor, bottomRightColor})
            colorData.insert(colorData.end(), 4, color);
    }
}