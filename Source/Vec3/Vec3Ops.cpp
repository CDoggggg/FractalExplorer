#include "Vec3Ops.h"

glm::vec3 Vec3Ops::Vec3Lerp(const glm::vec3 start, const glm::vec3 end, const float proportion) {
    return start + (end - start) * proportion;
}

glm::vec3 Vec3Ops::ProportionalJump(const glm::vec3 start, const glm::vec3 end, const float proportion) {
    return end + (end - start) * proportion;
}

glm::vec3 Vec3Ops::MakeColorVec3(const unsigned char r, const unsigned char g, const unsigned char b) {
    return {static_cast<float>(r) / 255.0f, static_cast<float>(g) / 255.0f, static_cast<float>(b) / 255.0f};
}

glm::mat3 Vec3Ops::MakeRotationMatrix(const glm::vec3 origin, const glm::mat2 rotateMatrix) {
    auto rotationMatrixAdjusted = glm::mat2x3(rotateMatrix);
    glm::vec3 translationColumn = glm::mat3(glm::mat2(1.0f) - rotateMatrix) * origin;
    return {rotationMatrixAdjusted[0], rotationMatrixAdjusted[1], translationColumn};
}
