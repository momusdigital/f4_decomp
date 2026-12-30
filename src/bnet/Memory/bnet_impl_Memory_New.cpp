#include "f4_common.h"

extern "C" {
extern char bnet_Callback_vftable_PurchaseResult[];
extern char bnet_CallbackBind_vftable_PurchaseResult_UgcMtxPurchaseFlow[];
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
}

void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }

struct CallbackObject {
    void* vtable;
    void* callback;
    bool done;
    uint8_t unk011;
    uint8_t unk012;
    uint8_t unk013;
    uint8_t unk014;
    uint8_t unk015;
    uint8_t unk016;
    uint8_t unk017;
    void* field018;
    void* field020;
    void* field028;
    struct Sentinel { int64_t value; Sentinel() : value(-1) {} };
    Sentinel sequence;
    uint64_t unk038;
    void* field040;
    bool field048;
    uint8_t unk049;
    uint8_t unk04a;
    uint8_t unk04b;
    uint8_t unk04c;
    uint8_t unk04d;
    uint8_t unk04e;
    uint8_t unk04f;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    void* field250;
    bool field258;
    uint8_t unk259;
    uint8_t unk25a;
    uint8_t unk25b;
    uint8_t unk25c;
    uint8_t unk25d;
    uint8_t unk25e;
    uint8_t unk25f;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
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

    CallbackObject(const CallbackObject& other)
        : vtable(bnet_Callback_vftable_PurchaseResult), callback(other.callback), done(other.done),
          field018(0), field020(0), field028(0), field040(0),
          field048(0), field250(0), field258(0) {}
};

struct BoundBase : CallbackObject {
    BoundBase(const CallbackObject& other, void* vt) : CallbackObject(other)
    {
        vtable = vt;
    }
};

struct BoundCallback : BoundBase {
    void* owner;
    void* context;
    void* state;

    BoundCallback(const BoundCallback& other)
        : BoundBase(other, bnet_CallbackBind_vftable_PurchaseResult_UgcMtxPurchaseFlow), owner(other.owner), context(other.context), state(other.state) {}
};

// Copies the bound purchase callback into a freshly allocated instance.
// src: RTTI (CallbackBind<Callback<UniquePtr<PurchaseResult>>, UgcMtxPurchaseFlow> vtable)
BoundCallback* CloneBoundPurchaseCallback(const BoundCallback* source)
{
    return new BoundCallback(*source);
}