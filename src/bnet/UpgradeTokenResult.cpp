// Functions of bnet/UpgradeTokenResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426c4060
extern "C" void bnet_impl_detail_FixedString_ctor_char_1100(void* self, void* src);

struct Obj {
    uint8_t unk000[0x470];
    uint32_t unk470;
    uint8_t unk474[4];
    uint8_t unk478;
};

extern "C" Obj* bnet_UpgradeTokenResult_ctor(Obj* self, Obj* src, uint8_t* flag)
{
    bnet_impl_detail_FixedString_ctor_char_1100(self, src);
    self->unk470 = src->unk470;
    self->unk478 = *flag;
    return self;
}

// @f4 0x1426c4170
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_UpgradeTokenResult_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
