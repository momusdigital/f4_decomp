// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1406c7d90  bscore/bscoremath.inl:239
extern float TWOPI_BGSProcedureActivate; // 2 pi

// The turn from angle a to angle b as a distance and a direction: returns distance * direction,
// where the distance is taken the short way round.
float GetAngleDelta(float afStartAngle, float afTargetAngle)
{
    float direction = 0.0f;
    float diff = afTargetAngle - afStartAngle;
    if (diff != 0.0f)
    {
        direction = 1.0f;
        if (!(diff >= 0.0f))
        {
            if (diff > -3.1415927f)
            {
                diff = -diff;
                direction = -1.0f;
            }
            else
            {
                diff = diff + TWOPI_BGSProcedureActivate;
            }
        }
        else if (diff > 3.1415927f)
        {
            diff = TWOPI_BGSProcedureActivate - diff;
            direction = -1.0f;
        }
    }
    return direction * diff;
}

// @f4 0x1406c7e70  bspathfinding/BSPathingSpline.h:237

// A cubic polynomial curve plus a plane constraint.  src: reasoned name
struct BSPathingSpline
{
    NiPoint3 c3;    // 0x00
    NiPoint3 c2;    // 0x0c
    NiPoint3 c1;    // 0x18
    NiPoint3 c0;    // 0x24
    float SplineDelta_x;  // 0x30
    float SplineDelta_y;  // 0x34
    float SplineDelta_z;  // 0x38
    float fOneOverDeltaSqrXYLength;   // 0x3c
    void Interpolate(float t, float* out) const;
};

// src: reasoned name — evaluates the curve at t and writes the point plus offset.
void BSPathingSpline::Interpolate(float afParameter, float* arOutPoint) const
{
    float x = ((c3.x * afParameter + c2.x) * afParameter + c1.x) * afParameter;
    float y = ((c3.y * afParameter + c2.y) * afParameter + c1.y) * afParameter;
    float z = ((c3.z * afParameter + c2.z) * afParameter + c1.z) * afParameter;

    arOutPoint[0] = x;
    arOutPoint[1] = y;
    arOutPoint[2] = z;

    if (fOneOverDeltaSqrXYLength != FLT_MAX)
        arOutPoint[2] = (y * SplineDelta_y + x * SplineDelta_x) * SplineDelta_z * fOneOverDeltaSqrXYLength;

    arOutPoint[0] = x + c0.x;
    arOutPoint[1] = y + c0.y;
    arOutPoint[2] = c0.z + arOutPoint[2];
}

// @f4 0x1406c8120  bspathfinding/BSPathingRequest.h:166
extern const float real_00800000;  // FLT_MIN, "no value" sentinel

struct BSPathingRequest
{
    char    pad00[0x48];
    float   Goal_TargetPoint_x;      // 48
    char    pad4C[0x8];
    float   Goal_fTargetAngleTolerance;  // 54
    char    pad58[0x2b];
    uint8_t Goal_Location_uiClientData;     // 83
    void SetGoalAngleToFace(float value, float secondary);
};

void BSPathingRequest::SetGoalAngleToFace(float afTargetAngle, float afTolerance)
{
    Goal_Location_uiClientData &= ~8;
    Goal_Location_uiClientData |= 4;
    if (afTolerance != real_00800000)
    {
        Goal_TargetPoint_x = afTargetAngle;
        Goal_fTargetAngleTolerance = afTolerance;
    }
    else
    {
        Goal_TargetPoint_x = afTargetAngle;
    }
}
