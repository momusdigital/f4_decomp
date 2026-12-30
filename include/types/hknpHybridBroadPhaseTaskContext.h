// hknpHybridBroadPhaseTaskContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkAabb16;
class hknpBody;
class hknpBodyManager;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpSimulationContext;

class hknpHybridBroadPhaseTaskContext
{
public:
    hknpSimulationContext *m_simulationContext;   // 0x0
    hknpHybridBroadPhase *m_broadPhase;   // 0x8
    hknpBody *m_bodies;   // 0x10
    const hkAabb16 *m_previousAabbs;   // 0x18
    hknpBodyManager *m_bodyManager;   // 0x20
    hknpHBPUpdateDirtyBodiesTask *m_updateDirtyBodiesTask;   // 0x28
    hknpHBPUpdateTreeTask *m_updateTreeTaskPool[8];   // 0x30
    hknpHBPTreeVsTreeTask *m_treeVsTreeTaskPool[16];   // 0x70
    hknpHBPFinishUpdateTask *m_finishUpdateTask;   // 0xf0
    void *m_newPairsStream;   // hkBlockStream<hknpBodyIdPair> *, 0xf8
};   // 0x100
