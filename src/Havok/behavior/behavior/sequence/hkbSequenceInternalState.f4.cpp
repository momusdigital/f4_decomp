// Functions of Havok/behavior/behavior/sequence/hkbSequenceInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141a7aa50
// src: PC_PDB_2019 0x141a7aa50

// The allocator exposes a table of functions; the fifth entry frees a block.
struct AllocFunctions {
    void* reserved[4];
    void (*deallocate)(void* allocator, void* block, uint32_t bytes);
};
struct Alloc {
    const AllocFunctions* functions;
};
extern Alloc hkContainerHeapAllocator_s_alloc;

// A fixed-size element array: data pointer, element count, capacity/flags.
struct hkArray {
    void* data;
    int size;
    int capacity;

    void release() {
        size = 0;
        if (capacity >= 0) {
            hkContainerHeapAllocator_s_alloc.functions->deallocate(&hkContainerHeapAllocator_s_alloc, data,
                                                 static_cast<uint32_t>((capacity & 0x3fffffff) * 4));
        }
        data = nullptr;
        capacity = static_cast<int>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    char reserved[8];
};

class __declspec(novtable) hkbSequenceInternalState : public hkBaseObject {
public:
    hkArray m_nextSampleEvents;
    hkArray m_nextSampleReals;
    hkArray m_nextSampleBools;
    hkArray m_nextSampleInts;
    float m_time;
    int m_isEnabled;

    virtual ~hkbSequenceInternalState();
};

hkbSequenceInternalState::~hkbSequenceInternalState() {
    m_nextSampleInts.release();
    m_nextSampleBools.release();
    m_nextSampleReals.release();
    m_nextSampleEvents.release();
}
