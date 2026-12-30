// BGSDebrisData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct BGSDebrisData
{
public:
    __declspec(align(8)) uint8_t TextureIDA[0x18];   // BSTArray<BSResource::ID,BSTArrayHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t MaterialIDA[0x18];   // BSTArray<BSResource::ID,BSTArrayHeapAllocator>, 0x18
    BSTArray<unsigned int,BSTArrayHeapAllocator> AddOnsA;   // 0x30
    char *pFileName;   // 0x48
    unsigned char uiNumTexturesSRGB;   // 0x50
    char cPercentage;   // 0x51
    char cFlags;   // 0x52

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFileName(const char *);
    void Copy(BGSDebrisData *);
    bool GetHasCollisionData();
};   // 0x58
