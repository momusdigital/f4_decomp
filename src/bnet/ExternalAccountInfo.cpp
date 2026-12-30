// Functions of bnet/ExternalAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x1426c6b00
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x1f];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    unsigned char me0; // +0xe0
    uint8_t pade1[0x23];
    unsigned char m104; // +0x104
};


Object* bnet_ExternalAccountInfo_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0;
    (&apArg1->m48)[0] = apArg1->m40;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = 0;
    (&apArg1->m88)[0] = apArg1->m80;
    apArg1->mc0 = 0;
    (&apArg1->mc8)[0] = 0;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    (&apArg1->me0)[0] = 0;
    (&apArg1->mc8)[0] = apArg1->mc0;
    apArg1->m104 = 0;
    return apArg1;
}

// @f4 0x1426c6c90
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x28];
    void* unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58[0x28];
    void* unk80;
    void* unk88;
    void* unk90;
    uint8_t unk98[0x28];
    void* unk_c0;
    void* unk_c8;
    void* unk_d0;
    uint8_t unk_d8[0x2c];
    uint8_t unk104;
};

extern "C" void bnet_ExternalAccountInfo_dtor(Cls* self)
{
    if (self->unk104 != 0) {
        self->unk104 = 0;
    }
    if (self->unk_c0 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk_c0);
        self->unk_c0 = nullptr;
        self->unk_c8 = nullptr;
        self->unk_d0 = nullptr;
    }
    if (self->unk80 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk80);
        self->unk80 = nullptr;
        self->unk88 = nullptr;
        self->unk90 = nullptr;
    }
    if (self->unk40 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk40);
        self->unk40 = nullptr;
        self->unk48 = nullptr;
        self->unk50 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}
