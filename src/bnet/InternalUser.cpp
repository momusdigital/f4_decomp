// Functions of bnet/InternalUser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>
#include <windows.h>
#include <assert.h>
#include <algorithm>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1425def70
namespace bnet {
template<unsigned storageBytes>
struct UserString {
    std::vector<char> overflow;
    unsigned __int64 localSize;
    char storage[storageBytes];

    UserString() : localSize(0) {
        storage[localSize] = 0;
        overflow.clear();
    }
};

struct UserAccountDetails {
    UserString<64> identity;
    UserString<32> platform;
    UserString<40> externalId;
    UserString<40> displayName;
};

struct InternalUser : std::enable_shared_from_this<InternalUser> {
    UserString<40> accountId;
    UserString<40> profileId;
    UserString<64> userName;
    UserString<1104> credentials;
    unsigned platformType;
    UserString<2000> platformTicket;
    unsigned __int64 accountHandle;
    unsigned __int64 platformHandle;
    UserAccountDetails details;
    UserString<1800> accessToken;
    std::atomic<long> state;
    unsigned __int64 sessionHandle;
    UserString<40> sessionId;
    std::chrono::system_clock::time_point updated;

    InternalUser();
};

// src: RTTI from the shared-pointer allocation that constructs InternalUser
InternalUser::InternalUser()
    : platformType(6), accountHandle(0), platformHandle(0), state(0),
      updated(std::chrono::system_clock::now()) {}
}

// @f4 0x1425df8a0
namespace ns_bnet_InternalUser_GetCdpAccessToken {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalUser_GetCdpAccessToken(Obj* self) { return (Obj*)(self + 0xea8); }
}   // namespace ns_bnet_InternalUser_GetCdpAccessToken

// @f4 0x1425df8d0
namespace ns_bnet_InternalUser_GetId {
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

    Item* bnet_InternalUser_GetId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalUser_GetId()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalUser_GetId

// @f4 0x1425df920
namespace ns_bnet_InternalUser_GetMasterAccountId {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x58];
    Item* first;
    char unknown060[0x8];
    Item* other;
    char unknown070[0x8];
    Item storage;

    Item* bnet_InternalUser_GetMasterAccountId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalUser_GetMasterAccountId()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalUser_GetMasterAccountId

// @f4 0x1425df960
namespace ns_bnet_InternalUser_GetSessionExternalAccountInfo {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalUser_GetSessionExternalAccountInfo(Obj* self) { return (Obj*)(self + 0xd78); }
}   // namespace ns_bnet_InternalUser_GetSessionExternalAccountInfo

// @f4 0x1425df980
namespace ns_bnet_InternalUser_GetSessionId {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x578];
    Item* first;
    char unknown580[0x8];
    Item* other;
    char unknown590[0x8];
    Item storage;

    Item* bnet_InternalUser_GetSessionId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalUser_GetSessionId()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalUser_GetSessionId

// @f4 0x1425df9d0
namespace ns_bnet_InternalUser_GetSessionResumeToken {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x15e0];
    Item* first;
    char unknown15e8[0x8];
    Item* other;
    char unknown15f8[0x8];
    Item storage;

    Item* bnet_InternalUser_GetSessionResumeToken();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalUser_GetSessionResumeToken()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalUser_GetSessionResumeToken

// @f4 0x1425df9f0
namespace ns_bnet_InternalUser_GetSessionToken {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalUser_GetSessionToken(Obj* self) { return (Obj*)(self + 0x578); }
}   // namespace ns_bnet_InternalUser_GetSessionToken

// @f4 0x1425dfa10
namespace ns_bnet_InternalUser_GetUsername {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0xa0];
    Item* first;
    char unknown0a8[0x8];
    Item* other;
    char unknown0b8[0x8];
    Item storage;

    Item* bnet_InternalUser_GetUsername();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalUser_GetUsername()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalUser_GetUsername

// @f4 0x1425dfa50
namespace ns_bnet_InternalUser_HasLinkedGameAccount {
struct Object
{
    bool bnet_InternalUser_HasLinkedGameAccount() const;

    uint8_t unk00[0x70];
    void* value; // 0x70
};

// Compares the field with zero.
bool Object::bnet_InternalUser_HasLinkedGameAccount() const
{
    return value != NULL;
}
}   // namespace ns_bnet_InternalUser_HasLinkedGameAccount

// @f4 0x1425dfa70
namespace ns_bnet_InternalUser_HasSessionAuthentication {
// bnet_InternalUser_HasSessionAuthentication: whether the 64-bit count at +0x590 is above zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t count;  // 590

    bool bnet_InternalUser_HasSessionAuthentication();
};

bool Object::bnet_InternalUser_HasSessionAuthentication()
{
    return count > 0;
}
}   // namespace ns_bnet_InternalUser_HasSessionAuthentication

// @f4 0x1425dfaa0
// Reasoned: atomically reads the flag (0x15d0) and returns whether it is set.
struct bnet_InternalUser_IsLoggedOut_Object
{
    bool bnet_InternalUser_IsLoggedOut();

