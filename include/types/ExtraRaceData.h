// ExtraRaceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"

class ExtraRaceData : public BSExtraData
{
public:
    virtual ~ExtraRaceData();

    NiPointer<QueuedFile> spPreloadedRaceData;   // 0x18
};   // 0x20
