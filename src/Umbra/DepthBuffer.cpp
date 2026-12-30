// Functions of Umbra/DepthBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>

// @f4 0x1428fe4d0
namespace ns_Umbra_DepthBuffer_ctor {
// src: reasoned names (neither class is named by RTTI or strings). WriteBackListOwner is the
// constructor counterpart to LocalWriteBackListOwner (destructor at 0x1428fea30) in the Umbra region:
// it initializes the owner pointer, count, load factor, and two 0x18-byte write-back entries at +0x18
// (element constructor 0x1428fe4b0, element destructor 0x1428fea10), then clears the first entry's link.

namespace Umbra_DepthBuffer_CachedBlockRow_ctor {
struct Base
{
    void* unk00;          // +0x00
    void* entry;          // +0x08: target record whose dword at +0x04 is restored on destruction
    uint32_t savedValue;  // +0x10
    uint32_t unk14;       // +0x14
    Base();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_ctor

namespace Umbra_DepthBuffer_CachedBlockRow_dtor {
struct Entry : public Umbra_DepthBuffer_CachedBlockRow_ctor::Base
{
    using Umbra_DepthBuffer_CachedBlockRow_ctor::Base::Base;
    ~Entry();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_dtor

typedef Umbra_DepthBuffer_CachedBlockRow_dtor::Entry WriteBackEntry;
typedef void (*WriteBackEntryOp)(WriteBackEntry*);
extern void Umbra_DepthBuffer_CachedBlockRow_dtor_address(WriteBackEntry*);

struct WriteBackListOwner
{
    void* owner;                        // +0x00
    uint64_t count;                     // +0x08
    float loadFactor;                   // +0x10
    WriteBackEntry entries[2];  // +0x18

    WriteBackListOwner(void* initialOwner);
    inline void ClearPendingEntry(WriteBackEntry* entry);
};

// Q14: ClearPendingEntry is defined inline below the constructor so the front-end lays out the exception
// frame and unwind state for `entries` before the optimizer inlines and folds away the null branch,
// matching the original's EH state store, post-call nop, and omitted `this` home store.
WriteBackListOwner::WriteBackListOwner(void* initialOwner)
    : owner(initialOwner)
    , count(0)
    , loadFactor(1.0f)
{
    entries[0].unk00 = 0;
    ClearPendingEntry(0);
}

inline void WriteBackListOwner::ClearPendingEntry(WriteBackEntry* entry)
{
    if (entry)
        Umbra_DepthBuffer_CachedBlockRow_dtor_address(entry);
}
}   // namespace ns_Umbra_DepthBuffer_ctor

// @f4 0x1428fea30
// src: reasoned names: neither class is named by RTTI or by a string, so both are stand-ins. The owner holds a
// two-entry array (0x18 bytes each) whose element destructor at 0x1428fea10 undoes a registered write-back. That
// destructor has no name of its own, so its stand-in type carries the function's placeholder name: the eh vector
// destructor iterator is handed the element's destructor and so binds to that address.
struct WriteBack_Umbra_DepthBuffer_CachedBlockRow_dtor
{
    void* unk00;                 // +0x00
    void* entry;                 // +0x08: the record whose value at +0x04 is restored
    uint32_t savedValue;         // +0x10
    uint32_t unk14;
    ~WriteBack_Umbra_DepthBuffer_CachedBlockRow_dtor();  // 0x1428fea10: if (entry) entry->[0x04] = savedValue
};

// A list entry taken out and held for the scope: destroyed when the scope ends, if one was taken.
struct HeldEntry
{
    WriteBack_Umbra_DepthBuffer_CachedBlockRow_dtor* entry;
    inline ~HeldEntry();
};

// Owner of the two-entry write-back list.
struct LocalWriteBackListOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    WriteBack_Umbra_DepthBuffer_CachedBlockRow_dtor entries[2];   // +0x18
    ~LocalWriteBackListOwner();
};

// Destroys the list through the eh vector destructor iterator (two elements of 0x18 bytes).
// Q14: the scope object is what leaves the compiled destructor its exception frame (the state variable and an
// unwind entry for the list) while no other code remains: the scope object's destructor is defined below, so the
// frame is laid out first and its call then folds away, as in the original.
LocalWriteBackListOwner::~LocalWriteBackListOwner()
{
    HeldEntry held;
    held.entry = 0;
}

HeldEntry::~HeldEntry()
{
    if (entry)
        entry->~WriteBack_Umbra_DepthBuffer_CachedBlockRow_dtor();
}

// @f4 0x142906cd0
extern "C" void* memset_2(void* dest, int value, size_t count);

struct Umbra_DepthBuffer_clear_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    uint32_t unk10;
};

extern "C" void Umbra_DepthBuffer_clear(Umbra_DepthBuffer_clear_Struct* self)
{
    uint8_t* begin = self->unk08;
    uint8_t* end = begin + 0x4000;
    if (begin < end) {
        size_t count = ((static_cast<uint64_t>(end - begin) - 1) & 0xFFFFFFFFFFFFFC00ULL) + 0x400;
        memset_2(begin, 0, count);
    }
    self->unk10 = 0;
}
