#include "SierpinskiTriangleController.h"

#include "backends/imgui_impl_opengl3.h"
#include "../../../ImGUIHelper/ImGUIHelper.h"
#include "../../../Vec3/Vec3Ops.h"

// Public Methods
int SierpinskiTriangleController::GetVertexGroupSize() const {
    return vertexGroupSize;
}

void SierpinskiTriangleController::ResizeVertices(const int width, const int height) {
    rootTopVertex   = glm::vec3( 0.0f,  SQRT_3_OVER_2, 0.0f);
    rootLeftVertex  = glm::vec3(-1.0f, -SQRT_3_OVER_2, 0.0f);
    rootRightVertex = glm::vec3( 1.0f, -SQRT_3_OVER_2, 0.0f);

    const float aspectRatio = width >= height
        ? static_cast<float>(height) / static_cast<float>(width)
        : static_cast<float>(width)  / static_cast<float>(height);

    if (width >= height) {
        rootTopVertex   *= aspectRatio <= SQRT_3_OVER_2 ? 1.0f / SQRT_3_OVER_2 : 1.0f / aspectRatio;
        rootLeftVertex  *= aspectRatio <= SQRT_3_OVER_2 ? 1.0f / SQRT_3_OVER_2 : 1.0f / aspectRatio;
        rootRightVertex *= aspectRatio <= SQRT_3_OVER_2 ? 1.0f / SQRT_3_OVER_2 : 1.0f / aspectRatio;

        rootLeftVertex.x  *= aspectRatio;
        rootRightVertex.x *= aspectRatio;
    } else {
        rootTopVertex.y   *= aspectRatio;
        rootLeftVertex.y  *= aspectRatio;
        rootRightVertex.y *= aspectRatio;
    }
}

