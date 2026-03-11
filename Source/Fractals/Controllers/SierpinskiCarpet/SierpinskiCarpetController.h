#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "../../../Vec3/Vec3Ops.h"
#include "../../FractalController.h"

#include "SierpinskiCarpetImGUIDefines.h"

class SierpinskiCarpetController final : public FractalController {
public:
    SierpinskiCarpetController() {
        maxNumberOfIterations = SC_ITERS_MI_DEFAULT;
    }

    [[nodiscard]] int GetVertexGroupSize() const override;

    void ResizeVertices(int width, int height) override;

    bool DrawAndCheckImGUIFractalControls();

    void GenerateVertexData(std::vector<glm::vec3>& vertexData) override;
    void GenerateColorData(std::vector<glm::vec3>& colorData) override;

private:
    static constexpr int vertexGroupSize = 4;

    glm::vec3 rootTopLeftVertex     = glm::vec3(-1.0f,  1.0f, 0.0f);
    glm::vec3 rootBottomLeftVertex  = glm::vec3(-1.0f, -1.0f, 0.0f);
    glm::vec3 rootBottomRightVertex = glm::vec3( 1.0f, -1.0f, 0.0f);
    glm::vec3 rootTopRightVertex    = glm::vec3( 1.0f,  1.0f, 0.0f);

    static constexpr float vertexLerpProportion = 1.0f / 3.0f;

    glm::vec3 rootTopLeftColor     = SC_COLORS_TL_DEFAULT;
    glm::vec3 rootBottomLeftColor  = SC_COLORS_BL_DEFAULT;
    glm::vec3 rootBottomRightColor = SC_COLORS_BR_DEFAULT;
    glm::vec3 rootTopRightColor    = SC_COLORS_TR_DEFAULT;

    static constexpr float colorSeparationThreshold = 1.0f / 12.0f;

    void UpdateNumberOfVertexGroups() override;

    void ResetTopLeftColor();
    void ResetBottomLeftColor();
    void ResetBottomRightColor();
    void ResetTopRightColor();
    void ResetAllColors();

    void ResetCurrentIteration();
    void ResetMaxIterations();
    void ResetIterations();

    static void GenerateSierpinskiCarpetVertices(std::vector<glm::vec3>& vertexData, int currentIteration, int maxIterations, glm::vec3 topLeftVertex, glm::vec3 bottomLeftVertex, glm::vec3 bottomRightVertex, glm::vec3 topRightVertex);
    static void GenerateSierpinskiCarpetColors(std::vector<glm::vec3>& colorData, int currentIteration, int maxIterations, glm::vec3 topLeftColor, glm::vec3 bottomLeftColor, glm::vec3 bottomRightColor, glm::vec3 topRightColor);
};
