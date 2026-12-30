// BSCloneReserver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BSCloneReserver : public NiRefObject
{
public:
    virtual ~BSCloneReserver();

    NiPointer<NiAVObject> spModel;   // 0x10
    int iCloneCount;   // 0x18
};   // 0x20
