// SandBoxTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSaveFormBuffer;

class BGSLoadFormBuffer;
class SandBoxTarget
{
public:
    void SetCachedScore(int) const;
    void SaveGame(BGSSaveFormBuffer *) const;

    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    int eProcedure;   // 0x4
    int iBaseScore;   // 0x8
    unsigned int iFurnitureIndex;   // 0xc
    int iCachedScore;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetSandboxProcedure() const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x14
