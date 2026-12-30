// DetectionCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/DetectionListener.h"

class ActorKnowledge;

class DetectionCollector : public DetectionListener
{
public:
    virtual ~DetectionCollector();
    virtual void DetectionFinished();
    virtual int DetectionUpdated(ActorKnowledge *);

    BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator> KnowledgeArray;   // 0x10
    unsigned int uiCount;   // 0x28
    unsigned int uiFlags;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Start();
    bool QFlag(int) const;
};   // 0x30
