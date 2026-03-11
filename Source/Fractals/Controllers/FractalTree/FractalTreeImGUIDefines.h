#pragma once

#define FT_IMGUI_TITLE "Settings##FRACTALTREE"

//----------------------------------------------------------------------------------------------------------------------

#define FT_PARAMS_TITLE       "Parameters"
#define FT_PARAMS_LBA_TITLE   "Lateral Branch Angle"
#define FT_PARAMS_LBA_TOOLTIP "Angle (in degrees) between offshoots and their respective parent branch."
#define FT_PARAMS_BDA_TITLE   "Branch Deflection Angle"
#define FT_PARAMS_BDA_TOOLTIP "Angle (in degrees) between continuations and their respective parent branch."
#define FT_PARAMS_BSF_TITLE   "Branch Scaling Factor"
#define FT_PARAMS_BSF_TOOLTIP "Percent decrease in the length of each subsequent branch."
#define FT_PARAMS_LCD_TITLE   "Leaf Color Depth"
#define FT_PARAMS_LCD_TOOLTIP "First iteration for the leaf color."
#define FT_PARAMS_HEIGHT      208

#define FT_PARAMS_LBA_DEFAULT 27.5f
#define FT_PARAMS_LBA_MIN     0.0f
#define FT_PARAMS_LBA_MAX     90.0f
#define FT_PARAMS_BDA_DEFAULT 0.0f
#define FT_PARAMS_BDA_MIN     0.0f
#define FT_PARAMS_BDA_MAX     90.0f
#define FT_PARAMS_BSF_DEFAULT 65.0f
#define FT_PARAMS_BSF_MIN     0.0f
#define FT_PARAMS_BSF_MAX     100.0
#define FT_PARAMS_LCD_DEFAULT 6
#define FT_PARAMS_LCD_MIN     0

//----------------------------------------------------------------------------------------------------------------------

#define FT_COLORS_TITLE      "Colors"
#define FT_COLORS_BC_TITLE   "Bark Color"
#define FT_COLORS_BC_TOOLTIP "Color of the tree up until branches created on iteration "
#define FT_COLORS_LC_TITLE   "Leaf Color"
#define FT_COLORS_LC_TOOLTIP "Color of the tree after branches created on iteration "
#define FT_COLORS_HEIGHT     128

#define FT_COLORS_BC_DEFAULT Vec3Ops::MakeColorVec3(40, 30, 24)
#define FT_COLORS_LC_DEFAULT Vec3Ops::MakeColorVec3(16, 65, 31)

//----------------------------------------------------------------------------------------------------------------------

#define FT_ITERS_TITLE      "Iterations"
#define FT_ITERS_CI_TITLE   "Current Iteration"
#define FT_ITERS_CI_TOOLTIP "The current iteration of the fractal tree."
#define FT_ITERS_MI_TITLE   "Max Iterations"
#define FT_ITERS_MI_TOOLTIP "Maximum number of iterations of the fractal tree.\nWARNING: THIS MAY CAUSE SEVERE PERFORMANCE ISSUES!"
#define FT_ITERS_HEIGHT     128

#define FT_ITERS_CI_DEFAULT 0
#define FT_ITERS_CI_MIN     0
#define FT_ITERS_MI_DEFAULT 18
#define FT_ITERS_MI_MAX     30

//----------------------------------------------------------------------------------------------------------------------

#define FT_ANGLE_FORMAT   "%.3f°"
#define FT_PERCENT_FORMAT "%.3f%%"
#define FT_INT_FORMAT     "%d"

//----------------------------------------------------------------------------------------------------------------------

#define FT_RESET_ALL_TITLE "Reset All"

#define FT_TOGGLE_MSG "Press ESC to toggle this menu."