#pragma once

#include <functional>
#include <glm/glm.hpp>

class ImGUIHelper {
public:
    static void ImGUIStart();
    static void ImGUIEnd();

    static void CreateAndQueryResettableFloatSlider(bool& updateContainer, int id, const char* title, float& outputContainer, float minVal, float maxVal, const char* format, const std::function<void()>& sliderCallback, const std::function<void()>& resetCallback, const char* tooltip = nullptr);
    static void CreateAndQueryResettableIntSlider(bool& updateContainer, int id, const char* title, int& outputContainer, int minVal, int maxVal, const char* format, const std::function<void()>& sliderCallback, const std::function<void()>& resetCallback, const char* tooltip = nullptr);

    static void CreateAndQueryButtonWithCallback(bool &updateContainer, int id, const char* label, const std::function<void()>& callback, const char* tooltip = nullptr);
    static void CreateAndQueryCheckboxWithCallback(bool &updateContainer, int id, const char* label, bool& outputContainer, const std::function<void()>& callback, const char* tooltip = nullptr);

    static void CreateAndQueryResettableColorSelector(bool& updateContainer, int id, const char* title, glm::vec3& outputContainer, const std::function<void()>& selectorCallback, const std::function<void()>& resetCallback, const char* tooltip = nullptr);
};