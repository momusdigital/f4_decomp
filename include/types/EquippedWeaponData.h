// EquippedWeaponData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/QueuedFile.h"
#include "shared/TESObjectWEAP.h"
#include "types/EquippedItemData.h"

class Actor;
class AimModel;
class BGSEquipIndex;
class BGSLoadFormBuffer;
class BGSSoundDescriptorForm;
class BGSSoundKeywordMapping;
class BSCloneReserver;
class EquippedItem;
class MuzzleFlash;
class NiAVObject;
class TESAmmo;

class EquippedWeaponData : public EquippedItemData
{
public:
    virtual ~EquippedWeaponData();
    void *GetFireLocationData(unsigned int) const;
    void GenerateFireLocationData(const Actor &, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    void PreloadWeapon(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    void SetupFireSounds(const Actor &, const BGSObjectInstanceT<TESObjectWEAP> &);
    void PlayFireSounds(const Actor &, const BGSObjectInstanceT<TESObjectWEAP> &);
    void StopLoopingFireSounds();
    void ReleaseSounds(bool);
    virtual void LoadGame(BGSLoadFormBuffer *, const EquippedItem &);
    void RefreshAttackHandle(const BGSSoundDescriptorForm &, float, NiAVObject *, const BGSObjectInstanceT<TESObjectWEAP> &);
    void RefreshReverbHandle(float, NiAVObject *, const BGSObjectInstanceT<TESObjectWEAP> &);
    void PlayAttackHandle();
    void PlayReverbHandle();

    TESAmmo *pAmmo;   // 0x10
    unsigned int uiAmmoCount;   // 0x18
    AimModel *pAimModel;   // 0x20
    MuzzleFlash *pMuzzleFlash;   // 0x28
    NiAVObject *pFireNode;   // 0x30
    int eAttackState;   // 0x38
    __declspec(align(8)) uint8_t FireLocationArray[0x18];   // BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,BSTArrayHeapAll, 0x40
    NiPointer<QueuedFile> spWeaponPreload;   // 0x58
    NiPointer<QueuedFile> spProjectilePreload;   // 0x60
    NiPointer<BSCloneReserver> spReserveProjectileClones;   // 0x68
    BSSoundHandle hIdleSound;   // 0x70
    BSSoundHandle hAttackSound;   // 0x78
    BSSoundHandle hReverbSound;   // 0x80
    BSSoundHandle hPrevAttack;   // 0x88
    BSSoundHandle hPrevReverb;   // 0x90
    const BGSSoundKeywordMapping *pAttackSoundData;   // 0x98
    bool bReverbSoundIsTail;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFireNode(NiAVObject *);
    void ClearFireLocationData();
    static unsigned int GetClassType();
};   // 0xa8
