// MovementPlannerAgentNavmeshBounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "types/MovementAgent.h"

class BSPathingLocation;
class IMovementControllerRegisterInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
class NiPoint3;

class BSFixedString;
class MovementPlannerAgentNavmeshBounds : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent
{
public:
    // src: PC_PDB_2019
    enum OBSTACLE_STATE
    {
        OS_INVALID = -1,
        OS_BUILDING,
        OS_TESTING,
    };

    virtual ~MovementPlannerAgentNavmeshBounds();
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    bool RequestObstacleSet(BSPathingLocation &, float);
    bool CheckVelocity(BSPathingLocation &, const NiPoint3 &, float, float, float);

    unsigned int MyID;   // 0x28
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x30
    BSReadWriteLock Lock;   // 0x38
    int eState;   // 0x40
    float fNormalizedDeceleration;   // 0x44
    float fTimeSinceLastRequest;   // 0x48
    __declspec(align(8)) uint8_t spPendingObstacles[0x8];   // BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t CurrentObstacles[0x2b0];   // BSTSmallArray<VelocityObstacle::ObstaclePolygon,4>, 0x58
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x308
    float fNormalizedPathSpeed;   // 0x310

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x318
