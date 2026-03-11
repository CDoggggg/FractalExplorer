#pragma once

#include "../../FractalController.h"

#include "KochAntiSnowflakeImGUIDefines.h"

class KochAntiSnowflakeController final : public FractalController {
public:
    KochAntiSnowflakeController(const int windowWidth, const int windowHeight) : currentWindowWidth(windowWidth), currentWindowHeight(windowHeight) {
        numberOfVertexGroups = 3;
    }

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

    float maxXCoord = 1.0f;
    float maxYCoord = SQRT_3_OVER_2;

    bool isRotationFlipped = true;

    static constexpr int vertexGroupSize = 1;

    static constexpr auto rootTopVertex   = glm::vec3( 0.0f,  SQRT_3_OVER_2, 0.0f);
    static constexpr auto rootLeftVertex  = glm::vec3(-1.0f, -SQRT_3_OVER_2, 0.0f);
    static constexpr auto rootRightVertex = glm::vec3( 1.0f, -SQRT_3_OVER_2, 0.0f);

    static constexpr float vertexLerpProportion = 1.0f / 3.0f;
    // Rotates 60 degrees and scales by 1/3
    glm::mat3 rotationAndScaleMatrix = glm::mat3(
        1.0f / 6.0f,           -1.0f / (2.0f * SQRT_3), 0.0f,          // Column 1
        1.0f / (2.0f * SQRT_3), 1.0f / 6.0f,            0.0f,          // Column 2
        0.0f,                   0.0f,                   0.0f);         // Column 3

    glm::vec3 rootTopColor   = KAS_COLORS_T_DEFAULT;
    glm::vec3 rootLeftColor  = KAS_COLORS_L_DEFAULT;
    glm::vec3 rootRightColor = KAS_COLORS_R_DEFAULT;

    static constexpr float colorLerpProportion = 0.25f;

    void UpdateNumberOfVertexGroups() override;

    void FlipRotation();

    void ResetLeftColor();
    void ResetRightColor();
    void ResetTopColor();
    void ResetAllColors();

    void ResetCurrentIteration();
    void ResetMaxIterations();
    void ResetIterations();

    void CheckMaxCoords(glm::vec3 candidateVertex);

    void GenerateKochAntiSnowflakeVertices(std::vector<glm::vec3>& vertexData, int currentIteration, int maxIterations, glm::vec3 leftVertex, glm::vec3 rightVertex);
    static void GenerateKochAntiSnowflakeColors(std::vector<glm::vec3>& colorData, int currentIteration, int maxIterations, glm::vec3 leftColor, glm::vec3 rightColor);
};