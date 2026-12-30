// InitWornFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"

class BGSInventoryItem;
class TESBoundObject;

class InitWornFunctor
{
public:
    bool ItemQualifies(const BGSInventoryItem &);

    __declspec(align(8)) uint8_t rRef[0x8];   // TESObjectREFR &, 0x0
    __declspec(align(8)) uint8_t rspBipedAnim[0x8];   // const BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> &, 0x8
    ENUM_FORM_ID eTargetFormType;   // 0x10
    ENUM_FORM_ID eCurrentFormType;   // 0x14
    TESBoundObject *pCurrentObj;   // 0x18
    bool bFavorites;   // 0x20
    bool bOK;   // 0x21

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetShouldAttemptVisitFavorite(TESBoundObject *) const;
};   // 0x28
