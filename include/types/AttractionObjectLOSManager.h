// AttractionObjectLOSManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"

class Actor;
class TESObjectREFR;

class AttractionObjectLOSManager : public BSTSingletonSDM<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void Clear();
    bool CalculateAttractionObjectLOS(Actor *, TESObjectREFR *, float);
    void ProcessAttractionObjectLOSQueue();

    __declspec(align(8)) uint8_t CachedAttractionObjectLOSMap[0x30];   // BSTHashMap<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTDefaultScat, 0x8
    __declspec(align(8)) uint8_t QueuedCachedAttractionObjectLOSArray[0x18];   // BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>, 0x38
    BSSpinLock AttractionObjectLOSQueueLock;   // 0x50
};   // 0x58
