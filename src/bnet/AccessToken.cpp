// Functions of bnet/AccessToken in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>

// @f4 0x1425df500
namespace ns_bnet_AccessToken_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_AccessToken_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_AccessToken_dtor

// @f4 0x142650350
struct Codec {
    void bnet_impl_detail_FixedString_ctor_char_1100(void* source, uint32_t kind);
    Codec* bnet_AccessToken_ctor_int(void* source, uint32_t kind);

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint32_t mode;
};

// Sets the object up through the shared step, then picks its mode from the kind code: 0x4F4C gives 5, 0x4F4D gives
// 4, 0x4F4E gives 3 and anything else 0. Returns the object.
Codec* Codec::bnet_AccessToken_ctor_int(void* source, uint32_t kind)
{
    bnet_impl_detail_FixedString_ctor_char_1100(source, kind);
    switch (kind) {
    case 0x4F4C:
        mode = 5;
        break;
    case 0x4F4D:
        mode = 4;
        break;
    case 0x4F4E:
        mode = 3;
        break;
    default:
        mode = 0;
        break;
    }
    return this;
}

// @f4 0x1426503e0
namespace ns_bnet_AccessToken_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x470];
	unsigned int u470;
};

struct Object
{
	char pad00[0x470];
	unsigned int u470;
};

void bnet_impl_detail_FixedString_ctor_char_1100();

Object* bnet_AccessToken_ctor(Object* apThis, Arg1* apArg1)
{
	bnet_impl_detail_FixedString_ctor_char_1100();
	apThis->u470 = apArg1->u470;
	return apThis;
}
}   // namespace ns_bnet_AccessToken_ctor

// @f4 0x142650f20
int32_t bnet_AccessToken_GetTokenTypeFromStatusCode(uint32_t messageCode)
{
    switch (messageCode)
    {
    case 0x4f4c: return 5;
    case 0x4f4d: return 4;
    case 0x4f4e: return 3;
    default: return 0;
    }
}

// @f4 0x14267f850
bool bnet_AccessToken_IsSet(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x470) != 0x6u;
}

// @f4 0x1426bf2a0
namespace ns_bnet_AccessToken_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Object*, Object2*);
void bnet_impl_detail_FixedString_Append_1100_uint64(Object*, void*, void*);

Object* bnet_AccessToken_operator_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* __restrict rax = apArg2->m10;
    if (rax != apArg2->m0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(apArg1, apArg2);
        apArg1->m18 = apArg2->m18;
    }
    else
    {
        auto t1 = apArg2->m18;
        bnet_impl_detail_FixedString_Append_1100_uint64(apArg1, &apArg2->m20, (t1));
    }
    apArg2->m18 = 0;
    apArg2->m20 = 0;
    apArg2->m8 = (&apArg2->m0)[0];
    apArg1->m470 = apArg2->m470;
    return apArg1;
}
}   // namespace ns_bnet_AccessToken_operator_assign

// @f4 0x1426c3f00
namespace ns_bnet_AccessToken_ctor_Type {
struct Object {
    char pad00[0x470];
    uint32_t id;  // 470
};
void bnet_impl_detail_FixedString_ctor_char_1100(Object* object, void* argument);

// Initializes through bnet_impl_detail_FixedString_ctor_char_1100 and stores the id at +0x470.
Object* bnet_AccessToken_ctor_Type(Object* object, void* argument, uint32_t id)
{
    bnet_impl_detail_FixedString_ctor_char_1100(object, argument);
    object->id = id;
    return object;
}
}   // namespace ns_bnet_AccessToken_ctor_Type
