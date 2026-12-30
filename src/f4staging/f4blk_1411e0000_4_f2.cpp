// src/f4staging/f4blk_1411e0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1411e4540
namespace f4m_1411e4540 {
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    char pad34[4];
};
struct BSPathingNode {
    BSPathingLocation Location;
    char pad2C[72 - sizeof(BSPathingLocation)];
};
template <class T>
struct BSTArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    T* data() const { return (T*)BSTArrayHeapAllocator::data; }
};
struct BSPathingSolution {
    char pad00[0x90];
    BSTArrayData<BSPathingNode> CurrentPathingNodes;
};
struct CombatPathingRequest {
    char pad00[0x48];
    BSPathingGoal Goal;
    char padGoal[0x120 - 0x48 - sizeof(BSPathingGoal)];
    BSTArrayData<BSPathingStart> OptionalStartArray;
    char padArray[0x144 - 0x120 - sizeof(BSTArrayData<BSPathingStart>)];
    uint32_t Flags;
};
struct CombatPathBuilder {
    void* vtable;
    CombatPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    void FinishPath();
};
extern "C" {
    extern float DAT_14371c308, DAT_145ada540, DAT_142c4caf0;
    void FUN_1411e4310(CombatPathingRequest*, BSPathingSolution*);
    BSPathingLocation* FUN_1424891f0(BSPathingLocation*, const BSPathingLocation*);
    void FUN_142503940(BSPathingGoal*, const NiPoint3*, float);
}

void CombatPathBuilder::FinishPath() {
    BSPathingSolution* sol = this->spSolution;
    unsigned int index = 0;
    if (sol->CurrentPathingNodes.size != 0) {
        CombatPathingRequest* req = this->spRequest;
        if ((req->Goal.Location.uiFlags & 2u) > 0u) {
            BSPathingSolution* sol2 = this->spSolution;
            uint32_t count = sol2->CurrentPathingNodes.size;
            const BSPathingLocation* loc = (count == 0) ? nullptr : &sol2->CurrentPathingNodes.data()[count - 1].Location;
            uint8_t cd = req->Goal.Location.uiClientData;
            FUN_1424891f0(&req->Goal.Location, loc);
            req->Goal.Location.uiClientData = cd;
        }
    }

    CombatPathingRequest* request = this->spRequest;
    if (((unsigned char)(request->Flags >> 20) & 1) != 0) {
        FUN_142503940(&request->Goal, &request->Goal.Location.Location, DAT_145ada540 * DAT_14371c308);
    }

    BSPathingSolution* curSolution = this->spSolution;
    if (curSolution->CurrentPathingNodes.size != 0) {
        FUN_1411e4310(this->spRequest, curSolution);
        CombatPathingRequest* curRequest = this->spRequest;
        if (curRequest->OptionalStartArray.size == 0)
            return;
        BSPathingSolution* s = this->spSolution;
        const float* buffer = s->CurrentPathingNodes.size == 0 ? nullptr : (const float*)s->CurrentPathingNodes.data();
        for (uint32_t i = 0; i < curRequest->OptionalStartArray.size; ++i) {
            BSPathingStart* start = &curRequest->OptionalStartArray.data()[i];
            if (fabsf(start->Location.Location.x - buffer[0]) < DAT_142c4caf0 &&
                fabsf(start->Location.Location.y - buffer[1]) < DAT_142c4caf0) {
                start->Location.uiClientData |= 4;
                break;
            }
        }
    }
}
}   // namespace f4m_1411e4540
