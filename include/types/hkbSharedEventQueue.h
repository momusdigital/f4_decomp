// hkbSharedEventQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkCriticalSection.h"

class hkbCharacter;
class hkbEvent;
class hkbSharedEventQueue
{
public:
    __declspec(align(8)) uint8_t m_queue[0x10];   // hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator>, 0x0
    hkCriticalSection m_criticalSection;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void enqueue(hkbEvent, hkbCharacter *);
};   // 0x38
