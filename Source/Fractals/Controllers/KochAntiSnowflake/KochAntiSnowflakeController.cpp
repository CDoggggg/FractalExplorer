#include "KochAntiSnowflakeController.h"

#include "../../../Vec3/Vec3Ops.h"
#include "backends/imgui_impl_opengl3.h"
#include "../../../ImGUIHelper/ImGUIHelper.h"

int KochAntiSnowflakeController::GetVertexGroupSize() const {
    return vertexGroupSize;
}

void KochAntiSnowflakeController::ResizeVertices(const int width, const int height) {
    currentWindowWidth = width;
    currentWindowHeight = height;

    const float windowAspectRatio = static_cast<float>(currentWindowWidth) / static_cast<float>(currentWindowHeight);
    const float vertexAspectRatio = maxXCoord / maxYCoord;

    // Make sure we don't divide by zero (currentWindowWidth, currentWindowHeight, and maxYCoord are all guaranteed to be nonzero)
    if (maxXCoord == 0) {
        vertexResizingFactorX = 1.0f;
        vertexResizingFactorY = windowAspectRatio >= 1.0f ? 1.0f : windowAspectRatio;
        return;
    }

    if (windowAspectRatio >= 1.0f) {
        vertexResizingFactorX = vertexAspectRatio < 1.0f || windowAspectRatio >= vertexAspectRatio ? 1.0f / (maxYCoord * windowAspectRatio) : 1.0f / maxXCoord;
        vertexResizingFactorY = vertexAspectRatio < 1.0f || windowAspectRatio >= vertexAspectRatio ? 1.0f / maxYCoord : 1.0f / (maxXCoord * windowAspectRatio);
    } else {
        vertexResizingFactorX = vertexAspectRatio > 1.0f || windowAspectRatio <= vertexAspectRatio ? 1.0f / maxXCoord : windowAspectRatio / maxYCoord;
        vertexResizingFactorY = vertexAspectRatio > 1.0f || windowAspectRatio <= vertexAspectRatio ? windowAspectRatio / maxXCoord : 1.0f / maxYCoord;
    }
}

