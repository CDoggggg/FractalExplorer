#pragma once

#define SQRT_3_OVER_2 0.86602540378443864676372317075293618347140262690519031402790348972596650845f

//----------------------------------------------------------------------------------------------------------------------

#define ST_IMGUI_TITLE "Settings##SIERPINSKITRANGLE"

//----------------------------------------------------------------------------------------------------------------------

#define ST_COLORS_TITLE     "Colors"
#define ST_COLORS_L_TITLE   "Bottom Left Color"
#define ST_COLORS_L_TOOLTIP "Color of the bottom left vertex of the triangle."
#define ST_COLORS_R_TITLE   "Bottom Right Color"
#define ST_COLORS_R_TOOLTIP "Color of the bottom right vertex of the triangle."
#define ST_COLORS_T_TITLE   "Top Color"
#define ST_COLORS_T_TOOLTIP "Color of the top vertex of the triangle."
#define ST_COLORS_HEIGHT    168

#define ST_COLORS_L_DEFAULT glm::vec3(1.0f, 0.0f, 0.0f)
#define ST_COLORS_R_DEFAULT glm::vec3(0.0f, 1.0f, 0.0f)
#define ST_COLORS_T_DEFAULT glm::vec3(0.0f, 0.0f, 1.0f)

//----------------------------------------------------------------------------------------------------------------------

#define ST_ITERS_TITLE      "Iterations"
#define ST_ITERS_CI_TITLE   "Current Iteration"
#define ST_ITERS_CI_TOOLTIP "The current iteration of the triangle."
#define ST_ITERS_MI_TITLE   "Max Iterations"
#define ST_ITERS_MI_TOOLTIP "Maximum number of iterations of the triangle.\nWARNING: THIS MAY CAUSE SEVERE PERFORMANCE ISSUES!"
#define ST_ITERS_HEIGHT     128

#define ST_ITERS_CI_DEFAULT 0
#define ST_ITERS_CI_MIN     0
#define ST_ITERS_MI_DEFAULT 10
#define ST_ITERS_MI_MAX     20

//----------------------------------------------------------------------------------------------------------------------

#define ST_INT_FORMAT "%d"

//----------------------------------------------------------------------------------------------------------------------

#define ST_RESET_ALL_TITLE "Reset All"

#define ST_TOGGLE_MSG "Press ESC to toggle this menu."