#pragma once

#include <vector>
#include <glm/glm.hpp>

class FractalController {
public:
    virtual ~FractalController() = default;

    virtual bool GoToNextIteration();
    virtual bool GoToPreviousIteration();

    [[nodiscard]] int GetNumberOfVertexGroups() const;
    [[nodiscard]] virtual int GetVertexGroupSize() const = 0;

    virtual void ResizeVertices(int width, int height) = 0;

    virtual void GenerateVertexData(std::vector<glm::vec3>& vertexData) = 0;
    virtual void GenerateColorData(std::vector<glm::vec3>& colorData) = 0;

protected:
    int currentIteration = 0;
    int maxNumberOfIterations = 10;

    int numberOfVertexGroups = 1;

    virtual void UpdateNumberOfVertexGroups() = 0;
};