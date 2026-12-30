// CONDITION_ITEM_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/FUNCTION_DATA.h"

class BGSKeyword;
class TESGlobal;

struct CONDITION_ITEM_DATA
{
public:
    bool Compare(const CONDITION_ITEM_DATA &) const;
    char QFlags() const;
    BGSKeyword *GetLinkedKeyword() const;

    union
    {
        TESGlobal *pGlobal;   // 0x0
        float fValue;   // 0x0
    };
    __declspec(align(4)) uint8_t hRunOnRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    unsigned int uiDataID;   // 0xc
    FUNCTION_DATA FunctionData;   // 0x10
    char iFlags;   // 0x28
    unsigned char eObject;   // 0x29

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(const CONDITION_ITEM_DATA &);
};   // 0x30
