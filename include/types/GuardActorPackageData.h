// GuardActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActorPackageData.h"

class BGSSaveFormBuffer;
class IAIWorldLocation;
class PackageTarget;

class GuardActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum GUARD_STATE
    {
        GUARD_STATE_INIT,
        GUARD_STATE_WAIT_TO_ATTACK,
    };

    virtual ~GuardActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer *);
    void IncWarningTimer(float);
    void SetAreas(const IAIWorldLocation *, const IAIWorldLocation *, const IAIWorldLocation *);
    void SetSuspiciousOf(PackageTarget *);
    void SetWarnFromLoc(const IAIWorldLocation *);

    int eState;   // 0x8
    __declspec(align(4)) uint8_t hGuardWarnedActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xc
    int iWarningCount;   // 0x10
    float fGuardTimer;   // 0x14
    const IAIWorldLocation *pWarnOnlyArea;   // 0x18
    const IAIWorldLocation *pWarnAndAttackArea;   // 0x20
    const IAIWorldLocation *pAttackImmediatelyArea;   // 0x28
    PackageTarget *pSuspiciousOf;   // 0x30
    const IAIWorldLocation *pWarnFromLoc;   // 0x38
    bool bInterruptMode;   // 0x40
    bool bWaitingForWarnAnimToFinish;   // 0x41

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInterruptMode(bool);
};   // 0x48
