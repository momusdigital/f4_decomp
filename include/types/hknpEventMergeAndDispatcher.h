// hknpEventMergeAndDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpEventDispatcher.h"

class hkCommand;

class hknpEventMergeAndDispatcher : public hknpEventDispatcher
{
public:
    virtual ~hknpEventMergeAndDispatcher();
    virtual void exec(const hkCommand &);
    virtual void flushRemainingEvents();

    __declspec(align(8)) uint8_t m_triggerEvents[0x10];   // hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>, 0x58
};   // 0x68
