// Functions of Umbra/IndexList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a7b40
namespace ns_Umbra_IndexList_ctor_int {
struct Record {
    void* pointer;
    uint32_t a;
    uint32_t b;
};

// Constructs a record in the storage (aligned to 8 bytes) when there is storage.
char* Umbra_IndexList_ctor_int(char* storage, void* pointer, uint32_t a, uint32_t b)
{
    if (storage) {
        Record* record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->pointer = pointer;
            record->a = a;
            record->b = b;
        }
    }
    return storage;
}
}   // namespace ns_Umbra_IndexList_ctor_int

// @f4 0x1428a7b60
namespace ns_Umbra_IndexList_ctor {
struct Record {
    void* first;
    void* second;
};

// Constructs an empty record in the storage (aligned to 8 bytes) when there is storage.
char* Umbra_IndexList_ctor(char* storage)
{
    if (storage) {
        Record* record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->first = 0;
            record->second = 0;
        }
    }
    return storage;
}
}   // namespace ns_Umbra_IndexList_ctor

// @f4 0x1428a9020
struct Value {
    uint64_t a;
    uint64_t b;
};

// Copies the 16-byte value stored (8-aligned) in source to the one in destination.
char* Umbra_IndexList_operator_assign(char* destination, char* source)
{
    Value* from;
    if (!source) {
        from = 0;
    } else {
        from = reinterpret_cast<Value*>((reinterpret_cast<uintptr_t>(source) + 7) & ~static_cast<uintptr_t>(7));
    }
    Value* to = destination ? reinterpret_cast<Value*>((reinterpret_cast<uintptr_t>(destination) + 7) & ~static_cast<uintptr_t>(7)) : 0;
    to->a = from->a;
    to->b = from->b;
    return destination;
}

// @f4 0x1428aeb10
// Reads the 8-byte value at the pointer rounded up to 8 bytes.
void* Umbra_IndexList_getPtr(char* pointer)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    return *slot;
}

// @f4 0x1428aed00
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t Umbra_IndexList_getSize(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)((((uint8_t*)q)) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}

// @f4 0x1428b8380
namespace ns_Umbra_IndexList_setCapacity {
struct Record {
    uint64_t key;
    uint32_t a;
    uint32_t b;
};

// Sets field a of the record stored (8-aligned) in the buffer.
void Umbra_IndexList_setCapacity(char* buffer, uint32_t a)
{
    Record* record;
    if (!buffer) {
        record = 0;
    } else {
        record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Record value = { record->key, a, record->b };
    *record = value;
}
}   // namespace ns_Umbra_IndexList_setCapacity

// @f4 0x1428b87f0
struct Range
{
    int lo;
    int hi;
};

struct Entry
{
    void* data;
    Range range;
};

// Rebuilds the entry stored at the next 8-byte boundary of mem: it takes the new data pointer, keeps the
// lower bound and clamps the upper bound so it never exceeds the lower one.
void Umbra_IndexList_setPtr(void* mem, void* data)
{
    Entry* entry = mem == 0 ? 0 : (Entry*)(((unsigned __int64)mem + 7) & ~(unsigned __int64)7);
    const int* upper = (entry->range.hi <= entry->range.lo) ? &entry->range.hi : &entry->range.lo;
    Entry updated;
    updated.data = data;
    updated.range.lo = entry->range.lo;
    updated.range.hi = *upper;
    *entry = updated;
}

// @f4 0x1428b88b0
struct PackedData {
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

void Umbra_IndexList_setSize(void* a1, uint32_t a2) {
    uintptr_t raw = (uintptr_t)a1;
    PackedData* p = !raw
        ? (PackedData*)0
        : (PackedData*)((raw + 7) & ~(uintptr_t)7);
    PackedData d;
    d.first = p->first;
    d.second = p->second;
    d.third = a2;
    memcpy(p, &d, sizeof(PackedData));
}
