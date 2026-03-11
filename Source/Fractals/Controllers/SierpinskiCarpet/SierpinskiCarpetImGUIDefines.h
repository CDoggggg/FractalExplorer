#pragma once

#define SC_IMGUI_TITLE "Settings##SIERPINSKICARPET"

//----------------------------------------------------------------------------------------------------------------------

#define SC_COLORS_TITLE      "Colors"
#define SC_COLORS_TL_TITLE   "Top Left Color"
#define SC_COLORS_TL_TOOLTIP "Color of the top left vertex of the carpet."
#define SC_COLORS_BL_TITLE   "Bottom Left Color"
#define SC_COLORS_BL_TOOLTIP "Color of the bottom left vertex of the carpet."
#define SC_COLORS_BR_TITLE   "Bottom Right Color"
#define SC_COLORS_BR_TOOLTIP "Color of the bottom right vertex of the carpet."
#define SC_COLORS_TR_TITLE   "Top Right Color"
#define SC_COLORS_TR_TOOLTIP "Color of the top right vertex of the carpet."
#define SC_COLORS_HEIGHT     208

#define SC_COLORS_TL_DEFAULT Vec3Ops::MakeColorVec3(106, 255, 000)
#define SC_COLORS_BL_DEFAULT Vec3Ops::MakeColorVec3(000, 170, 255)
#define SC_COLORS_BR_DEFAULT Vec3Ops::MakeColorVec3(242, 000, 255)
#define SC_COLORS_TR_DEFAULT Vec3Ops::MakeColorVec3(255, 140, 000)

//----------------------------------------------------------------------------------------------------------------------

#define SC_ITERS_TITLE      "Iterations"
#define SC_ITERS_CI_TITLE   "Current Iteration"
#define SC_ITERS_CI_TOOLTIP "The current iteration of the carpet."
#define SC_ITERS_MI_TITLE   "Max Iterations"
#define SC_ITERS_MI_TOOLTIP "Maximum number of iterations of the carpet.\nWARNING: THIS MAY CAUSE SEVERE PERFORMANCE ISSUES!"
#define SC_ITERS_HEIGHT     128

#define SC_ITERS_CI_DEFAULT 0
#define SC_ITERS_CI_MIN     0
#define SC_ITERS_MI_DEFAULT 7
#define SC_ITERS_MI_MAX     15

//----------------------------------------------------------------------------------------------------------------------

#define SC_INT_FORMAT "%d"

//----------------------------------------------------------------------------------------------------------------------

#define SC_RESET_ALL_TITLE "Reset All"

#define SC_TOGGLE_MSG "Press ESC to toggle this menu."