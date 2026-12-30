// QueuedHead: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFaceGenPendingHeadData.h"

class QueuedHead : public BSFaceGenPendingHeadData
{
public:
    virtual ~QueuedHead();
    virtual bool TryCompleteTask();

    bool bGeneticsApplied;   // 0x88
    bool bCustomMorphsApplied;   // 0x89
};   // 0x90
