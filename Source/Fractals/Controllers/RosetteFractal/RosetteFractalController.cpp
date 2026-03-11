#include "RosetteFractalController.h"

#include "backends/imgui_impl_opengl3.h"
#include "../../../ImGUIHelper/ImGUIHelper.h"
#include "../../../Vec3/Vec3Ops.h"

int RosetteFractalController::GetVertexGroupSize() const {
    return vertexGroupSize;
}

void RosetteFractalController::ResizeVertices(const int width, const int height) {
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

bool RosetteFractalController::DrawAndCheckImGUIFractalControls() {
    bool didSomethingChange = false;
    {
        int id = 0;
        ImGui::Begin(RF_IMGUI_TITLE);

        ImGui::Text(RF_PARAMS_TITLE);
        ImGui::BeginChild(RF_PARAMS_TITLE, ImVec2(0, RF_PARAMS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper:: CreateAndQueryResettableIntSlider(didSomethingChange, id++, RF_PARAMS_ECD_TITLE, evenIterationColorDepth,
            RF_PARAMS_ECD_MIN, maxNumberOfIterations, RF_INT_FORMAT, nullptr, [this]{this->ResetECD();}, RF_PARAMS_ECD_TOOLTIP);
        ImGui::EndChild();

        ImGui::Text(RF_COLORS_TITLE);
        ImGui::BeginChild(RF_COLORS_TITLE, ImVec2(0, RF_COLORS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, RF_COLORS_ODD_TITLE, oddIterationBaseColor, nullptr, [this]{this -> ResetOddColor();}, RF_COLORS_ODD_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, RF_COLORS_EB_TITLE, evenIterationBaseColor, nullptr, [this]{this -> ResetEBColor();}, RF_COLORS_EB_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, RF_COLORS_EM_TITLE, evenIterationMaxColor, nullptr, [this]{this -> ResetEMColor();}, RF_COLORS_EM_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, RF_RESET_ALL_TITLE, [this]{this->ResetAllColors();});
        ImGui::EndChild();

        bool dummy;
        ImGui::Text(RF_ITERS_TITLE);
        ImGui::BeginChild(RF_ITERS_TITLE, ImVec2(0, RF_ITERS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, RF_ITERS_CI_TITLE, currentIteration, RF_ITERS_CI_MIN,
            maxNumberOfIterations, RF_INT_FORMAT, [this]{this->UpdateNumberOfVertexGroups();}, [this]{this->ResetCurrentIteration();}, RF_ITERS_CI_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(dummy, id++, RF_ITERS_MI_TITLE, maxNumberOfIterations,
            currentIteration, RF_ITERS_MI_MAX, RF_INT_FORMAT, nullptr, [this]{this->ResetMaxIterations();}, RF_ITERS_MI_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id, RF_RESET_ALL_TITLE, [this]{this->ResetIterations();});
        ImGui::EndChild();

        ImGui::Text(RF_TOGGLE_MSG);

        ImGui::End();
    }
    return didSomethingChange;
}

void RosetteFractalController::GenerateVertexData(std::vector<glm::vec3> &vertexData) {
    vertexData = std::vector{rootBottomLeftVertex, rootTopLeftVertex, rootBottomRightVertex, rootTopRightVertex};
    if (currentIteration != 0) GenerateRosetteFractalVertices(vertexData, 1, currentIteration, rootTopLeftVertex, rootBottomLeftVertex, rootBottomRightVertex, rootTopRightVertex);
}

void RosetteFractalController::GenerateColorData(std::vector<glm::vec3> &colorData) {
    colorData = evenIterationColorDepth == 0 ?
        std::vector{evenIterationMaxColor, evenIterationMaxColor, evenIterationMaxColor, evenIterationMaxColor} :
        std::vector{evenIterationBaseColor, evenIterationBaseColor, evenIterationBaseColor, evenIterationBaseColor};
    if (currentIteration != 0) GenerateRosetteFractalColors(colorData, 1, currentIteration);
}

void RosetteFractalController::UpdateNumberOfVertexGroups() {
    numberOfVertexGroups = static_cast<int>((std::pow(5, currentIteration + 1) - 1.0f) / 4.0f);
}

void RosetteFractalController::ResetECD() {evenIterationColorDepth = RF_PARAMS_ECD_DEFAULT;}

void RosetteFractalController::ResetOddColor() {oddIterationBaseColor = RF_COLORS_ODD_DEFAULT;}
void RosetteFractalController::ResetEBColor() {evenIterationBaseColor = RF_COLORS_EB_DEFAULT;}
void RosetteFractalController::ResetEMColor() {evenIterationMaxColor = RF_COLORS_EM_DEFAULT;}
void RosetteFractalController::ResetAllColors() {
    ResetOddColor();
    ResetEBColor();
    ResetEMColor();
}

void RosetteFractalController::ResetCurrentIteration() {currentIteration = RF_ITERS_CI_DEFAULT;}
void RosetteFractalController::ResetMaxIterations() {maxNumberOfIterations = RF_ITERS_MI_DEFAULT;}
void RosetteFractalController::ResetIterations() {
    ResetCurrentIteration();
    ResetMaxIterations();
}

void RosetteFractalController::GenerateRosetteFractalVertices(std::vector<glm::vec3> &vertexData, int currentIteration, const int maxIterations, const glm::vec3 topLeftVertex, const glm::vec3 bottomLeftVertex, const glm::vec3 bottomRightVertex, const glm::vec3 topRightVertex) {
    glm::vec3 middleLeftVertex = Vec3Ops::Vec3Lerp(topLeftVertex, bottomLeftVertex, 0.5f);
    glm::vec3 middleRightVertex = Vec3Ops::Vec3Lerp(topRightVertex, bottomRightVertex, 0.5f);
    glm::vec3 middleTopVertex = Vec3Ops::Vec3Lerp(topRightVertex, topLeftVertex, 0.5f);
    glm::vec3 middleBottomVertex = Vec3Ops::Vec3Lerp(bottomRightVertex, bottomLeftVertex, 0.5f);

    glm::vec3 outerSquareVertices[4][4] = {
        {
            Vec3Ops::Vec3Lerp(topLeftVertex,    bottomLeftVertex,   0.25f),
            Vec3Ops::Vec3Lerp(topLeftVertex,    topRightVertex,     0.25f),
            Vec3Ops::Vec3Lerp(middleTopVertex,  middleBottomVertex, 0.25f),
            Vec3Ops::Vec3Lerp(middleLeftVertex, middleRightVertex,  0.25f)
        },
        {
            Vec3Ops::Vec3Lerp(bottomLeftVertex,   bottomRightVertex, 0.25f),
            Vec3Ops::Vec3Lerp(bottomLeftVertex,   topLeftVertex,     0.25f),
            Vec3Ops::Vec3Lerp(middleLeftVertex,   middleRightVertex, 0.25f),
            Vec3Ops::Vec3Lerp(middleBottomVertex, middleTopVertex,   0.25f)
        },
        {
            Vec3Ops::Vec3Lerp(bottomRightVertex,  topRightVertex,   0.25f),
            Vec3Ops::Vec3Lerp(bottomRightVertex,  bottomLeftVertex, 0.25f),
            Vec3Ops::Vec3Lerp(middleBottomVertex, middleTopVertex,  0.25f),
            Vec3Ops::Vec3Lerp(middleRightVertex,  middleLeftVertex, 0.25f)
        },
        {
            Vec3Ops::Vec3Lerp(topRightVertex,    topLeftVertex,      0.25f),
            Vec3Ops::Vec3Lerp(topRightVertex,    bottomRightVertex,  0.25f),
            Vec3Ops::Vec3Lerp(middleRightVertex, middleLeftVertex,   0.25f),
            Vec3Ops::Vec3Lerp(middleTopVertex,   middleBottomVertex, 0.25f)
        }
    };

    for (auto & squareVertices : outerSquareVertices) {
        vertexData.insert(vertexData.end(), {squareVertices[0], squareVertices[1], squareVertices[3], squareVertices[2]});
        if (currentIteration < maxIterations)
            GenerateRosetteFractalVertices(vertexData, currentIteration + 1, maxIterations,
                squareVertices[0], squareVertices[1], squareVertices[2], squareVertices[3]);
    }

    glm::vec3 topLeftInner = Vec3Ops::Vec3Lerp(outerSquareVertices[0][2], outerSquareVertices[0][3], 0.5f);
    glm::vec3 bottomLeftInner = Vec3Ops::Vec3Lerp(outerSquareVertices[1][2], outerSquareVertices[1][3], 0.5f);
    glm::vec3 bottomRightInner = Vec3Ops::Vec3Lerp(outerSquareVertices[2][2], outerSquareVertices[2][3], 0.5f);
    glm::vec3 topRightInner = Vec3Ops::Vec3Lerp(outerSquareVertices[3][2], outerSquareVertices[3][3], 0.5f);

    vertexData.insert(vertexData.end(), {topLeftInner, bottomLeftInner, topRightInner, bottomRightInner});

    if (currentIteration < maxIterations)
        GenerateRosetteFractalVertices(vertexData, currentIteration + 1, maxIterations, topLeftInner, bottomLeftInner, bottomRightInner, topRightInner);
}

void RosetteFractalController::GenerateRosetteFractalColors(std::vector<glm::vec3> &colorData, const int currentIteration, const int maxIterations) const {
    glm::vec3 currentColor;
    if (currentIteration % 2 == 1) {
        currentColor = oddIterationBaseColor;
    } else {
        const float colorLerpProportion = currentIteration >= 2 * evenIterationColorDepth ? 1.0f : static_cast<float>(currentIteration) / static_cast<float>(2 * evenIterationColorDepth);
        currentColor = Vec3Ops::Vec3Lerp(evenIterationBaseColor, evenIterationMaxColor, colorLerpProportion);
    }

    for (int count = 0; count < 5; count++) {
        colorData.insert(colorData.end(), 4, currentColor);
        if (currentIteration < maxIterations)
            GenerateRosetteFractalColors(colorData, currentIteration + 1, maxIterations);
    }
}