// BSTransformExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiTransform.h"

class NiRTTI;

class BSTransformExtra : public NiExtraData
{
public:
    virtual ~BSTransformExtra();
    virtual const NiRTTI *GetRTTI() const;

    NiTransform kTransform;   // 0x20
};   // 0x60
