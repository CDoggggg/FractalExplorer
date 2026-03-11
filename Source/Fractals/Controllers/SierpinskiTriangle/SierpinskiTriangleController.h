#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "../../FractalController.h"

#include "SierpinskiTriangleImGUIDefines.h"

class SierpinskiTriangleController final : public FractalController {
public:
    SierpinskiTriangleController() = default;

    [[nodiscard]] int GetVertexGroupSize() const override;

    void ResizeVertices(int width, int height) override;

    bool DrawAndCheckImGUIFractalControls();

    void GenerateVertexData(std::vector<glm::vec3>& vertexData) override;
    void GenerateColorData(std::vector<glm::vec3>& colorData) override;

private:
    static constexpr int vertexGroupSize = 3;

    glm::vec3 rootTopVertex   = glm::vec3( 0.0f,  SQRT_3_OVER_2, 0.0f);
    glm::vec3 rootLeftVertex  = glm::vec3(-1.0f, -SQRT_3_OVER_2, 0.0f);
    glm::vec3 rootRightVertex = glm::vec3( 1.0f, -SQRT_3_OVER_2, 0.0f);

    static constexpr float vertexLerpProportion = 0.5f;

    glm::vec3 rootTopColor   = ST_COLORS_T_DEFAULT;
    glm::vec3 rootLeftColor  = ST_COLORS_L_DEFAULT;
    glm::vec3 rootRightColor = ST_COLORS_R_DEFAULT;

    static constexpr float colorSeparationThreshold = 0.25f;

    void UpdateNumberOfVertexGroups() override;

    void ResetLeftColor();
    void ResetRightColor();
    void ResetTopColor();
    void ResetAllColors();

    void ResetCurrentIteration();
    void ResetMaxIterations();
    void ResetIterations();

    static void GenerateSierpinskiTriangleVertices(std::vector<glm::vec3>& vertexData, int currentIteration, int maxIterations, glm::vec3 topVertex, glm::vec3 leftVertex, glm::vec3 rightVertex);
    static void GenerateSierpinskiTriangleColors(std::vector<glm::vec3>& colorData, int currentIteration, int maxIterations, glm::vec3 topColor, glm::vec3 leftColor, glm::vec3 rightColor);
};