#include "FractalTreeController.h"

#include <functional>
#include <string>

#include "backends/imgui_impl_opengl3.h"
#include "../../../ImGUIHelper/ImGUIHelper.h"

int FractalTreeController::GetVertexGroupSize() const {
    return vertexGroupSize;
}

void FractalTreeController::ResizeVertices(const int width, const int height) {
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

bool FractalTreeController::DrawAndCheckImGUIFractalControls() {
    bool didSomethingChange = false;
    {
        int id = 0;
        ImGui::Begin(FT_IMGUI_TITLE);

        ImGui::Text(FT_PARAMS_TITLE);
        ImGui::BeginChild(FT_PARAMS_TITLE, ImVec2(0, FT_PARAMS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableFloatSlider(didSomethingChange, id++, FT_PARAMS_LBA_TITLE, lateralBranchAngle, FT_PARAMS_LBA_MIN,
            FT_PARAMS_LBA_MAX, FT_ANGLE_FORMAT, [this]{this->UpdateRotationMatrices();}, [this]{this->ResetLateralBranchAngle();}, FT_PARAMS_LBA_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableFloatSlider(didSomethingChange, id++, FT_PARAMS_BDA_TITLE, branchDeflectionAngle, FT_PARAMS_BDA_MIN,
            FT_PARAMS_BDA_MAX, FT_ANGLE_FORMAT, [this]{this->UpdateRotationMatrices();}, [this]{this->ResetBranchDeflectionAngle();}, FT_PARAMS_BDA_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableFloatSlider(didSomethingChange, id++, FT_PARAMS_BSF_TITLE, branchScalingPercentage,
        FT_PARAMS_BSF_MIN, FT_PARAMS_BSF_MAX, FT_PERCENT_FORMAT, nullptr, [this]{this->ResetBranchScalingPercentage();}, FT_PARAMS_BSF_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, FT_PARAMS_LCD_TITLE, leafColorDepth,
            FT_PARAMS_LCD_MIN, maxNumberOfIterations, FT_INT_FORMAT, nullptr, [this]{this->ResetLeafColorDepth();}, FT_PARAMS_LCD_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, FT_RESET_ALL_TITLE, [this]{this->ResetAllParameters();});
        ImGui::EndChild();

        ImGui::Text(FT_COLORS_TITLE);
        ImGui::BeginChild(FT_COLORS_TITLE, ImVec2(0, FT_COLORS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, FT_COLORS_BC_TITLE, barkColor,
            nullptr, [this]{this->ResetBarkColor();}, (FT_COLORS_BC_TOOLTIP + std::to_string(leafColorDepth) + ".").c_str());
        ImGUIHelper::CreateAndQueryResettableColorSelector(didSomethingChange, id++, FT_COLORS_LC_TITLE, leafColor,
            nullptr, [this]{this->ResetLeafColor();}, (FT_COLORS_LC_TOOLTIP + std::to_string(leafColorDepth) + ".").c_str());
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id++, FT_RESET_ALL_TITLE, [this]{this->ResetAllColors();});
        ImGui::EndChild();

        bool dummy;
        ImGui::Text(FT_ITERS_TITLE);
        ImGui::BeginChild(FT_ITERS_TITLE, ImVec2(0, FT_ITERS_HEIGHT), ImGuiChildFlags_Border, ImGuiWindowFlags_None);
        ImGUIHelper::CreateAndQueryResettableIntSlider(didSomethingChange, id++, FT_ITERS_CI_TITLE, currentIteration, FT_ITERS_CI_MIN,
            maxNumberOfIterations, FT_INT_FORMAT, [this]{this->UpdateNumberOfVertexGroups();}, [this]{this->ResetCurrentIteration();}, FT_ITERS_CI_TOOLTIP);
        ImGUIHelper::CreateAndQueryResettableIntSlider(dummy, id++, FT_ITERS_MI_TITLE, maxNumberOfIterations,
            currentIteration, FT_ITERS_MI_MAX, FT_INT_FORMAT, nullptr, [this]{this->ResetMaxIterations();}, FT_ITERS_MI_TOOLTIP);
        ImGui::Text(" ");
        ImGUIHelper::CreateAndQueryButtonWithCallback(didSomethingChange, id, FT_RESET_ALL_TITLE, [this]{this->ResetIterations();});
        ImGui::EndChild();

        ImGui::Text(FT_TOGGLE_MSG);

        ImGui::End();
    }
    return didSomethingChange;
}

void FractalTreeController::GenerateVertexData(std::vector<glm::vec3>& vertexData) {
    vertexData = std::vector{rootBottomVertex, rootTopVertex};
    maxXCoord = 0.0f;
    maxYCoord = 0.0f;
    CheckMaxCoords(rootBottomVertex);
    CheckMaxCoords(rootTopVertex);
    if (currentIteration != 0) GenerateFractalTreeVertices(vertexData, 1, currentIteration, rootBottomVertex, rootTopVertex, true);

    ResizeVertices(currentWindowWidth, currentWindowHeight);

    if (vertexResizingFactorX != 1.0f || vertexResizingFactorY != 1.0f) {
        for (auto& vertex : vertexData) {
            const float newX = vertex.x * vertexResizingFactorX;
            const float newY = vertex.y * vertexResizingFactorY;
            vertex = glm::vec3(newX, newY, 0.0f);
        }
    }
}

void FractalTreeController::GenerateColorData(std::vector<glm::vec3>& colorData) {
    colorData = std::vector{barkColor, barkColor};
    if (currentIteration != 0) GenerateFractalTreeColors(colorData, 1, currentIteration);
}

void FractalTreeController::UpdateNumberOfVertexGroups() {
    numberOfVertexGroups = static_cast<int>(std::pow(2, currentIteration + 2)) - 2;
}

void FractalTreeController::UpdateRotationMatrices() {
    rotateMatrixCCW = glm::mat2(
         std::cos(lateralBranchAngle * std::numbers::pi_v<float> / 180.f), std::sin(lateralBranchAngle * std::numbers::pi_v<float> / 180.f),
        -std::sin(lateralBranchAngle * std::numbers::pi_v<float> / 180.f), std::cos(lateralBranchAngle * std::numbers::pi_v<float> / 180.f));
    rotateMatrixCW = glm::transpose(rotateMatrixCCW);

    deflectMatrixCCW = glm::mat2(
         std::cos(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f), std::sin(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f),
        -std::sin(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f), std::cos(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f));
    deflectMatrixCW = glm::transpose(deflectMatrixCCW);
}

void FractalTreeController::ResetLateralBranchAngle() {
    lateralBranchAngle = FT_PARAMS_LBA_DEFAULT;
    UpdateRotationMatrices();
}
void FractalTreeController::ResetBranchDeflectionAngle() {
    branchDeflectionAngle = FT_PARAMS_BDA_DEFAULT;
    UpdateRotationMatrices();
}
void FractalTreeController::ResetBranchScalingPercentage() {branchScalingPercentage = FT_PARAMS_BSF_DEFAULT;}
void FractalTreeController::ResetLeafColorDepth() {leafColorDepth = FT_PARAMS_LCD_DEFAULT;}
void FractalTreeController::ResetAllParameters() {
    ResetLateralBranchAngle();
    ResetBranchDeflectionAngle();
    ResetBranchScalingPercentage();
    ResetLeafColorDepth();
}

void FractalTreeController::ResetBarkColor() {barkColor = FT_COLORS_BC_DEFAULT;}
void FractalTreeController::ResetLeafColor() {leafColor = FT_COLORS_LC_DEFAULT;}
void FractalTreeController::ResetAllColors() {
    ResetBarkColor();
    ResetLeafColor();
}

void FractalTreeController::ResetCurrentIteration() {currentIteration = FT_ITERS_CI_DEFAULT;}
void FractalTreeController::ResetMaxIterations() {maxNumberOfIterations = FT_ITERS_MI_DEFAULT;}
void FractalTreeController::ResetIterations() {
    ResetCurrentIteration();
    ResetMaxIterations();
}

void FractalTreeController::CheckMaxCoords(const glm::vec3 candidateVertex) {
    if (std::abs(candidateVertex.x) > maxXCoord) maxXCoord = std::abs(candidateVertex.x);
    if (std::abs(candidateVertex.y) > maxYCoord) maxYCoord = std::abs(candidateVertex.y);
}

// startVertex and endVertex are homogenous coordinates
void FractalTreeController::GenerateFractalTreeVertices(std::vector<glm::vec3>& vertexData, int currentIteration, const int maxIterations, const glm::vec3 startVertex, const glm::vec3 endVertex, const bool isCurrentRotationClockwise) {
    const glm::vec3 middleVertex = Vec3Ops::ProportionalJump(startVertex, endVertex, branchScalingPercentage / 100.0f);
    const glm::vec3 sideVertexRotated   = (isCurrentRotationClockwise ? Vec3Ops::MakeRotationMatrix(endVertex, rotateMatrixCW) : Vec3Ops::MakeRotationMatrix(endVertex, rotateMatrixCCW)) * middleVertex;
    const glm::vec3 sideVertexDeflected = (isCurrentRotationClockwise ? Vec3Ops::MakeRotationMatrix(endVertex, deflectMatrixCCW) : Vec3Ops::MakeRotationMatrix(endVertex, deflectMatrixCW)) * middleVertex;
    const glm::vec3 newEndVertex = Vec3Ops::ProportionalJump(endVertex, sideVertexDeflected, 1.0f);

    CheckMaxCoords(sideVertexDeflected);
    CheckMaxCoords(sideVertexRotated);
    CheckMaxCoords(newEndVertex);

    vertexData.insert(vertexData.end(), {
        endVertex, newEndVertex,
        endVertex, sideVertexRotated});

    if (currentIteration < maxIterations) {
        currentIteration++;
        GenerateFractalTreeVertices(vertexData, currentIteration, maxIterations, sideVertexDeflected, newEndVertex, !isCurrentRotationClockwise);
        GenerateFractalTreeVertices(vertexData, currentIteration, maxIterations, endVertex, sideVertexRotated, isCurrentRotationClockwise);
    }
}

void FractalTreeController::GenerateFractalTreeColors(std::vector<glm::vec3>& colorData, int currentIteration, const int maxIterations) {
    if      (currentIteration <= leafColorDepth)    colorData.insert(colorData.end(), 4, barkColor);
    else if (currentIteration > leafColorDepth + 1) colorData.insert(colorData.end(), 4, leafColor);
    else {
        colorData.insert(colorData.end(), {
            barkColor, leafColor,
            barkColor, leafColor});
    }

    if (currentIteration < maxIterations) {
        currentIteration++;
        GenerateFractalTreeColors(colorData, currentIteration, maxIterations);
        GenerateFractalTreeColors(colorData, currentIteration, maxIterations);
    }
}