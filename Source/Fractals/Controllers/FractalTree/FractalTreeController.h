#pragma once

#include "../../../Vec3/Vec3Ops.h"
#include "../../FractalController.h"
#include "FractalTreeImGUIDefines.h"

class FractalTreeController final : public FractalController {
public:
    FractalTreeController(const int windowWidth, const int windowHeight) : currentWindowWidth(windowWidth), currentWindowHeight(windowHeight) {
        numberOfVertexGroups = 2;
        maxNumberOfIterations = FT_ITERS_MI_DEFAULT;
    };

    [[nodiscard]] int GetVertexGroupSize() const override;

    void ResizeVertices(int width, int height) override;

    bool DrawAndCheckImGUIFractalControls();

    void GenerateVertexData(std::vector<glm::vec3>& vertexData) override;
    void GenerateColorData(std::vector<glm::vec3>& colorData) override;

private:
    float vertexResizingFactorX = 1.0f;
    float vertexResizingFactorY = 1.0f;

    int currentWindowWidth;
    int currentWindowHeight;

    float maxXCoord = 0;
    float maxYCoord = 1.0f;

    static constexpr int vertexGroupSize = 2;

    // This is chosen such that with all the default parameter values, the total height of the tree will converge to 2.
    static constexpr float baseLineLength = 14.0f / 33.0f;

    // Homogenous coordinates
    const glm::vec3 rootBottomVertex = glm::vec3(0.0f, -1.0f, 1.0f);
    const glm::vec3 rootTopVertex    = Vec3Ops::Vec3Lerp(rootBottomVertex, glm::vec3(0.0f, 0.0f, 1.0f), baseLineLength);

    float branchScalingPercentage = FT_PARAMS_BSF_DEFAULT;
    float lateralBranchAngle = FT_PARAMS_LBA_DEFAULT;
    float branchDeflectionAngle = FT_PARAMS_BDA_DEFAULT;

    glm::mat2 rotateMatrixCCW = glm::mat2(
         std::cos(lateralBranchAngle * std::numbers::pi_v<float> / 180.f), std::sin(lateralBranchAngle * std::numbers::pi_v<float> / 180.f),
        -std::sin(lateralBranchAngle * std::numbers::pi_v<float> / 180.f), std::cos(lateralBranchAngle * std::numbers::pi_v<float> / 180.f));
    glm::mat2 rotateMatrixCW = glm::transpose(rotateMatrixCCW);

    glm::mat2 deflectMatrixCCW = glm::mat2(
         std::cos(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f), std::sin(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f),
        -std::sin(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f), std::cos(branchDeflectionAngle * std::numbers::pi_v<float> / 180.f));
    glm::mat2 deflectMatrixCW = glm::transpose(deflectMatrixCCW);

    glm::vec3 barkColor = FT_COLORS_BC_DEFAULT;
    glm::vec3 leafColor = FT_COLORS_LC_DEFAULT;
    int leafColorDepth = FT_PARAMS_LCD_DEFAULT;

    void UpdateNumberOfVertexGroups() override;

    void UpdateRotationMatrices();

    void ResetLateralBranchAngle();
    void ResetBranchDeflectionAngle();
    void ResetBranchScalingPercentage();
    void ResetLeafColorDepth();
    void ResetAllParameters();

    void ResetBarkColor();
    void ResetLeafColor();
    void ResetAllColors();

    void ResetCurrentIteration();
    void ResetMaxIterations();
    void ResetIterations();

    void CheckMaxCoords(glm::vec3 candidateVertex);

    void GenerateFractalTreeVertices(std::vector<glm::vec3>& vertexData, int currentIteration, int maxIterations, glm::vec3 startVertex, glm::vec3 endVertex, bool isCurrentRotationClockwise);
    void GenerateFractalTreeColors(std::vector<glm::vec3>& colorData, int currentIteration, int maxIterations);
};
