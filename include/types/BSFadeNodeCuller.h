// BSFadeNodeCuller: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiCullingProcess.h"

class NiAVObject;
class NiCamera;
class NiVisibleArray;

class BSFadeNodeCuller : public NiCullingProcess
{
public:
    virtual ~BSFadeNodeCuller();
    virtual void Process(NiAVObject *);
    virtual void Process(const NiCamera *, NiAVObject *, NiVisibleArray *);
};   // 0x120
