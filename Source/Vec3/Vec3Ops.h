#pragma once

#include <glm/glm.hpp>

class Vec3Ops {
public:
    static glm::vec3 Vec3Lerp(glm::vec3 start, glm::vec3 end, float proportion);
    static glm::vec3 ProportionalJump(glm::vec3 start, glm::vec3 end, float proportion);
    static glm::vec3 MakeColorVec3(unsigned char r, unsigned char g, unsigned char b);
    static glm::mat3 MakeRotationMatrix(glm::vec3 origin, glm::mat2 rotateMatrix);
};