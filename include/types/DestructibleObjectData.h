// DestructibleObjectData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"

class DestructibleObjectStage;

class DestructibleObjectData
{
public:
    unsigned int iHealth;   // 0x0
    unsigned char cNumStages;   // 0x4
    unsigned char cFlags;   // 0x5
    DestructibleObjectStage **pStagesArray;   // 0x8
    void *pDamageTypesA;   // BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator> *, 0x10
    int iReplacementModelRefCount;   // 0x18
    NiPointer<QueuedFile> spPreloadedReplacementModels;   // 0x20
};   // 0x28