    uint8_t       unk00[0x15d0];
    volatile long flag; // 0x15d0
};

bool bnet_InternalUser_IsLoggedOut_Object::bnet_InternalUser_IsLoggedOut()
{
    return _InterlockedOr(&flag, 0) != 0;
}

// @f4 0x1425fb4a0
namespace ns_bnet_InternalUser_SetUserJob {
struct Obj {
    char m_pad_0x0[0x15d8];
    void* m_value;
};

void bnet_InternalUser_SetUserJob(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_InternalUser_SetUserJob

// @f4 0x1425fcf80
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Stamps the object's time (+0x1628) with the current tick count.
void bnet_InternalUser_UpdateSessionSuspendPoint(char* object)
{
    *reinterpret_cast<long long*>(object + 0x1628) = _Xtime_get_ticks();
}

// @f4 0x1425fdca0
namespace ns_bnet_InternalUser_SetSessionToken_bnet_Session_Token {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x578];
    unsigned char m578; // +0x578
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

void bnet_impl_detail_FixedString_Append_2000_uint64(Object2*, void*, void*);

void bnet_InternalUser_SetSessionToken_bnet_Session_Token(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->m578;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value2 = apArg2->m0;
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value2 = &apArg2->m20;
    }
    bnet_impl_detail_FixedString_Append_2000_uint64(sub, value2, apArg2->m18);
    sub->m7f0 = apArg2->m7f0;
    sub->m7f8 = apArg2->m7f8;
}
}   // namespace ns_bnet_InternalUser_SetSessionToken_bnet_Session_Token

// @f4 0x1426bff90
namespace ns_bnet_InternalUser_GetIdRef {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* bnet_InternalUser_GetIdRef(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_bnet_InternalUser_GetIdRef

// @f4 0x1426bffd0
namespace ns_bnet_InternalUser_GetMasterAccountIdRef {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* bnet_InternalUser_GetMasterAccountIdRef(UnkObject* self) {
    return &self->unk58;
}
}   // namespace ns_bnet_InternalUser_GetMasterAccountIdRef

// @f4 0x1426c1610
namespace ns_bnet_InternalUser_SetCdpAccessToken {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xea8];
    unsigned char mea8;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Object2*, Object3*);
void bnet_impl_detail_FixedString_Append_1800_uint64(Object2*, void*, void*);

void* bnet_InternalUser_SetCdpAccessToken(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->mea8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* __restrict rax = apArg2->m10;
    void* rbx = apArg2->m0;
    if (rax != rbx)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(sub, apArg2);
        sub->m18 = apArg2->m18;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_1800_uint64(sub, &apArg2->m20, apArg2->m18);
    }
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    return apArg2->m0;
}
}   // namespace ns_bnet_InternalUser_SetCdpAccessToken

// @f4 0x1426dd0a0
namespace ns_bnet_InternalUser_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x30];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x30];
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    uint8_t padb8[0x48];
    void* m100; // +0x100
    void* m108; // +0x108
    void* m110; // +0x110
    uint8_t pad118[0x460];
    void* m578; // +0x578
    void* m580; // +0x580
    void* m588; // +0x588
    uint8_t pad590[0x7e8];
    unsigned char md78; // +0xd78
    uint8_t padd79[0x12f];
    void* mea8; // +0xea8
    void* meb0; // +0xeb0
    void* meb8; // +0xeb8
    uint8_t padec0[0x720];
    void* m15e0; // +0x15e0
    void* m15e8; // +0x15e8
    void* m15f0; // +0x15f0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern void* (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void* bnet_SessionExternalAccountInfo_dtor(void*);

void bnet_InternalUser_dtor(Object* apArg1)
{
    if (apArg1->m15e0 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->m15e0);
        apArg1->m15e0 = 0;
        apArg1->m15e8 = 0;
        apArg1->m15f0 = 0;
    }
    if (apArg1->mea8 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->mea8);
        apArg1->mea8 = 0;
        apArg1->meb0 = 0;
        apArg1->meb8 = 0;
    }
    bnet_SessionExternalAccountInfo_dtor(&apArg1->md78);
    if (apArg1->m578 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->m578);
        apArg1->m578 = 0;
        apArg1->m580 = 0;
        apArg1->m588 = 0;
    }
    if (apArg1->m100 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->m100);
        apArg1->m100 = 0;
        apArg1->m108 = 0;
        apArg1->m110 = 0;
    }
    if (apArg1->ma0 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->ma0);
        apArg1->ma0 = 0;
        apArg1->ma8 = 0;
        apArg1->mb0 = 0;
    }
    if (apArg1->m58 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->m58);
        apArg1->m58 = 0;
        apArg1->m60 = 0;
        apArg1->m68 = 0;
    }
    if (apArg1->m10 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper(apArg1->m10);
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        apArg1->m20 = 0;
    }
    if (apArg1->m8 != 0)
    {
        Object2* value9 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->mc) == 0)
        {
            value9->vf1();
        }
    }
}
}   // namespace ns_bnet_InternalUser_dtor
