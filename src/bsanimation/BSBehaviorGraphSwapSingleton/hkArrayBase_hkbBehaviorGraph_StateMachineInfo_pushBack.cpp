#include "f4_common.h"

struct StateMachineInfo {
    uint64_t q[6];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct LocalHkArray {
    StateMachineInfo* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_hkbBehaviorGraph_StateMachineInfo_pushBack(void* allocator, const StateMachineInfo* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void LocalHkArray::hkArrayBase_hkbBehaviorGraph_StateMachineInfo_pushBack(void* alloc, const StateMachineInfo* t) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, 0x30);
    new (&data[size]) StateMachineInfo(*t);
    ++size;
}
