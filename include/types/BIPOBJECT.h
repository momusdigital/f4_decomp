// BIPOBJECT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstance.h"

class BGSObjectInstanceExtra;
class BGSTextureSet;
class ModelReferenceEffect;
class TESModel;
class TESObjectARMA;

struct BIPOBJECT
{
public:
    void Clear();

    BGSObjectInstance Parent;   // 0x0
    BGSObjectInstanceExtra *pModExtra;   // 0x10
    TESObjectARMA *pArmorAddon;   // 0x18
    TESModel *pPart;   // 0x20
    BGSTextureSet *pSkinTexture;   // 0x28
    NiPointer<NiAVObject> spPartClone;   // 0x30
    __declspec(align(8)) uint8_t HandleList[0x8];   // BSModelDB::HandleListHead, 0x38
    __declspec(align(8)) uint8_t spObjectGraphManager[0x8];   // BSTSmartPointer<WeaponAnimationGraphManagerHolder,BSTSmartPointerIntrusiveRefCount>, 0x40
    NiPointer<ModelReferenceEffect> spHitEffect;   // 0x48
    bool bSkinned;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetModExtra(const BGSObjectInstanceExtra *);
};   // 0x58
