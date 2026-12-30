// Functions of bnet/ConversionUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x14267fb40
uint64_t base64_decode_bhvr(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t bnet_ConversionUtil_Base64DecodedSize(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = base64_decode_bhvr(arg1, 0, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}

// @f4 0x14267fcb0
extern "C" void *base64_decode_bhvr(void *a1, void *p, void *a2, unsigned int *out);
extern "C" void bnet_impl_FixedVector_resize_uchar_1000(void *a3, void *r);

// src: reasoned name - resolves a position via the helper, then reports whether the second lookup found a slot.
bool LookupFoundSlot(void *a1, void *a2, void *a3)
{
    unsigned int local58 = 0;
    void *r = base64_decode_bhvr(a1, 0, a2, &local58);
    bnet_impl_FixedVector_resize_uchar_1000(a3, r);

    void *p = *(void **)a3;
    unsigned int local50 = 0;
    if (p == *(void **)((char *)a3 + 8))
        p = (char *)a3 + 0x20;

    base64_decode_bhvr(a1, p, a2, &local50);
    return local50 != 0;
}

// @f4 0x14267fd20
extern "C" void bnet_impl_detail_FixedString_resize_char_1500(void* obj, size_t count);
extern "C" bool base64_encode_bhvr(void* obj, void* data, size_t size, size_t flags);

struct BufferBlock
{
    void* data;
    void* pad08;
    void* end;
    void* pad18;
    void* inlineData;
};

bool bnet_ConversionUtil_EncodeToBase64(void* obj, size_t size, BufferBlock* block)
{
    size_t value = size;
    size_t quotient = value / 3;
    size_t remainder = value - quotient * 3;
    size_t adjust = remainder == 0 ? 0 : 3 - remainder;
    size_t padded = value + adjust;
    bnet_impl_detail_FixedString_resize_char_1500(block, padded / 3 * 4);
    void* data = block->data;
    void* target = block->end == data ? (void*)((uint8_t*)block + 0x20) : data;
    base64_encode_bhvr(obj, target, size, 0);
    return true;
}

// @f4 0x14267feb0
extern void (*imp_atoi)(void);

void bnet_ConversionUtil_ToInt(void)
{
    imp_atoi();
    return;
}

// @f4 0x14267fec0
// src: reasoned tail-call wrapper for _wtoi
int __cdecl WtoiThunk(const wchar_t* str)
{
    return _wtoi(str);
}

// @f4 0x14267fed0
extern const char str_Iu[];

uint64_t bnet_ConversionUtil_ToSizeType_char(const char* source)
{
    uint64_t value;
    sscanf_s(source, str_Iu, &value);
    return value;
}

// @f4 0x14267fef0
extern const wchar_t str_Iu_2[];

// Reasoned: parses a 64-bit value from the text.
uint64_t bnet_ConversionUtil_ToSizeType_wchar_t(const wchar_t* text)
{
    uint64_t value;
    swscanf_s(text, str_Iu_2, &value);
    return value;
}
