#include "ImGUIHelper.h"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

void ImGUIHelper::ImGUIStart() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGUIHelper::ImGUIEnd() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImGUIHelper::CreateAndQueryResettableFloatSlider(bool& updateContainer, const int id, const char* title, float& outputContainer, const float minVal, const float maxVal, const char* format, const std::function<void()>& sliderCallback, const std::function<void()>& resetCallback, const char* tooltip) {
    ImGui::Text(title);
    ImGui::PushID(id);
    ImGui::SliderFloat("", &outputContainer, minVal, maxVal, format, ImGuiSliderFlags_AlwaysClamp);
    if (tooltip != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip(tooltip);
    if (ImGui::IsItemActive()) {
        updateContainer = true;
        if (sliderCallback != nullptr) sliderCallback();
    }
    ImGui::PopID();
    ImGui::SameLine();
    CreateAndQueryButtonWithCallback(updateContainer, id, "Reset", resetCallback);
}

void ImGUIHelper::CreateAndQueryResettableIntSlider(bool& updateContainer, const int id, const char* title, int& outputContainer, const int minVal, const int maxVal, const char* format, const std::function<void()>& sliderCallback, const std::function<void()>& resetCallback, const char* tooltip) {
    ImGui::Text(title);
    ImGui::PushID(id);
    ImGui::SliderInt("", &outputContainer, minVal, maxVal, format, ImGuiSliderFlags_AlwaysClamp);
    if (tooltip != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip(tooltip);
    if (ImGui::IsItemActive()) {
        updateContainer = true;
        if (sliderCallback != nullptr) sliderCallback();
    }
    ImGui::PopID();
    ImGui::SameLine();
    CreateAndQueryButtonWithCallback(updateContainer, id, "Reset", resetCallback);
}

void ImGUIHelper::CreateAndQueryButtonWithCallback(bool &updateContainer, const int id, const char *label, const std::function<void()>& callback, const char* tooltip) {
    ImGui::PushID(id);
    ImGui::SmallButton(label);
    if (tooltip != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip(tooltip);
    if (ImGui::IsItemActivated()) {
        updateContainer = true;
        if (callback != nullptr) callback();
    }
    ImGui::PopID();
}

void ImGUIHelper::CreateAndQueryCheckboxWithCallback(bool &updateContainer, const int id, const char* label, bool& outputContainer, const std::function<void()>& callback, const char* tooltip) {
    ImGui::PushID(id);
    ImGui::Checkbox(label, &outputContainer);
    if (tooltip != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip(tooltip);
    if (ImGui::IsItemActivated()) {
        updateContainer = true;
        if (callback != nullptr) callback();
    }
    ImGui::PopID();
}

void ImGUIHelper::CreateAndQueryResettableColorSelector(bool& updateContainer, const int id, const char* title, glm::vec3& outputContainer, const std::function<void()>& selectorCallback, const std::function<void()>& resetCallback, const char* tooltip) {
    ImGui::Text(title);
    float tempContainer[3] = {outputContainer.r, outputContainer.g, outputContainer.b};
    ImGui::PushID(id);
    ImGui::ColorEdit3("", tempContainer);
    if (tooltip != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip(tooltip);
    if (ImGui::IsItemActive()) {
        updateContainer = true;
        if (selectorCallback != nullptr) selectorCallback();
    }
    ImGui::PopID();
    outputContainer = glm::vec3{tempContainer[0], tempContainer[1], tempContainer[2]};
    ImGui::SameLine();
    CreateAndQueryButtonWithCallback(updateContainer, id, "Reset", resetCallback);
}