// Functions of bnet/CdpKeyResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <stdint.h>
#include <vector>

// @f4 0x14261d310
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* bnet_CdpKeyResult_GetIV(UnkObject* self) {
    return &self->unk40;
}

// @f4 0x14261d320
void* bnet_CdpKeyResult_GetKey(void* value)
{
    return value;
}

// @f4 0x14269d340
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// bnet_CdpKeyResult_dtor is the compiler's destructor for the small-value pair that bnet_Network_ThreadContainer_ctor builds on
// its stack (bnet_Network_ThreadContainer_ThreadOptions_ctor constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair();
};

SmallVecPair::~SmallVecPair()
{
}
