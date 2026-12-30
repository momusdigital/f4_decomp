// hknpHBPUpdateTreeTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpHybridBroadPhaseTaskContext;

class hknpHBPUpdateTreeTask : public hkTask
{
public:
    virtual ~hknpHBPUpdateTreeTask();
    virtual void process();

    const hknpHybridBroadPhaseTaskContext *m_context;   // 0x10
    const int m_treeIndex;   // 0x18
};   // 0x20
