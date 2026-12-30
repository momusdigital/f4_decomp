#include "f4_common.h"

struct hkFileLine {
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct LocalHkArray {
    hkFileLine* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_HavokError_hkFileLine_pushBack(void* allocator, const hkFileLine* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void LocalHkArray::hkArrayBase_HavokError_hkFileLine_pushBack(void* alloc, const hkFileLine* t) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, 0x10);
    new (&data[size]) hkFileLine(*t);
    ++size;
}
