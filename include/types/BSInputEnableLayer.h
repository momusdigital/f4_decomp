// BSInputEnableLayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSInputEnableLayer
{
public:
    unsigned int QLayerID() const;
    void EnableUserEvent(unsigned int, bool, int) const;
    void IncRef();
    unsigned int DecRef();

    unsigned int uiLayerID;   // 0x0
    unsigned int uiRefCount;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void EnableOtherEvent(unsigned int, bool, int);
    void Reset() const;
};   // 0x8
