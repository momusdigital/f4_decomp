// BSIReverbType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSIReverbType
{
public:
    virtual int DoGetRoomLevel() const;
    virtual int DoGetRoomHFLevel() const;
    virtual float DoGetDecayTime() const;
    virtual float DoGetDecayHFRatio() const;
    virtual int DoGetReflectionLevel() const;
    virtual float DoGetReflectionDelay() const;
    virtual int DoGetReverbLevel() const;
    virtual float DoGetReverbDelay() const;
    virtual float DoGetDiffusion() const;
    virtual float DoGetDensity() const;
    virtual float DoGetHFReference() const;
};   // 0x8
