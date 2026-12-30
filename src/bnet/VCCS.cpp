// Functions of bnet/VCCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x142622e40
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);
void operator_delete_BGSAIWorldLocation(void* object);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    const void* dispatch;
    Buffer source;
    std::aligned_storage<0xd0, 8>::type recordState;
    Buffer output;
};

BufferedRecord* bnet_VCCS_AssociatedMedia_scalar_deleting_dtor(BufferedRecord* record, unsigned flags)
{
    record->output.Release();
    record->source.Release();
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(record);
    return record;
}

// @f4 0x142622fb0
void bnet_VCCS_Price_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_VCCS_Price_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_VCCS_Price_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
