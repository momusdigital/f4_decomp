// Functions of bspathfinding/BSNavmeshCoverEdge in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "types/BSNavmeshCoverEdgeBase.h"
#include "types/BSNavmeshCoverEdge.h"

// @f4 0x1424f9d90  bspathfinding/BSNavmeshCoverEdge.cpp:120
extern float BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE;
extern uint8_t BSNavmeshCoverEdgeBase_HEIGHT_MAX;
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;



// src: PC_PDB_2019 0x1424f9d90
unsigned char BSNavmeshCoverEdge::GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown)
{
    unsigned char ucResult = 0xff;
    if (afHeight >= 0.0f && afHeight < FLT_MAX)
    {
        float fHeight = BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE * afHeight;
        float fFloor = floorf(fHeight);
        long long llHeight;
        if (abRoundUp)
        {
            if (fHeight - fFloor >= 0.25f)
                llHeight = (long long)ceilf(fHeight); // Q14: 64-bit truncation, the game converts with a 64-bit cvttss2si
            else
                llHeight = (long long)fFloor;
        }
        else if (abRoundDown)
        {
            if (fHeight - fFloor >= 0.75f)
                llHeight = (long long)ceilf(fHeight);
            else
                llHeight = (long long)fFloor;
        }
        else
        {
            llHeight = (long long)fFloor;
        }

        unsigned char ucLimit = BSNavmeshCoverEdgeBase_HEIGHT_MAX;
        unsigned int uiHeight = (unsigned int)llHeight << BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;
        ucResult = uiHeight < ucLimit ? (unsigned char)uiHeight : ucLimit;
    }
    return ucResult;
}
