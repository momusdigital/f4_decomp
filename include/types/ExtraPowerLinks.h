// ExtraPowerLinks: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESFile;

class ExtraPowerLinks : public BSExtraData
{
public:
    virtual ~ExtraPowerLinks();
    void Load(TESFile *);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t PowerLinksA[0x18];   // BSTArray<ExtraPowerLinks::Element,BSTArrayHeapAllocator>, 0x18
};   // 0x30