bool SierpinskiTriangleController::DrawAndCheckImGUIFractalControls() {
    bool didSomethingChange = false;
    {
        int id = 0;
        ImGui::Begin(ST_IMGUI_TITLE);

        ImGui::Text(ST_COLORS_TITLE);
        ImGui::BeginChild(ST_COLORS_TITLE, ImVec2(0, ST_COLORS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, ST_COLORS_L_TITLE, rootLeftColor, nullptr, [this]{this -> ResetLeftColor();}, ST_COLORS_L_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, ST_COLORS_R_TITLE, rootRightColor, nullptr, [this]{this -> ResetRightColor();}, ST_COLORS_R_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, ST_COLORS_T_TITLE, rootTopColor, nullptr, [this]{this -> ResetTopColor();}, ST_COLORS_T_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, ST_RESET_ALL_TITLE, [this]{this->ResetAllColors();});
        ImGui::EndChild();

        bool dummy;
        ImGui::Text(ST_ITERS_TITLE);
        ImGui::BeginChild(ST_ITERS_TITLE, ImVec2(0, ST_ITERS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, ST_ITERS_CI_TITLE, currentIteration, ST_ITERS_CI_MIN,
            maxNumberOfIterations, ST_INT_FORMAT, [this]{this->UpdateNumberOfVertexGroups();}, [this]{this->ResetCurrentIteration();}, ST_ITERS_CI_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(dummy, id++, ST_ITERS_MI_TITLE, maxNumberOfIterations,
            currentIteration, ST_ITERS_MI_MAX, ST_INT_FORMAT, nullptr, [this]{this->ResetMaxIterations();}, ST_ITERS_MI_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id, ST_RESET_ALL_TITLE, [this]{this->ResetIterations();});
        ImGui::EndChild();

        ImGui::Text(ST_TOGGLE_MSG);

        ImGui::End();
    }
    return didSomethingChange;
}

void SierpinskiTriangleController::GenerateVertexData(std::vector<glm::vec3>& vertexData) {
    vertexData.clear();
    GenerateSierpinskiTriangleVertices(vertexData, 0, currentIteration, rootTopVertex, rootLeftVertex, rootRightVertex);
}

void SierpinskiTriangleController::GenerateColorData(std::vector<glm::vec3>& colorData) {
    colorData.clear();
    GenerateSierpinskiTriangleColors(colorData, 0, currentIteration, rootTopColor, rootLeftColor, rootRightColor);
}

// Private methods
void SierpinskiTriangleController::UpdateNumberOfVertexGroups() {
    numberOfVertexGroups = static_cast<int>(std::pow(3, currentIteration + 1));
}

void SierpinskiTriangleController::ResetLeftColor() {rootLeftColor = ST_COLORS_L_DEFAULT;}
void SierpinskiTriangleController::ResetRightColor() {rootRightColor = ST_COLORS_R_DEFAULT;}
void SierpinskiTriangleController::ResetTopColor() {rootTopColor = ST_COLORS_T_DEFAULT;}
void SierpinskiTriangleController::ResetAllColors() {
    ResetLeftColor();
    ResetRightColor();
    ResetTopColor();
}

void SierpinskiTriangleController::ResetCurrentIteration() {currentIteration = ST_ITERS_CI_DEFAULT;}
void SierpinskiTriangleController::ResetMaxIterations() {maxNumberOfIterations = ST_ITERS_MI_DEFAULT;}
void SierpinskiTriangleController::ResetIterations() {
    ResetCurrentIteration();
    ResetMaxIterations();
}

void SierpinskiTriangleController::GenerateSierpinskiTriangleVertices(std::vector<glm::vec3>& vertexData, int currentIteration, const int maxIterations, const glm::vec3 topVertex, const glm::vec3 leftVertex, const glm::vec3 rightVertex) {
    if (maxIterations == 0) {
        vertexData = std::vector({topVertex, leftVertex, rightVertex});
        return;
    }

    const glm::vec3 midLeftVertex   = Vec3Ops::Vec3Lerp(topVertex,  leftVertex,  vertexLerpProportion);
    const glm::vec3 midRightVertex  = Vec3Ops::Vec3Lerp(topVertex,  rightVertex, vertexLerpProportion);
    const glm::vec3 midBottomVertex = Vec3Ops::Vec3Lerp(leftVertex, rightVertex, vertexLerpProportion);

    currentIteration++;

    if (currentIteration < maxIterations) {
        GenerateSierpinskiTriangleVertices(vertexData, currentIteration, maxIterations, topVertex, midLeftVertex, midRightVertex);
        GenerateSierpinskiTriangleVertices(vertexData, currentIteration, maxIterations, midLeftVertex, leftVertex, midBottomVertex);
        GenerateSierpinskiTriangleVertices(vertexData, currentIteration, maxIterations, midRightVertex, midBottomVertex, rightVertex);
    } else {
        vertexData.insert(vertexData.end(),{
            topVertex,      midLeftVertex,   midRightVertex,
            midLeftVertex,  leftVertex,      midBottomVertex,
            midRightVertex, midBottomVertex, rightVertex});
    }
}

void SierpinskiTriangleController::GenerateSierpinskiTriangleColors(std::vector<glm::vec3>& colorData, int currentIteration, const int maxIterations, const glm::vec3 topColor, const glm::vec3 leftColor, const glm::vec3 rightColor) {
    if (maxIterations == 0) {
        colorData = std::vector{topColor, leftColor, rightColor};
        return;
    }

    currentIteration++;

    if (currentIteration < maxIterations) {
        constexpr float colorLerpProportion = vertexLerpProportion - colorSeparationThreshold;

        glm::vec3 topLeftColor   = Vec3Ops::Vec3Lerp(topColor,   leftColor,  colorLerpProportion);
        glm::vec3 topRightColor  = Vec3Ops::Vec3Lerp(topColor,   rightColor, colorLerpProportion);

        glm::vec3 leftTopColor   = Vec3Ops::Vec3Lerp(leftColor,  topColor,   colorLerpProportion);
        glm::vec3 leftRightColor = Vec3Ops::Vec3Lerp(leftColor,  rightColor, colorLerpProportion);

        glm::vec3 rightTopColor  = Vec3Ops::Vec3Lerp(rightColor, topColor,   colorLerpProportion);
        glm::vec3 rightLeftColor = Vec3Ops::Vec3Lerp(rightColor, leftColor,  colorLerpProportion);

        GenerateSierpinskiTriangleColors(colorData, currentIteration, maxIterations, topColor,      topLeftColor,   topRightColor);
        GenerateSierpinskiTriangleColors(colorData, currentIteration, maxIterations, leftTopColor,  leftColor,      leftRightColor);
        GenerateSierpinskiTriangleColors(colorData, currentIteration, maxIterations, rightTopColor, rightLeftColor, rightColor);
    } else {
        colorData.insert(colorData.end(), {
            topColor,   topColor,   topColor,
            leftColor,  leftColor,  leftColor,
            rightColor, rightColor, rightColor});
    }
}