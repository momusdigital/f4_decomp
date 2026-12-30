// Functions of Umbra/FloatList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>
#include <math.h>
#include <xmmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428aecc0
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t Umbra_FloatList_getSize(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)(((uint8_t*)q) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}

// @f4 0x1428b8330
namespace ns_Umbra_FloatList_setCapacity {
// Umbra_FloatList_setCapacity: rewrites the trailing pair of an 8-aligned record inside a raw block.
struct Pair {
    Pair(int first, int second) : first(first), second(second) {}
    Pair(const Pair& o) : first(o.first), second(o.second) {}
    int first;
    int second;
};

struct Record {
    Record(void* head, const Pair& limits) : head(head), limits(limits) {}
    void* head;                 // 0x00
    Pair limits;      // 0x08
};

void Umbra_FloatList_setCapacity(void* block, int value)
{
    Record* record;
    if (!block) {
        record = 0;
    } else {
        record = (Record*)(((uintptr_t)block + 7) & ~(uintptr_t)7);
    }
    const int* smaller = &record->limits.first;
    if (record->limits.second <= record->limits.first) {
        smaller = &record->limits.second;
    }
    *record = Record(record->head, Pair(value, *smaller));
}
}   // namespace ns_Umbra_FloatList_setCapacity

// @f4 0x1428b87a0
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
void Umbra_FloatList_setPtr(void* mem, void* data)
{
    Entry* entry = mem == 0 ? 0 : (Entry*)(((unsigned __int64)mem + 7) & ~(unsigned __int64)7);
    const int* upper = (entry->range.hi <= entry->range.lo) ? &entry->range.hi : &entry->range.lo;
    Entry updated;
    updated.data = data;
    updated.range.lo = entry->range.lo;
    updated.range.hi = *upper;
    *entry = updated;
}

// @f4 0x1428b8870
namespace ns_Umbra_FloatList_setSize {
struct Record {
    uint64_t key;
    uint32_t a;
    uint32_t b;
};

// Sets field b of the record stored (8-aligned) in the buffer.
void Umbra_FloatList_setSize(char* buffer, uint32_t b)
{
    Record* record;
    if (!buffer) {
        record = 0;
    } else {
        record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Record value = { record->key, record->a, b };
    *record = value;
}
}   // namespace ns_Umbra_FloatList_setSize
