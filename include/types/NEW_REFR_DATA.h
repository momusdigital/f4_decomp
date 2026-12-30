// NEW_REFR_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSObjectInstanceExtra;
class BGSPrimitive;
struct INSTANCE_FILTER;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

struct NEW_REFR_DATA
{
public:
    virtual void HandlePre3D(TESObjectREFR &);

    NiPoint3 kLocation;   // 0x8
    NiPoint3 kDirection;   // 0x14
    TESBoundObject *pObject;   // 0x20
    TESObjectCELL *pInterior;   // 0x28
    TESWorldSpace *pWorld;   // 0x30
    TESObjectREFR *pReference;   // 0x38
    BGSPrimitive *pAddPrimitive;   // 0x40
    void *pAdditionalData;   // 0x48
    __declspec(align(8)) uint8_t spExtra[0x8];   // BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>, 0x50
    INSTANCE_FILTER *pInstanceFilter;   // 0x58
    BGSObjectInstanceExtra *pModExtra;   // 0x60
    unsigned short uiMaxLevel;   // 0x68
    bool bForcePersist;   // 0x6a
    bool bClearStillLoadingFlag;   // 0x6b
    bool bInitializeScripts;   // 0x6c
    bool bInitiallyDisabled;   // 0x6d
};   // 0x70
