// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1400119b0  bscore/bscoremath.inl:203
extern float real_c0490fdb;
extern float TWOPI_BGSProcedureHeadtrack;
extern float real_40490fdb;
float GetAngleDelta_BGSProcedureHeadtrack(float afStartAngle, float afTargetAngle, float* afOutDir) {
    float x = afTargetAngle - afStartAngle;
    *afOutDir = 0.0f;
    if (x == 0.0f)
        return x;
    *afOutDir = 1.0f;
    if (x < 0.0f) {
        if (x > real_c0490fdb) {
            *afOutDir = -1.0f;
            return -x;
        }
        return x + 6.2831854820251465f;
    }
    if (x > real_40490fdb) {
        float r = TWOPI_BGSProcedureHeadtrack - x;
        *afOutDir = -1.0f;
        return r;
    }
    return x;
}

// @f4 0x140012970  VC/math.h:499
// Absolute value of a float.
float abs_float(float _X)
{
    return fabsf(_X);
}
