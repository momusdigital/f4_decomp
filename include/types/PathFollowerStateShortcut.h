// PathFollowerStateShortcut: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IPathFollowerState.h"
#include "types/bhkCollisionQueryResultHandle.h"

class MovementPlannerAgentReturnDataSmallDelta;
struct MovementTweenerAgentOutputData;
class NiPoint3;
struct PathFollowerStateUpdateData;

class PathFollowerStateShortcut : public IPathFollowerState
{
public:
    virtual ~PathFollowerStateShortcut();
    void Init(const PathFollowerStateUpdateData &);
    virtual int Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    bool UpdateCanShortcut(const PathFollowerStateUpdateData &);
    void SubmitTrace(const NiPoint3 &, const NiPoint3 &, const float, const unsigned int);
    int CheckTraceResults();

    bhkCollisionQueryResultHandle hCastResult;   // 0x8
    __declspec(align(8)) uint8_t spCastShape[0x8];   // hkRefPtr<hknpSphereShape>, 0x10
    float fNextTraceTime;   // 0x18
    unsigned int uiCurrentPathNodeIndex;   // 0x1c
    unsigned int uiCurrentTraceNodeIndex;   // 0x20
    bool bCanShortcut;   // 0x24
};   // 0x28
