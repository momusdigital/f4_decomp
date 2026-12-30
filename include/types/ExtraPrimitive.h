// ExtraPrimitive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSPrimitive;
class BGSSaveFormBuffer;

class ExtraPrimitive : public BSExtraData
{
public:
    virtual ~ExtraPrimitive();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    BGSPrimitive *pPrimitive;   // 0x18
};   // 0x20
