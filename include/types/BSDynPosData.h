// BSDynPosData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiRTTI;

class BSDynPosData : public NiExtraData
{
public:
    virtual ~BSDynPosData();
    virtual const NiRTTI *GetRTTI() const;

    char *pBuffer;   // 0x18
};   // 0x20
