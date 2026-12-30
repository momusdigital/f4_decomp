// Functions of Scaleform/render/Render_HitTest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142397920  Scaleform/render/render_math2d.h:145
extern "C" float Scaleform_Render_Math2D_LinePointDistance_float(float a1, float a2, float a3, float a4, float a5, float a6);

// src: reasoned name — forwards the six values and returns the magnitude.
float Scaleform_Render_Math2D_LinePointDistanceAbs(float x1, float y1, float x2, float y2, float x, float y)
{
    float result = Scaleform_Render_Math2D_LinePointDistance_float(x1, y1, x2, y2, x, y);
    return fabsf(result);
}
