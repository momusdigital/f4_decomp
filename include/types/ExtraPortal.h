// ExtraPortal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"

class BSPortal;

class ExtraPortal : public BSExtraData
{
public:
    virtual ~ExtraPortal();

    NiPointer<BSPortal> spPortal;   // 0x18
};   // 0x20
