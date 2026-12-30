// Functions of bnet/SessionValidateResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x14265f5d0
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Triple {
    uint64_t a, b, c;
    void Init() { a = 0; b = 0; c = 0; }
};
struct Holder {
    RangeBuf r0;
    char pad0[0x48 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad1[0x90 - 0x48 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad2[0xf0 - 0x90 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad3[0x150 - 0xf0 - sizeof(RangeBuf)];
    Triple t;
    char pad4[0x170 - 0x150 - sizeof(Triple)];
    RangeBuf r4;
    char pad5[0x1d0 - 0x170 - sizeof(RangeBuf)];
    RangeBuf r5;
    char pad6[0x210 - 0x1d0 - sizeof(RangeBuf)];
    RangeBuf r6;
    char pad7[0x258 - 0x210 - sizeof(RangeBuf)];
    RangeBuf r7;
};

Holder* bnet_SessionValidateResult_ctor(Holder* self) {
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->t.Init();
    self->r4.Init();
    self->r5.Init();
    self->r6.Init();
    self->r7.Init();
    return self;
}

// @f4 0x14265f880
struct SessionExternalAccountInfo; // src: PDB 1.10.155

struct SessionValidateResult // src: PDB 1.10.155
{
    SessionExternalAccountInfo* m_userId_m_dynamicBuffer__Myfirst;
    char pad_8[0x40];
    SessionExternalAccountInfo* m_masterAccountId_m_dynamicBuffer__Myfirst;
    char pad_50[0x40];
    SessionExternalAccountInfo* m_username_m_dynamicBuffer__Myfirst;
    char pad_98[0x58];
    SessionExternalAccountInfo* m_clientId_m_dynamicBuffer__Myfirst;
    char pad_f8[0x78];
};

void __fastcall bnet_SessionExternalAccountInfo_dtor(SessionExternalAccountInfo* self); // src: PDB 1.10.155
extern "C" unsigned __int64 bnet_impl_detail_ToValue_ctor_helper;

void __fastcall bnet_SessionValidateResult_dtor(SessionValidateResult* self) // src: PDB 1.10.155
{
    bnet_SessionExternalAccountInfo_dtor((SessionExternalAccountInfo*)((char*)self + 0x170));

    if (self->m_clientId_m_dynamicBuffer__Myfirst != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->m_clientId_m_dynamicBuffer__Myfirst);
        self->m_clientId_m_dynamicBuffer__Myfirst = nullptr;
        *((unsigned __int64*)((char*)&self->m_clientId_m_dynamicBuffer__Myfirst + 8)) = 0;
        *((unsigned __int64*)((char*)&self->m_clientId_m_dynamicBuffer__Myfirst + 16)) = 0;
    }
    if (self->m_username_m_dynamicBuffer__Myfirst != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->m_username_m_dynamicBuffer__Myfirst);
        self->m_username_m_dynamicBuffer__Myfirst = nullptr;
        *((unsigned __int64*)((char*)&self->m_username_m_dynamicBuffer__Myfirst + 8)) = 0;
        *((unsigned __int64*)((char*)&self->m_username_m_dynamicBuffer__Myfirst + 16)) = 0;
    }
    if (self->m_masterAccountId_m_dynamicBuffer__Myfirst != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->m_masterAccountId_m_dynamicBuffer__Myfirst);
        self->m_masterAccountId_m_dynamicBuffer__Myfirst = nullptr;
        *((unsigned __int64*)((char*)&self->m_masterAccountId_m_dynamicBuffer__Myfirst + 8)) = 0;
        *((unsigned __int64*)((char*)&self->m_masterAccountId_m_dynamicBuffer__Myfirst + 16)) = 0;
    }
    if (self->m_userId_m_dynamicBuffer__Myfirst != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->m_userId_m_dynamicBuffer__Myfirst);
        self->m_userId_m_dynamicBuffer__Myfirst = nullptr;
        *((unsigned __int64*)((char*)&self->m_userId_m_dynamicBuffer__Myfirst + 8)) = 0;
        *((unsigned __int64*)((char*)&self->m_userId_m_dynamicBuffer__Myfirst + 16)) = 0;
    }
}
