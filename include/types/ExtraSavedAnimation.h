// ExtraSavedAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/BGSLoadGameSubBuffer.h"

class ExtraSavedAnimation : public BSExtraData
{
public:
    virtual ~ExtraSavedAnimation();
    void DeleteBuffer();

    BGSLoadGameSubBuffer AnimationBuffer;   // 0x18
};   // 0x20
