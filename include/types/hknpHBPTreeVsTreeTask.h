// hknpHBPTreeVsTreeTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpHybridBroadPhaseTaskContext;

class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    virtual ~hknpHBPTreeVsTreeTask();
    virtual void process();

    const hknpHybridBroadPhaseTaskContext *m_context;   // 0x10
    const int m_treePairIndex;   // 0x18
    __declspec(align(8)) uint8_t m_bodyPairsStream[0x100];   // hkBlockStream<hknpBodyIdPair>, 0x20
};   // 0x120
