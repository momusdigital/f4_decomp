// ObjectstoAcquire: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESBoundObject;

struct ObjectstoAcquire
{
public:
    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    TESBoundObject *pObject;   // 0x8
    int iamount;   // 0x10
    int iWantValue;   // 0x14
    __declspec(align(8)) uint8_t spExtra[0x8];   // BSTSmartPointer<ExtraDataList const ,BSTSmartPointerIntrusiveRefCount>, 0x18
    int eType;   // 0x20
    bool bSteal;   // 0x24
    bool bKill;   // 0x25
};   // 0x28
