// BGSTerrainUpdateManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSQueuedTerrainUpdate;
class BGSTerrainNode;

class BGSTerrainUpdateManager
{
public:
    bool RequestExistence(BGSTerrainNode *, const int &);
    void ProcessUpdates();
    bool RequestTerrainExistence(BGSTerrainNode *);
    bool RequestObjectExistence(BGSTerrainNode *);

    BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator> PendingUpdates;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckForRedundantUpdates(BGSTerrainNode *, const int &);
};   // 0x18
