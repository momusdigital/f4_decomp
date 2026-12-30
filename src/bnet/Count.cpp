// Functions of bnet/Count in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>

// @f4 0x1426257b0
struct TextStorage
{
    void* buffer;
    void* cursor;
    void* capacityEnd;
    size_t length;
    char inlineText[0x40];
};

struct TextRecord : TextStorage
{
    uint32_t format;

    TextRecord* bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor(TextRecord& source);
};

TextStorage* bnet_impl_detail_FixedString_ctor_char_64(TextStorage* destination, TextStorage& source);

TextRecord* TextRecord::bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor(TextRecord& source)
{
    bnet_impl_detail_FixedString_ctor_char_64(this, source);
    format = source.format;
    return this;
}

// @f4 0x142625b60
namespace ns_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426267c0
namespace ns_bnet_Count_SetCount {
struct Object
{
    uint8_t unk00[0x60];
    uint32_t value; // 0x60
};

// Sets the 32-bit field at offset 0x60.
void bnet_Count_SetCount(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_bnet_Count_SetCount
