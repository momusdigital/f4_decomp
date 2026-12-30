#include "f4_common.h"
#include <windows.h>

extern void* std_basic_ostringstream_vftable;
extern void* imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ;
extern void* imp_7_basic_ios_DU_char_traits_D_std_std_6B;
extern void* imp_7ios_base_std_6B;
extern void* imp_Ios_base_dtor_ios_base_std_CAXPEAV12_Z;

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_dtor(void* stream);

struct StreamObject
{
    void* vtable;
    int32_t unk08;
    int32_t unk0c;
    uint8_t unk10[0x78];
    void* streamVtable;
    uint8_t unk90[0x78];
};

void std_basic_ostringstream_vbase_destructor(StreamObject* object)
{
    void* vtable = object->vtable;
    uint8_t* base = reinterpret_cast<uint8_t*>(object) + 0x88;
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    *reinterpret_cast<void**>(base + offset - 0x88) = &std_basic_ostringstream_vftable;

    void* vtable2 = *reinterpret_cast<void**>(base - 0x88);
    int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
    *reinterpret_cast<int32_t*>(base + offset2 - 0x8c) = offset2 - 0x88;

    std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_dtor(base - 0x80);

    reinterpret_cast<void(__fastcall*)(void*)>(imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ)(base - 0x78);

    *reinterpret_cast<void**>(base) = imp_7_basic_ios_DU_char_traits_D_std_std_6B;
    *reinterpret_cast<void**>(base) = imp_7ios_base_std_6B;

    reinterpret_cast<void(__cdecl*)(void*)>(imp_Ios_base_dtor_ios_base_std_CAXPEAV12_Z)(base);
}
