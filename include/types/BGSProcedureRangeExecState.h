// BGSProcedureRangeExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSPathingLocation.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/CompanionWarpUtil.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
struct BSNavmeshWaypoint;
class CustomActorPackageData;
class MovementMessageUpdateRequestImmediate;
class NiNode;
class NiPoint3;

class BGSProcedureRangeExecState : public BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>, public BSTEventSink<MovementMessageUpdateRequestImmediate>
{
public:
    // src: PC_PDB_2019
    enum RANGE_STATE
    {
        RANGE_STATE_RANGING,
        RANGE_STATE_WAITING_FOR_PATH,
        RANGE_STATE_CHECKING_PATH_FROM_LEADER,
        RANGE_STATE_FOLLOW,
        RANGE_STATE_WAYPOINT,
        RANGE_STATE_STAND,
    };

    // src: PC_PDB_2019
    enum DESTINATION_MODE
    {
        DESTINATION_MODE_OUT_AHEAD,
        DESTINATION_MODE_WANDER,
        DESTINATION_MODE_IDLE,
        DESTINATION_MODE_LEADER_STOPPED_TURN_TO_LEADER,
        DESTINATION_MODE_LEADER_STOPPED_GO_TO_LEADER,
        DESTINATION_MODE_LEADER_STOPPED_IDLE_AT_LEADER,
    };

    virtual ~BGSProcedureRangeExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void AddInvalidWaypoint(const BSNavmeshWaypoint &, const float);
    bool IsWaypointInvalid(const BSNavmeshWaypoint &) const;
    void UpdateInvalidWaypoints(const float);
    bool ShouldIdle() const;
    void EnumerateWaypointsWithinCylinderForActor(const Actor *, const NiPoint3 &, const float, const float);
    float EvalWaypointForActor(const Actor *, const BSNavmeshWaypoint &) const;

    NiPointer<NiNode> spWaypointGeometry;   // 0x10
    BSPathingLocation CurrentTargetLocation;   // 0x18
    __declspec(align(8)) uint8_t ValidWaypoints[0x18];   // BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t InvalidWaypoints[0x18];   // BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>, 0x60
    BSNavmeshWaypoint CurrentWaypoint;   // 0x78
    CompanionWarpUtil WarpUtil;   // 0x8c
    float fLastWaypointEvalTime;   // 0x98
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x9c
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0xa0
    __declspec(align(8)) uint8_t spParameters[0x8];   // BSTSmartPointer<MovementParameters,BSTSmartPointerIntrusiveRefCount>, 0xa8
    __declspec(align(8)) uint8_t spMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0xb0
    __declspec(align(8)) uint8_t spRequestFromLeaderToLocation[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0xb8
    int eState;   // 0xc0
    int eDestination;   // 0xc4
    __declspec(align(8)) uint8_t spSolution[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0xc8
    int iSpliceStartIndex;   // 0xd0
    int iSpliceEndIndex;   // 0xd4
    AITimeStamp MovementTimer;   // 0xd8
    AITimeStamp GoToLeaderCooldown;   // 0xdc
    AITimeStamp SideSwitchCooldown;   // 0xe0
    NiPoint3 IdleWanderPoint;   // 0xe4
    bool bDoSplice;   // 0xf0
    bool bPreferRightSide;   // 0xf1
    bool RequiresDirectPathFromLeader;   // 0xf2
    bool IsVisible;   // 0xf3
    NiPointer<TESObjectREFR> spLeaderRef;   // 0xf8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool SelectBestWaypointForActor(const Actor *, BSNavmeshWaypoint &);
};   // 0x100
