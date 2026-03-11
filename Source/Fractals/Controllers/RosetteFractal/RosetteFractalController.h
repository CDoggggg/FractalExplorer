#pragma once

#include "../../FractalController.h"

#include "RosetteFractalImGUIDefines.h"

class RosetteFractalController final : public FractalController {
public:
    RosetteFractalController() = default;

    [[nodiscard]] int GetVertexGroupSize() const override;

    void ResizeVertices(int width, int height) override;

    bool DrawAndCheckImGUIFractalControls();

    void GenerateVertexData(std::vector<glm::vec3> &vertexData) override;
    void GenerateColorData(std::vector<glm::vec3> &colorData) override;

private:
    static constexpr int vertexGroupSize = 4;

    glm::vec3 rootTopLeftVertex     = glm::vec3(-1.0f,  1.0f, 0.0f);
    glm::vec3 rootBottomLeftVertex  = glm::vec3(-1.0f, -1.0f, 0.0f);
    glm::vec3 rootBottomRightVertex = glm::vec3( 1.0f, -1.0f, 0.0f);
    glm::vec3 rootTopRightVertex    = glm::vec3( 1.0f,  1.0f, 0.0f);

    glm::vec3 oddIterationBaseColor  = RF_COLORS_ODD_DEFAULT;
    glm::vec3 evenIterationBaseColor = RF_COLORS_EB_DEFAULT;
    glm::vec3 evenIterationMaxColor  = RF_COLORS_EM_DEFAULT;

    int evenIterationColorDepth = RF_PARAMS_ECD_DEFAULT;

    void UpdateNumberOfVertexGroups() override;

    void ResetECD();

    void ResetOddColor();
    void ResetEBColor();
    void ResetEMColor();
    void ResetAllColors();

    void ResetCurrentIteration();
    void ResetMaxIterations();
    void ResetIterations();

    static void GenerateRosetteFractalVertices(std::vector<glm::vec3> &vertexData, int currentIteration, int maxIterations, glm::vec3 topLeftVertex, glm::vec3 bottomLeftVertex, glm::vec3 bottomRightVertex, glm::vec3 topRightVertex);
    void GenerateRosetteFractalColors(std::vector<glm::vec3> &colorData, int currentIteration, int maxIterations) const;
};