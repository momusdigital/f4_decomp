// Functions of shared/events/BGSStoryEventManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x1407ecfb0  shared/events/BGSStoryEventManager.cpp:80
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the event map.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BGSStoryEventManager;
// The one story event manager.  src: reasoned (.data)
extern BGSStoryEventManager* BGSStoryEventManager_pInstance;

// Keeps the story events and who listens to them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSStoryEventManager {
public:
    BGSStoryEventManager();

    BSTArray events;
    BSTHashMap<&BSTScatterTableKernel_deadbeef> eventIndex;
    BSTArray registered;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSStoryEventManager::BGSStoryEventManager()
{
    BGSStoryEventManager_pInstance = this;
}

// @f4 0x1407edfa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BGSRegisteredStoryEvent;  // BGSRegisteredStoryEvent

// BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>
struct BGSRegisteredStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRegisteredStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSRegisteredStoryEvent) */);
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407edfe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_AddUninitialized
