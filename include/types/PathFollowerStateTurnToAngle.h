// PathFollowerStateTurnToAngle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IPathFollowerState.h"
#include "types/BSPathingFaceTarget.h"

struct BSPathingFaceTarget;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;

class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    virtual ~PathFollowerStateTurnToAngle();
    void Init(const BSPathingFaceTarget &);
    virtual int Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);

    BSPathingFaceTarget FaceTarget;   // 0x8
};   // 0x28
