// src/f4staging/f4blk_140e70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140e79140
namespace f4m_140e79140 {
uint64_t FUN_140e839e0();
uint64_t FUN_141b111f0(uint64_t);

void FUN_140e79140()
{
    const uint64_t callResult1 = FUN_140e839e0();
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1);
    if (value2 == 0) {
        return;
    }
    FUN_141b111f0(callResult1);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x10) = 0;
    return;
}
}   // namespace f4m_140e79140

// @f4 0x140e79180
namespace f4m_140e79180 {
void FUN_140e839e0();

void FUN_140e79180(void)
{
    FUN_140e839e0();
    return;
}
}   // namespace f4m_140e79180

// @f4 0x140e79190
namespace f4m_140e79190 {
uint64_t FUN_140e8d8b0(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface140e79190_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_140e79190(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult231 = FUN_140e8d8b0(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    const uint64_t value281 = outputValue1;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg3);
        *reinterpret_cast<uint64_t*>(value281 + 0x70) = value371;
    }
    if (!(value281 == 0)) {
        const uint32_t atomicValue491 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value281 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue491 != 0)) {
            const uint64_t value551 = outputValue1;
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface140e79190_3f*>(value551)->Invoke();
        }
    }
}
}   // namespace f4m_140e79190

// @f4 0x140e791e0
namespace f4m_140e791e0 {
// src: PC_PDB_2019 0x140e791e0
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct EquippedWeaponData
{
    virtual void Slot0();
    virtual void Release();
    int32_t refCount;
    uint8_t pad_0C[4];
    uint8_t pad_10[0x60];
    BSSoundHandle soundHandle;
};

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const;
};


extern bool FUN_140e8d8b0(const AIProcess* self, BGSEquipIndex aEquipIndex, EquippedWeaponData** ppData);
void AIProcess::GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const
{
    struct { EquippedWeaponData* p; uint64_t pad; } holder;
    holder.p = NULL;
    if (FUN_140e8d8b0(this, aEquipIndex, &holder.p))
    {
        arhResult = holder.p->soundHandle;
    }
    else
    {
        arhResult.iSoundID = 0xffffffff;
        arhResult.bAssumeSuccess = false;
        arhResult.eState = 0;
    }
    if (holder.p && _InterlockedDecrement((long*)&holder.p->refCount) == 0)
    {
        holder.p->Release();
    }
}
}   // namespace f4m_140e791e0

// @f4 0x140e79240
namespace f4m_140e79240 {
uint64_t FUN_140e8d8b0(uint64_t, uint32_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140e79240_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140e6f2c0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140e79240(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult381 = FUN_140e8d8b0(arg1, static_cast<uint32_t>(arg4), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value431 = outputValue1;
    if (static_cast<uint8_t>(callResult381) == 0) {
        if (value431 == 0) {
            return callResult381;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult381;
            } else {
                const uint64_t value771 = outputValue1;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<DispatchInterface140e79240_55*>(value771)->Invoke();
                return callResult851;
            }
        }
    } else {
        const uint64_t callResult611 = FUN_140e6f2c0(value431, arg2, arg3);
        if (value431 == 0) {
            return callResult611;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult611;
            } else {
                const uint64_t value771 = outputValue1;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<DispatchInterface140e79240_55*>(value771)->Invoke();
                return callResult851;
            }
        }
    }
}
}   // namespace f4m_140e79240

// @f4 0x140e792b0
namespace f4m_140e792b0 {
// src: PC_PDB_2019 0x140e792b0 AIProcess::PlayFireSounds
class Actor;
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    volatile long refCount;
};
class BGSEquipIndex { public: uint32_t index; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) throw();
    ~BGSObjectInstance() throw() { TBO_InstanceData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) delete d; } }
    TESForm* form;
    TBO_InstanceData* data;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0, 0) {}
};
class EquippedWeaponData {
public:
    virtual void Unknown0();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& aObject) throw();
};
class EquippedWeapon : public BGSObjectInstanceT<TESObjectWEAP> {
public:
    EquippedWeapon() throw() : a(0), idx(0xFFFFFFFF), data(0) {}
    ~EquippedWeapon() throw() { EquippedWeaponData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) d->DeleteThis(); } }
    void* a;
    uint32_t idx;
    EquippedWeaponData* data;
};
class AIProcess {
public:
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw();
    void PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw();
};
void AIProcess::PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw()
{
    EquippedWeapon weapon;
    if (GetEquippedWeapon(aEquipIndex, weapon) && weapon.data) {
        weapon.data->PlayFireSounds(arFiringActor, weapon);
    }
}
}   // namespace f4m_140e792b0

