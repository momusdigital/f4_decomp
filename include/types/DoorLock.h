// DoorLock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/REFR_LOCK.h"

class Actor;
class ActorLockData;
class TESForm;
class TESGlobal;
class TESObjectCELL;
class TESObjectREFR;

class DoorLock
{
public:
    void SetFromDoorRef(TESObjectREFR *);
    bool CanActorIgnoreDoorLock(const ActorLockData &, bool) const;
    bool CanActorIgnoreDoorLock(Actor *, bool, bool) const;
    bool CanActorUnlockDoorLock(const ActorLockData &, TESObjectREFR *, bool &) const;
    bool CanActorUnlockDoorLock(Actor *, TESObjectREFR *, bool &) const;
    bool IsAnOwner(const ActorLockData &, bool) const;
    bool IsAnOwner(Actor *, bool) const;

    REFR_LOCK LockData;   // 0x0
    TESObjectCELL *pDoorCell;   // 0x18
    TESObjectCELL *pTeleportDoorCell;   // 0x20
    TESForm *pOwnershipForm;   // 0x28
    int iOwnershipRank;   // 0x30
    TESGlobal *pOwnershipGlobal;   // 0x38
};   // 0x40
