// PatrolActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActorPackageData.h"

class ActorPackageLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;

class PatrolActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum PATROL_STATE
    {
        PATROL_STATE_INIT,
        PATROL_STATE_ATTACH_TO_PATH,
        PATROL_STATE_TRAVELING_TO_NEXT_REF,
        PATROL_STATE_AT_REF,
        PATROL_STATE_DEBUG_ACTOR_DELETED,
        PATROL_STATE_DEBUG_DESTRUCTED,
        NUM_PATROL_STATES,
    };

    virtual ~PatrolActorPackageData();
    bool SetNextReferenceForPatrol(bool, bool);
    bool QHasPatrolPoints() const;
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer *);
    void ClearReservedPatrolRef();
    bool SetCurrentReference(unsigned int, bool);
    void StartAtNearestPoint(const NiPoint3 &, bool, bool);

    int eState;   // 0x8
    float fCurrentTimeAtReference;   // 0xc
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x10
    __declspec(align(8)) uint8_t References[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x18
    unsigned int iLoopAroundIndex;   // 0x30
    bool bCircularArray;   // 0x34
    bool bPatrolDirection;   // 0x35
    unsigned int iCurrentReference;   // 0x38
};   // 0x40
