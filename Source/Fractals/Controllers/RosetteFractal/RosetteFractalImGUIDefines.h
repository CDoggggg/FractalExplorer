#pragma once

//----------------------------------------------------------------------------------------------------------------------

#define RF_IMGUI_TITLE "Settings##ROSETTEFRACTAL"

//----------------------------------------------------------------------------------------------------------------------

#define RF_PARAMS_TITLE       "Parameters"
#define RF_PARAMS_ECD_TITLE   "Even Iteration Color Depth"
#define RF_PARAMS_ECD_TOOLTIP "Number of even iterations necessary to reach the max color."
#define RF_PARAMS_HEIGHT      54

#define RF_PARAMS_ECD_DEFAULT 3
#define RF_PARAMS_ECD_MIN     0

//----------------------------------------------------------------------------------------------------------------------

#define RF_COLORS_TITLE        "Colors"
#define RF_COLORS_ODD_TITLE    "Odd Iteration Color"
#define RF_COLORS_ODD_TOOLTIP  "Color of the squares on odd iterations."
#define RF_COLORS_EB_TITLE     "Base Even Iteration Color"
#define RF_COLORS_EB_TOOLTIP   "Base color of the squares on even iterations."
#define RF_COLORS_EM_TITLE     "Max Even Iteration Color"
#define RF_COLORS_EM_TOOLTIP   "Max color of the squares on even iterations."
#define RF_COLORS_HEIGHT       168

#define RF_COLORS_ODD_DEFAULT  glm::vec3(0.0f, 0.0f, 0.0f)
#define RF_COLORS_EB_DEFAULT   glm::vec3(1.0f, 1.0f, 1.0f)
#define RF_COLORS_EM_DEFAULT   glm::vec3(1.0f, 0.0f, 0.0f)

//----------------------------------------------------------------------------------------------------------------------

#define RF_ITERS_TITLE      "Iterations"
#define RF_ITERS_CI_TITLE   "Current Iteration"
#define RF_ITERS_CI_TOOLTIP "The current iteration of the rosette fractal."
#define RF_ITERS_MI_TITLE   "Max Iterations"
#define RF_ITERS_MI_TOOLTIP "Maximum number of iterations of the rosette fractal.\nWARNING: THIS MAY CAUSE SEVERE PERFORMANCE ISSUES!"
#define RF_ITERS_HEIGHT     128

#define RF_ITERS_CI_DEFAULT 0
#define RF_ITERS_CI_MIN     0
#define RF_ITERS_MI_DEFAULT 10
#define RF_ITERS_MI_MAX     20

//----------------------------------------------------------------------------------------------------------------------

#define RF_INT_FORMAT "%d"

//----------------------------------------------------------------------------------------------------------------------

#define RF_RESET_ALL_TITLE "Reset All"

#define RF_TOGGLE_MSG "Press ESC to toggle this menu."