// SavedFormData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSChangeFlags.h"

class TESForm;

#pragma pack(push, 1)
struct SavedFormData
{
public:
    unsigned int GetTotalCompressedSize();
    unsigned int GetTotalSize();
    void GetFormName(char *, unsigned int);

    unsigned int iFormID;   // 0x0
    BGSChangeFlags iChangeFlags;   // 0x4
    unsigned int iSize;   // 0x8
    unsigned int uiCompressedSize;   // 0xc
    unsigned int iOverhead;   // 0x10
    unsigned int iDebugOverhead;   // 0x14
    TESForm *pForm;   // 0x18
    unsigned char cVersion;   // 0x20
    bool bUnloaded;   // 0x21
};   // 0x22
#pragma pack(pop)
