// BSSubBehaviorGraphSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

struct SharedBehaviorGraphData;
struct SubgraphHandle;

class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    static void InitSDM();
    static void KillSDM();
    void RemoveSubGraph(const SubgraphHandle &);
    const SharedBehaviorGraphData *GetDataIfLoaded(const SubgraphHandle &, const int &) const;

    __declspec(align(8)) uint8_t SubBehaviorMap[0x30];   // BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTabl, 0x8
    BSTArray<unsigned char,BSTArrayHeapAllocator> SubBehaviorIDSetA;   // 0x38
    BSSpinLock InternalsLock;   // 0x50
};   // 0x58
