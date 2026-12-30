// ExtraPowerArmorPreload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"

class ExtraPowerArmorPreload : public BSExtraData
{
public:
    virtual ~ExtraPowerArmorPreload();

    NiPointer<QueuedFile> spPreloadedPowerArmorData;   // 0x18
    bool bPostProcessed;   // 0x20
};   // 0x28