bool KochAntiSnowflakeController::DrawAndCheckImGUIFractalControls() {
    bool didSomethingChange = false;
    {
        int id = 0;
        ImGui::Begin(KAS_IMGUI_TITLE);

        ImGui::Text(KAS_PARAMS_TITLE);
        ImGui::BeginChild(KAS_PARAMS_TITLE, ImVec2(0, KAS_PARAMS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryCheckboxWithCallback(didSomethingChange, id++, KAS_PARAMS_INV_TITLE, isRotationFlipped, [this]{this->FlipRotation();}, KAS_PARAMS_INV_TOOLTIP);
        ImGui::EndChild();

        ImGui::Text(KAS_COLORS_TITLE);
        ImGui::BeginChild(KAS_COLORS_TITLE, ImVec2(0, KAS_COLORS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, KAS_COLORS_L_TITLE, rootLeftColor, nullptr, [this]{this -> ResetLeftColor();}, KAS_COLORS_L_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, KAS_COLORS_R_TITLE, rootRightColor, nullptr, [this]{this -> ResetRightColor();}, KAS_COLORS_R_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, KAS_COLORS_T_TITLE, rootTopColor, nullptr, [this]{this -> ResetTopColor();}, KAS_COLORS_T_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, KAS_RESET_ALL_TITLE, [this]{this->ResetAllColors();});
        ImGui::EndChild();

        bool dummy;
        ImGui::Text(KAS_ITERS_TITLE);
        ImGui::BeginChild(KAS_ITERS_TITLE, ImVec2(0, KAS_ITERS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, KAS_ITERS_CI_TITLE, currentIteration, KAS_ITERS_CI_MIN,
            maxNumberOfIterations, KAS_INT_FORMAT, [this]{this->UpdateNumberOfVertexGroups();}, [this]{this->ResetCurrentIteration();}, KAS_ITERS_CI_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(dummy, id++, KAS_ITERS_MI_TITLE, maxNumberOfIterations,
            currentIteration, KAS_ITERS_MI_MAX, KAS_INT_FORMAT, nullptr, [this]{this->ResetMaxIterations();}, KAS_ITERS_MI_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id, KAS_RESET_ALL_TITLE, [this]{this->ResetIterations();});
        ImGui::EndChild();

        ImGui::Text(KAS_TOGGLE_MSG);

        ImGui::End();
    }
    return didSomethingChange;
}

void KochAntiSnowflakeController::GenerateVertexData(std::vector<glm::vec3> &vertexData) {
    vertexData.clear();

    if (currentIteration == 0) {
        vertexData = std::vector{
            rootTopVertex, rootRightVertex, rootLeftVertex};
        maxXCoord = 1.0f;
        maxYCoord = SQRT_3_OVER_2;
    } else {
        maxXCoord = 0.0f;
        maxYCoord = 0.0f;
        GenerateKochAntiSnowflakeVertices(vertexData, 1, currentIteration, rootTopVertex,   rootRightVertex);
        GenerateKochAntiSnowflakeVertices(vertexData, 1, currentIteration, rootRightVertex, rootLeftVertex);
        GenerateKochAntiSnowflakeVertices(vertexData, 1, currentIteration, rootLeftVertex,  rootTopVertex);
    }

    ResizeVertices(currentWindowWidth, currentWindowHeight);

    if (vertexResizingFactorX != 1.0f || vertexResizingFactorY != 1.0f) {
        for (auto& vertex : vertexData) {
            const float newX = vertex.x * vertexResizingFactorX;
            const float newY = vertex.y * vertexResizingFactorY;
            vertex = glm::vec3(newX, newY, 0.0f);
        }
    }
}

void KochAntiSnowflakeController::GenerateColorData(std::vector<glm::vec3> &colorData) {
    colorData.clear();

    if (currentIteration == 0) {
        colorData = std::vector{rootTopColor, rootRightColor, rootLeftColor};
        return;
    }

    GenerateKochAntiSnowflakeColors(colorData, 1, currentIteration, rootTopColor,   rootRightColor);
    GenerateKochAntiSnowflakeColors(colorData, 1, currentIteration, rootRightColor, rootLeftColor);
    GenerateKochAntiSnowflakeColors(colorData, 1, currentIteration, rootLeftColor,  rootTopColor);
}

void KochAntiSnowflakeController::UpdateNumberOfVertexGroups() {
    numberOfVertexGroups = 3 * static_cast<int>(std::pow(4, currentIteration));
}

void KochAntiSnowflakeController::FlipRotation() {rotationAndScaleMatrix = glm::transpose(rotationAndScaleMatrix);}

void KochAntiSnowflakeController::ResetLeftColor() {rootLeftColor = KAS_COLORS_L_DEFAULT;}
void KochAntiSnowflakeController::ResetRightColor() {rootRightColor = KAS_COLORS_R_DEFAULT;}
void KochAntiSnowflakeController::ResetTopColor() {rootTopColor = KAS_COLORS_T_DEFAULT;}
void KochAntiSnowflakeController::ResetAllColors() {
    ResetLeftColor();
    ResetRightColor();
    ResetTopColor();
}

void KochAntiSnowflakeController::ResetCurrentIteration() {currentIteration = KAS_ITERS_CI_DEFAULT;}
void KochAntiSnowflakeController::ResetMaxIterations() {maxNumberOfIterations = KAS_ITERS_MI_DEFAULT;}
void KochAntiSnowflakeController::ResetIterations() {
    ResetCurrentIteration();
    ResetMaxIterations();
}

void KochAntiSnowflakeController::CheckMaxCoords(const glm::vec3 candidateVertex) {
    if (std::abs(candidateVertex.x) > maxXCoord) maxXCoord = std::abs(candidateVertex.x);
    if (std::abs(candidateVertex.y) > maxYCoord) maxYCoord = std::abs(candidateVertex.y);
}

void KochAntiSnowflakeController::GenerateKochAntiSnowflakeVertices(std::vector<glm::vec3>& vertexData, int currentIteration, const int maxIterations, const glm::vec3 leftVertex, const glm::vec3 rightVertex) {
    const glm::vec3 midLeftVertex  = Vec3Ops::Vec3Lerp(leftVertex, rightVertex, vertexLerpProportion);
    const glm::vec3 middleVertex   = rotationAndScaleMatrix * (rightVertex - leftVertex) + midLeftVertex;
    const glm::vec3 midRightVertex = Vec3Ops::Vec3Lerp(rightVertex, leftVertex, vertexLerpProportion);

    if (currentIteration < maxIterations) {
        currentIteration++;
        GenerateKochAntiSnowflakeVertices(vertexData, currentIteration, maxIterations, leftVertex,     midLeftVertex);
        GenerateKochAntiSnowflakeVertices(vertexData, currentIteration, maxIterations, midLeftVertex,  middleVertex);
        GenerateKochAntiSnowflakeVertices(vertexData, currentIteration, maxIterations, middleVertex,   midRightVertex);
        GenerateKochAntiSnowflakeVertices(vertexData, currentIteration, maxIterations, midRightVertex, rightVertex);
    } else {
        CheckMaxCoords(leftVertex);
        CheckMaxCoords(midLeftVertex);
        CheckMaxCoords(middleVertex);
        CheckMaxCoords(midRightVertex);
        vertexData.insert(vertexData.end(), {leftVertex, midLeftVertex, middleVertex, midRightVertex});
    }
}

void KochAntiSnowflakeController::GenerateKochAntiSnowflakeColors(std::vector<glm::vec3>& colorData, int currentIteration, const int maxIterations, const glm::vec3 leftColor, const glm::vec3 rightColor) {
    const glm::vec3 midLeftColor  = Vec3Ops::Vec3Lerp(leftColor,  rightColor, colorLerpProportion);
    const glm::vec3 middleColor   = Vec3Ops::Vec3Lerp(leftColor,  rightColor, 0.5f);
    const glm::vec3 midRightColor = Vec3Ops::Vec3Lerp(rightColor, leftColor,  colorLerpProportion);

    if (currentIteration < maxIterations) {
        currentIteration++;
        GenerateKochAntiSnowflakeColors(colorData, currentIteration, maxIterations, leftColor,     midLeftColor);
        GenerateKochAntiSnowflakeColors(colorData, currentIteration, maxIterations, midLeftColor,  middleColor);
        GenerateKochAntiSnowflakeColors(colorData, currentIteration, maxIterations, middleColor,   midRightColor);
        GenerateKochAntiSnowflakeColors(colorData, currentIteration, maxIterations, midRightColor, rightColor);
    } else {
        colorData.insert(colorData.end(), {leftColor, midLeftColor, middleColor, midRightColor});
    }
}