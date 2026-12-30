// TESHitEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class BSFixedString;
class TESObjectREFR;

class __declspec(align(2)) TESHitEvent
{
public:
    TESObjectREFR *GetTarget() const;
    TESObjectREFR *GetCause() const;
    const BSFixedString &GetMaterial() const;
    unsigned int GetSourceFormID() const;
    unsigned int GetProjectileFormID() const;

    __declspec(align(8)) uint8_t HitData[0xe0];   // HitData, 0x0
    NiPointer<TESObjectREFR> spTarget;   // 0xe0
    NiPointer<TESObjectREFR> spCause;   // 0xe8
    BSFixedString Material;   // 0xf0
    unsigned int uiSourceFormID;   // 0xf8
    unsigned int uiProjectileFormID;   // 0xfc
    bool bUsesHitData;   // 0x100
};   // 0x110
