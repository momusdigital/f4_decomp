// UseWeaponActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActorPackageData.h"

class BGSSaveFormBuffer;
class TESObjectREFR;

class UseWeaponActorPackageData : public ActorPackageData
{
public:
    virtual ~UseWeaponActorPackageData();
    virtual void HandleDeletedReference(TESObjectREFR *);
    virtual int GetPackageType();
    virtual void SaveGame(BGSSaveFormBuffer *);

    __declspec(align(4)) uint8_t hAttackTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
};   // 0x10
