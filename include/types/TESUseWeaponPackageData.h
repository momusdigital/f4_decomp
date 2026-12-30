// TESUseWeaponPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESPackageData.h"

class BGSSaveFormBuffer;
class PackageLocation;
class PackageTarget;
class TESForm;
class TESObjectWEAP;
class TESPackageData;

class TESUseWeaponPackageData : public TESPackageData
{
public:
    virtual ~TESUseWeaponPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData *);
    void SetAttackTarget(PackageTarget *);
    virtual void SaveGame(BGSSaveFormBuffer *);

    PackageTarget *pAttackTarget;   // 0x8
    PackageLocation *pTargetLocation;   // 0x10
    bool bAlwaysHit;   // 0x18
    bool bDoNoDamage;   // 0x19
    bool bCrouch;   // 0x1a
    bool bHoldFire;   // 0x1b
    bool bVolleyFire;   // 0x1c
    bool bRepeatFire;   // 0x1d
    unsigned short sBurstCount;   // 0x1e
    unsigned short sVolleyShotsMin;   // 0x20
    unsigned short sVolleyShotsMax;   // 0x22
    float fVolleyWaitMin;   // 0x24
    float fVolleyWaitMax;   // 0x28
    TESObjectWEAP *pWeapon;   // 0x30
};   // 0x38
