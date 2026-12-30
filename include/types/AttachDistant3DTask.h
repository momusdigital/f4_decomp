// AttachDistant3DTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/IOTask.h"

class NiNode;
class TESObjectREFR;

class AttachDistant3DTask : public IOTask
{
public:
    virtual ~AttachDistant3DTask();

    TESObjectREFR *pRef;   // 0x40
    NiPointer<NiNode> spNode;   // 0x48
};   // 0x50
