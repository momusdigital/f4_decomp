// Functions of bnet/CdpChunk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmemory>
#include <vector>
#include <intrin.h>

// @f4 0x14261d5c0
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x10];
    Item* first;
    char unknown018[0x8];
    Item* other;
    char unknown028[0x8];
    Item storage;

    Item* bnet_CdpChunk_GetSha();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_CdpChunk_GetSha()
{
    return other != first ? first : &storage;
}

// @f4 0x14261d5d0
namespace ns_bnet_CdpChunk_GetSize {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_CdpChunk_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_CdpChunk_GetSize

// @f4 0x14269a710
struct Source {
    void* a;         // 00
    void* b;         // 08
    char rest[1];    // 10
};
void bnet_impl_detail_FixedString_ctor_char_64(void* rest, const void* other);

// Copies the two pointers, then the rest through bnet_impl_detail_FixedString_ctor_char_64.
Source* bnet_CdpChunk_ctor(Source* to, const Source* from)
{
    to->a = from->a;
    to->b = from->b;
    bnet_impl_detail_FixedString_ctor_char_64(to->rest, from->rest);
    return to;
}

// @f4 0x14269ab10
namespace ns_bnet_CdpChunk_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* block;  // 10
    void* end;    // 18
    void* limit;  // 20
};

// Frees the block through the function at 0x1465a34c0 and clears the three pointers.
void bnet_CdpChunk_dtor(Object* object)
{
    if (object->block) {
        bnet_impl_detail_ToValue_ctor_helper(object->block);
        object->block = 0;
        object->end = 0;
        object->limit = 0;
    }
}
}   // namespace ns_bnet_CdpChunk_dtor

// @f4 0x14269ac70
struct Data
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    Data data;
};

extern "C" void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Data* destination, Data* source);
extern "C" void bnet_impl_detail_FixedString_Append_64_uint64(Data* destination, uint8_t* source, uint64_t length);

static inline void resetData(Data* data)
{
    data->unk18 = 0;
    (&data->unk20)[0] = 0;
    data->unk08 = data->unk00;
}

Holder* bnet_CdpChunk_operator_assign(Holder* destination, Holder* source)
{
    Data* sourceData = &source->data;

    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;

    Data* destinationData = &destination->data;
    resetData(destinationData);

    if ((sourceData->unk10 - sourceData->unk00) != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(destinationData, sourceData);
        destinationData->unk18 = sourceData->unk18;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_64_uint64(destinationData, &sourceData->unk20, sourceData->unk18);
    }

    resetData(sourceData);

    return destination;
}
