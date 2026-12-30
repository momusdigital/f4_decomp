// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1406d1940  bspathfinding/BSPathingGoal.h:106
extern "C" float real_7f7fffff;

struct BSPathingGoal {
    uint8_t unk00[0x44];
    float fGoalRadius;
    void SetGoalRadius(float val);
};

void BSPathingGoal::SetGoalRadius(float afRadius)
{
    if (afRadius <= 0.0f)
    {
        fGoalRadius = real_7f7fffff;
    }
    else
    {
        fGoalRadius = afRadius;
    }
}

// @f4 0x1406d19b0  bspathfinding/BSPathingRequest.h:156
extern "C" float real_7f7fffff;

struct BSPathingRequest {
    uint8_t unk00[0x8c];
    float Goal_fGoalRadius;
    void SetTargetRadius(float val);
};

void BSPathingRequest::SetTargetRadius(float afTargetRadius)
{
    if (afTargetRadius <= 0.0f)
    {
        Goal_fGoalRadius = real_7f7fffff;
    }
    else
    {
        Goal_fGoalRadius = afTargetRadius;
    }
}