// @f4 0x140e79360
namespace f4m_140e79360 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A7(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1191]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e79360

// @f4 0x140e79380
namespace f4m_140e79380 {
// The part's byte setting at +0x4a7.  src: reasoned name
struct Part {
    char unknown000[0x4a7];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79380(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e79380(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e79380

// @f4 0x140e793a0
namespace f4m_140e793a0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1192]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e793a0

// @f4 0x140e793c0
namespace f4m_140e793c0 {
// The part's byte setting at +0x4a8.  src: reasoned name
struct Part {
    char unknown000[0x4a8];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e793c0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e793c0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e793c0

// @f4 0x140e793e0
namespace f4m_140e793e0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AD(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1197]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e793e0

// @f4 0x140e79400
namespace f4m_140e79400 {
// The part's byte setting at +0x4ad.  src: reasoned name
struct Part {
    char unknown000[0x4ad];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79400(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e79400(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e79400

// @f4 0x140e79420
namespace f4m_140e79420 {
// The part's setting at +0x3c8.  src: reasoned name
struct Part {
    char unknown000[0x3c8];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79420(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e79420(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e79420

// @f4 0x140e79440
namespace f4m_140e79440 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset434(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[269];
    }
    return 0.0f;
}
}   // namespace f4m_140e79440

// @f4 0x140e79460
namespace f4m_140e79460 {
// FUN_140e79460: sets the float at +0x434 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e79460 {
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
    uint32_t unk430;  // 430
    float    value;  // 434
};

struct Object_140e79460 {
    uint64_t unk00;  // 00
    Inner_140e79460* inner;  // 08

    void FUN_140e79460(float a_value);
};

void Object_140e79460::FUN_140e79460(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e79460

// @f4 0x140e79480
namespace f4m_140e79480 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset430(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[268];
    }
    return 0.0f;
}
}   // namespace f4m_140e79480

// @f4 0x140e794a0
namespace f4m_140e794a0 {
// FUN_140e794a0: sets the float at +0x430 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e794a0 {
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
    float    value;  // 430
};

struct Object_140e794a0 {
    uint64_t unk00;  // 00
    Inner_140e794a0* inner;  // 08

    void FUN_140e794a0(float a_value);
};

void Object_140e794a0::FUN_140e794a0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e794a0

// @f4 0x140e794c0
namespace f4m_140e794c0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset438(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[270];
    }
    return 0.0f;
}
}   // namespace f4m_140e794c0

// @f4 0x140e794e0
namespace f4m_140e794e0 {
// FUN_140e794e0: sets the float at +0x438 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e794e0 {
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
    float    value;  // 438
};

struct Object_140e794e0 {
    uint64_t unk00;  // 00
    Inner_140e794e0* inner;  // 08

    void FUN_140e794e0(float a_value);
};

void Object_140e794e0::FUN_140e794e0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e794e0

// @f4 0x140e79500
namespace f4m_140e79500 {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleLowProcessData {
public:
    uint8_t pad000[0xF4];
    BSPointerHandle<Actor> bleedoutAttacker;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetBleedoutAttacker(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x8];
    MiddleLowProcessData* middleLow;
};

// Stores the handle when the process has its middleLow part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetBleedoutAttacker(BSPointerHandle<Actor> handle)
{
    if (middleLow) {
        middleLow->bleedoutAttacker = handle;
    }
}
}   // namespace f4m_140e79500

// @f4 0x140e79520
namespace f4m_140e79520 {
// name: ref handle with null-handle default

extern uint32_t DAT_1438cce04;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when absent)
uint32_t* AIProcess_GetMiddleHighRefHandle_140e79520(void* self, uint32_t* out)
{
    void* member = *(void**)((char*)self + 8);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)((char*)member + 0xf4);
    } else {
        value = &DAT_1438cce04;
    }
    *out = *value;
    return out;
}
}   // namespace f4m_140e79520

// @f4 0x140e79550
namespace f4m_140e79550 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AE(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1198]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e79550

// @f4 0x140e79570
namespace f4m_140e79570 {
// The part's byte setting at +0x4ae.  src: reasoned name
struct Part {
    char unknown000[0x4ae];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79570(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e79570(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e79570

// @f4 0x140e79590
namespace f4m_140e79590 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B3(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1203]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e79590

// @f4 0x140e795b0
namespace f4m_140e795b0 {
// The part's byte setting at +0x4b3.  src: reasoned name
struct Part {
    char unknown000[0x4b3];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e795b0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e795b0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e795b0

// @f4 0x140e795d0
namespace f4m_140e795d0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B4(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1204]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e795d0

// @f4 0x140e795f0
namespace f4m_140e795f0 {
// The part's byte setting at +0x4b4.  src: reasoned name
struct Part {
    char unknown000[0x4b4];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e795f0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e795f0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e795f0

// @f4 0x140e79610
namespace f4m_140e79610 {
// The part's setting at +0xf8.  src: reasoned name
struct Part {
    char unknown000[0xf8];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79610(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e79610(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e79610

// @f4 0x140e79630
namespace f4m_140e79630 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e79630(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0xf8) : 0; }
}   // namespace f4m_140e79630

// @f4 0x140e79650
namespace f4m_140e79650 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x43c.  src: reasoned name
struct Part {
    char unknown000[0x43c];
    float value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    float FUN_140e79650() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e79650() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140e79650

// @f4 0x140e79680
namespace f4m_140e79680 {
// FUN_140e79680: sets the float at +0x43C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e79680 {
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
    uint32_t unk438;  // 438
    float    value;  // 43C
};

struct Object_140e79680 {
    uint64_t unk00;  // 00
    Inner_140e79680* inner;  // 08

    void FUN_140e79680(float a_value);
};

void Object_140e79680::FUN_140e79680(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e79680

// @f4 0x140e796a0
namespace f4m_140e796a0 {
struct TargetStruct
{
    uint8_t unk00[0x480];
    void* unk480;
};

struct BaseStruct
{
    uint8_t unk00[0x8];
    TargetStruct* unk08;
};

extern "C" void* FUN_140e796a0(BaseStruct* self)
{
    TargetStruct* target = self->unk08;

    if (target != nullptr)
    {
        return target->unk480;
    }
    else
    {
        return (void*)-1;
    }
}
}   // namespace f4m_140e796a0

// @f4 0x140e796c0
namespace f4m_140e796c0 {
// The part's setting at +0x480.  src: reasoned name
struct Part {
    char unknown000[0x480];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e796c0(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e796c0(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e796c0

// @f4 0x140e796e0
namespace f4m_140e796e0 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
extern "C" void FUN_140db5f60(void* self, int a);

struct Cls_140e796e0 {
    uint8_t unk00[8];
    void* unk08;
};

struct Cls_140e796e0_ctx {
    uint8_t unk00[0x480];
    unsigned long long unk480;
};

extern "C" void FUN_140e796e0(Cls_140e796e0* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    unsigned long long now = GetTickCount64();
    void* r8 = self->unk08;
    unsigned long long limit;
    if (r8 != nullptr) {
        limit = reinterpret_cast<Cls_140e796e0_ctx*>(r8)->unk480;
    } else {
        limit = 0xFFFFFFFFFFFFFFFFULL;
    }
    if (now >= limit) {
        FUN_140db5f60(arg, 0);
        void* rcx = self->unk08;
        if (rcx != nullptr) {
            reinterpret_cast<Cls_140e796e0_ctx*>(rcx)->unk480 = now + 0x3e8ULL;
        }
    }
}
}   // namespace f4m_140e796e0

// @f4 0x140e79760
namespace f4m_140e79760 {
extern "C" void* DAT_142d10ec8;
extern "C" void FUN_140da6180(void* self, void* visitor);

struct FindPerkInRanksVisitor_140e79760 {
    void* vtable;
    void* unk08;
    void* unk10;
};

extern "C" uint8_t FUN_140e79760(void* self, void* a2, void* a3)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) != nullptr) {
        FindPerkInRanksVisitor_140e79760 visitor;
        visitor.vtable = &DAT_142d10ec8;
        visitor.unk08 = a3;
        visitor.unk10 = nullptr;
        FUN_140da6180(a2, &visitor);
        void* result = visitor.unk10;
        if (result != nullptr) {
            return *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 8);
        }
    }
    return 0;
}
}   // namespace f4m_140e79760

// @f4 0x140e79900
namespace f4m_140e79900 {
class Form
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t GetKind();  // 20

	uint64_t unk08;     // 08
	uint8_t  formType;  // 10
};

class FormArray
{
public:
	void FUN_140574190(uint32_t a_index, uint32_t a_count);  // remove range

	uint32_t IndexOf(Form* const& a_item) const
	{
		uint32_t index = static_cast<uint32_t>(-1);
		for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
			if (data[i] == a_item)
				index = i;
		}
		return index;
	}

	Form**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
	uint32_t pad14;     // 14
};

struct FormStorage
{
	uint8_t    unk000[0x400];
	FormArray* arrays;  // 400
};

class FormRegistry
{
public:
	void FUN_140e79900(Form* a_form);

	uint64_t     unk00;    // 00
	FormStorage* storage;  // 08
};

void FormRegistry::FUN_140e79900(Form* a_form)
{
	if (storage && storage->arrays && a_form && a_form->GetKind() == 2 && a_form->formType < 0x9E) {
		FormArray& array = storage->arrays[a_form->formType];
		uint32_t index = array.IndexOf(a_form);
		if (index < array.size)
			array.FUN_140574190(index, 1);
	}
}
}   // namespace f4m_140e79900

// @f4 0x140e799b0
namespace f4m_140e799b0 {
struct Entry
{
    uint32_t count;
    uint8_t unknown004[0x14];
};

struct Container
{
    uint8_t unknown000[0x10];
    Entry entries[0x9e];
};

struct Middle
{
    uint8_t unknown000[0x400];
    Container* unknown400;
};

struct Outer
{
    uint8_t unknown000[8];
    Middle* unknown008;
};

bool FUN_140e799b0(Outer* object, uint8_t index)
{
    Middle* middle = object->unknown008;
    if (middle != nullptr)
    {
        Container* container = middle->unknown400;
        if (container != nullptr)
        {
            if (index < 0x9e && container->entries[index].count > 0)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140e799b0

// @f4 0x140e799f0
namespace f4m_140e799f0 {
extern "C" void FUN_140e89cd0(void* self, void* arg);

struct Entry_140e799f0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Inner_140e799f0 {
    uint8_t unk000[0x10];
    Entry_140e799f0 entries[0x9e];
};

struct Outer_140e799f0 {
    uint8_t unk000[0x400];
    Inner_140e799f0* unk400;
};

extern "C" void FUN_140e799f0(void* self, uint8_t index, void* arg)
{
    Outer_140e799f0* outer = *reinterpret_cast<Outer_140e799f0**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (outer == nullptr) {
        return;
    }
    Inner_140e799f0* inner = outer->unk400;
    if (inner == nullptr) {
        return;
    }
    if (index >= 0x9E) {
        return;
    }
    Entry_140e799f0* entry = reinterpret_cast<Entry_140e799f0*>(reinterpret_cast<uint8_t*>(inner) + static_cast<uint64_t>(index) * 0x18);
    if (entry->unk10 > 0) {
        FUN_140e89cd0(entry, arg);
    }
}
}   // namespace f4m_140e799f0

// @f4 0x140e79a30
namespace f4m_140e79a30 {
uint64_t FUN_140d702a0(uint64_t);
uint64_t FUN_1401468f0(uint64_t, uint64_t);

extern unsigned char DAT_142d10ee8[];

void FUN_140e79a30(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140d702a0(arg2);
    if (callResult1 == 0) {
        return;
    }
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142d10ee8);
    FUN_1401468f0(callResult1 + 0x188, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_140e79a30

// @f4 0x140e79a80
namespace f4m_140e79a80 {
struct Part;
void FUN_140e85250(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79a80();
};

// Hands the part on when there is one.
void Owner::FUN_140e79a80()
{
    if (part)
        FUN_140e85250(part);
}
}   // namespace f4m_140e79a80

// @f4 0x140e79aa0
namespace f4m_140e79aa0 {
struct Part;
void FUN_140e8dbb0(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79aa0();
};

// Hands the part on when there is one.
void Owner::FUN_140e79aa0()
{
    if (part)
        FUN_140e8dbb0(part);
}
}   // namespace f4m_140e79aa0

// @f4 0x140e79ac0
namespace f4m_140e79ac0 {
struct Part;
void FUN_140e8e0b0(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79ac0();
};

// Hands the part on when there is one.
void Owner::FUN_140e79ac0()
{
    if (part)
        FUN_140e8e0b0(part);
}
}   // namespace f4m_140e79ac0

// @f4 0x140e79ae0
namespace f4m_140e79ae0 {
struct Part;
void FUN_140e8eaf0(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79ae0();
};

// Hands the part on when there is one.
void Owner::FUN_140e79ae0()
{
    if (part)
        FUN_140e8eaf0(part);
}
}   // namespace f4m_140e79ae0

// @f4 0x140e79b00
namespace f4m_140e79b00 {
// The part's setting at +0x4a9.  src: reasoned name
struct Part {
    char unknown000[0x4a9];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79b00();
};

// Sets the part's setting to 1, if there is a part.
void Owner::FUN_140e79b00()
{
    if (part)
        part->setting = 1;
}
}   // namespace f4m_140e79b00

// @f4 0x140e79b20
namespace f4m_140e79b20 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A9(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1193]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e79b20

// @f4 0x140e79b40
namespace f4m_140e79b40 {
extern "C" float DAT_1437951b8;

struct Target_140e79b40 {
    uint64_t unk00;
    uint8_t* ptr08;
};

extern "C" void FUN_140e79b40(Target_140e79b40* self, uint8_t flag)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (*reinterpret_cast<uint32_t*>(p + 0x488) == 0) {
            *reinterpret_cast<uint32_t*>(p + 0x488) = 1;
        }
        p = self->ptr08;
        p[0x4B5] |= flag;
        p = self->ptr08;
        if (p != nullptr && *reinterpret_cast<uint32_t*>(p + 0x488) > 0) {
            *reinterpret_cast<float*>(p + 0x454) = DAT_1437951b8;
        }
    }
}
}   // namespace f4m_140e79b40

// @f4 0x140e79b90
namespace f4m_140e79b90 {
// A 4-byte value passed by value as the last argument of the action setup.
struct ActionValue140e79b90 {
    float value;

    ActionValue140e79b90(float initial) : value(initial) {}
};

// An event-name string handle: set up and released by out-of-line helpers.
struct Name140e79b90 {
    void FUN_141b41ca0();
    void FUN_141b41e60();

    void* data;
};

extern const char DAT_142c4a270[];   // the BGSActionData vtable
extern const char DAT_142c4a2a8[];   // the TESActionData vtable

// Action data built on the stack: the ActionInput part is set up and torn down by out-of-line helpers.
struct ActionData140e79b90 {
    void FUN_14016a990(uint32_t kind, void* subject, void* action, void* target, ActionValue140e79b90 value);
    void FUN_14016a880();

    const void* vtable;
    char input08[0x28 - 0x08];
    Name140e79b90 animEvent;
    Name140e79b90 targetEvent;
    uint32_t unk38;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

void FUN_140f1e880(ActionData140e79b90* data);

struct Counter140e79b90 {
    char pad00[0x488];
    int32_t count;
};

// Runs a one-off action the first time the counter of the owner's target is raised past 1.
struct Owner140e79b90 {
    void* FUN_140802d10();
    void FUN_140e79b90(void* subject);

    void* vtable;
    Counter140e79b90* target;
};

void Owner140e79b90::FUN_140e79b90(void* subject)
{
    if (!target || !target->count)
        return;
    if (target->count == 1) {
        ActionValue140e79b90 value(0.0f);
        void* action = FUN_140802d10();
        ActionData140e79b90 data;
        data.FUN_14016a990(2, subject, action, 0, value);
        data.animEvent.FUN_141b41ca0();
        data.targetEvent.FUN_141b41ca0();
        data.unk38 = 0;
        data.unk40 = _mm_setzero_si128();
        data.unk50 = 0;
        data.unk58 = 0;
        data.vtable = DAT_142c4a2a8;
        FUN_140f1e880(&data);
        data.vtable = DAT_142c4a270;
        data.targetEvent.FUN_141b41e60();
        data.animEvent.FUN_141b41e60();
        data.FUN_14016a880();
    }
    ++target->count;
}
}   // namespace f4m_140e79b90

// @f4 0x140e79ca0
namespace f4m_140e79ca0 {
struct State_140e79ca0
{
    char pad000[0x488];
    uint32_t count;             // 0x488
    char pad48c[0x4b5 - 0x48c];
    uint8_t mode;               // 0x4b5
};

struct Owner_140e79ca0
{
    void* pad00;
    State_140e79ca0* state;     // 0x08

    void FUN_140e79ca0(uint8_t mode, void* target);
};

extern void* DAT_145aa4388;

void FUN_140d78330(void* target, void* global, float value, bool a, bool b);

void Owner_140e79ca0::FUN_140e79ca0(uint8_t mode, void* target)
{
    if (state && mode == state->mode)
    {
        if (state->count > 1)
        {
            state->count = 0;
            FUN_140d78330(target, DAT_145aa4388, 0.0f, true, false);
        }
        else
            state->count = 0;
        state->mode = 0;
    }
}
}   // namespace f4m_140e79ca0

// @f4 0x140e79d00
namespace f4m_140e79d00 {
struct FUN_140e79d00_State
{
    uint8_t  unk000[0x488];
    uint32_t count; // 0x488
};

// Reasoned: whether the state exists and has a nonzero count.
struct FUN_140e79d00_Owner
{
    bool FUN_140e79d00() const;

    uint64_t             unk00;
    FUN_140e79d00_State* state; // 0x08
};

bool FUN_140e79d00_Owner::FUN_140e79d00() const
{
    if (state && state->count > 0)
        return true;
    return false;
}
}   // namespace f4m_140e79d00

// @f4 0x140e79d20
namespace f4m_140e79d20 {
// The part's setting at +0x488.  src: reasoned name
struct Part {
    char unknown000[0x488];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79d20();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e79d20()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e79d20

// @f4 0x140e79d40
namespace f4m_140e79d40 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B5(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1205]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e79d40

// @f4 0x140e79d60
namespace f4m_140e79d60 {
extern "C" {
    extern float DAT_143728430;
}

struct FUN_140e79d60_Object {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void FUN_140e79d60(FUN_140e79d60_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143728430;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x458) = val;
    }
}
}   // namespace f4m_140e79d60

// @f4 0x140e79d90
namespace f4m_140e79d90 {
extern "C" {
    extern float DAT_143728448;
}

struct FUN_140e79d90_Object {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void FUN_140e79d90(FUN_140e79d90_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143728448;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x45c) = val;
    }
}
}   // namespace f4m_140e79d90

// @f4 0x140e79dc0
namespace f4m_140e79dc0 {
extern "C" {
    extern float DAT_143795128;
}

struct FUN_140e79dc0_Target {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void FUN_140e79dc0(FUN_140e79dc0_Target* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143795128;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x460) = val;
    }
}
}   // namespace f4m_140e79dc0

// @f4 0x140e79df0
namespace f4m_140e79df0 {
// The part's setting at +0x460.  src: reasoned name
struct Part {
    char unknown000[0x460];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e79df0();
};

// Sets the part's setting to 4286578687, if there is a part.
void Owner::FUN_140e79df0()
{
    if (part)
        part->setting = 4286578687;
}
}   // namespace f4m_140e79df0

// @f4 0x140e79e10
namespace f4m_140e79e10 {
extern float DAT_14371c5c0;
extern float DAT_145ac7a08;

struct FUN_140e79e10_Target
{
    uint8_t unk00[0x464];
    float   value; // 0x464
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct FUN_140e79e10_Object
{
    void FUN_140e79e10();

    uint8_t           unk00[0x08];
    FUN_140e79e10_Target*    target; // 0x08
};

void FUN_140e79e10_Object::FUN_140e79e10()
{
    if (target)
        target->value = DAT_145ac7a08 + DAT_14371c5c0;
}
}   // namespace f4m_140e79e10

// @f4 0x140e79e40
namespace f4m_140e79e40 {
extern "C" {
    extern float DAT_142c4b1f4;
}

struct FUN_140e79e40_Object {
    uint64_t unk00;
    uint64_t target_ptr;
};

extern "C" void FUN_140e79e40(FUN_140e79e40_Object* self) {
    uint64_t rdx_val = self->target_ptr;

    if (rdx_val != 0) {
        float val = DAT_142c4b1f4;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x464 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}
}   // namespace f4m_140e79e40

// @f4 0x140e79e70
namespace f4m_140e79e70 {
extern "C" {
extern float DAT_145ac7a08;
}

// FUN_140e79e70: return the offset value, or zero when unbound.
float FUN_140e79e70(void* self)
{
    void* obj = *(void**)((char*)self + 8);
    float result = 0.0f;
    if (obj) result = *(float*)((char*)obj + 0x464) - DAT_145ac7a08;
    return result;
}
}   // namespace f4m_140e79e70

// @f4 0x140e79ed0
namespace f4m_140e79ed0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct Cls_140e79ed0 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" void FUN_140e79ed0(Cls_140e79ed0* self)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        FUN_142936d38(p + 0x120, 0, 0xD0);
        uint8_t* q = self->ptr08;
        *reinterpret_cast<uint64_t*>(q + 0x1F8) = 0;
        q = self->ptr08;
        *reinterpret_cast<uint64_t*>(q + 0x200) = 0;
        q = self->ptr08;
        *reinterpret_cast<uint64_t*>(q + 0x208) = 0;
    }
}
}   // namespace f4m_140e79ed0
