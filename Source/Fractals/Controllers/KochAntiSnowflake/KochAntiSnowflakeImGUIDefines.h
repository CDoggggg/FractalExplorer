#pragma once

#define SQRT_3        1.73205080756887729352744634150587236694280525381038062805580697945193301690f
#define SQRT_3_OVER_2 0.86602540378443864676372317075293618347140262690519031402790348972596650845f

//----------------------------------------------------------------------------------------------------------------------

#define KAS_IMGUI_TITLE "Settings##KOCHANTISNOWFLAKE"

//----------------------------------------------------------------------------------------------------------------------

#define KAS_PARAMS_TITLE       "Parameters"
#define KAS_PARAMS_INV_TITLE   "Invert"
#define KAS_PARAMS_INV_TOOLTIP "Whether or not to invert each rotation.\nChecked = Koch Anti-Snowflake; Unchecked = Koch Snowflake."
#define KAS_PARAMS_HEIGHT 36

//----------------------------------------------------------------------------------------------------------------------

#define KAS_COLORS_TITLE     "Colors"
#define KAS_COLORS_L_TITLE   "Bottom Left Color"
#define KAS_COLORS_L_TOOLTIP "Color of the bottom left vertex of the snowflake."
#define KAS_COLORS_R_TITLE   "Bottom Right Color"
#define KAS_COLORS_R_TOOLTIP "Color of the bottom right vertex of the snowflake."
#define KAS_COLORS_T_TITLE   "Top Color"
#define KAS_COLORS_T_TOOLTIP "Color of the top vertex of the snowflake."
#define KAS_COLORS_HEIGHT    168

#define KAS_COLORS_L_DEFAULT glm::vec3(1.0f, 0.0f, 0.0f)
#define KAS_COLORS_R_DEFAULT glm::vec3(0.0f, 1.0f, 0.0f)
#define KAS_COLORS_T_DEFAULT glm::vec3(0.0f, 0.0f, 1.0f)

//----------------------------------------------------------------------------------------------------------------------

#define KAS_ITERS_TITLE      "Iterations"
#define KAS_ITERS_CI_TITLE   "Current Iteration"
#define KAS_ITERS_CI_TOOLTIP "The current iteration of the snowflake."
#define KAS_ITERS_MI_TITLE   "Max Iterations"
#define KAS_ITERS_MI_TOOLTIP "Maximum number of iterations of the snowflake.\nWARNING: THIS MAY CAUSE SEVERE PERFORMANCE ISSUES!"
#define KAS_ITERS_HEIGHT     128

#define KAS_ITERS_CI_DEFAULT 0
#define KAS_ITERS_CI_MIN     0
#define KAS_ITERS_MI_DEFAULT 10
#define KAS_ITERS_MI_MAX     20

//----------------------------------------------------------------------------------------------------------------------

#define KAS_INT_FORMAT "%d"

//----------------------------------------------------------------------------------------------------------------------

#define KAS_RESET_ALL_TITLE "Reset All"

#define KAS_TOGGLE_MSG "Press ESC to toggle this menu."