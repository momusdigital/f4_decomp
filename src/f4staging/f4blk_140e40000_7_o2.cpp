// src/f4staging/f4blk_140e40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140e47050
namespace f4m_140e47050 {
extern "C" void* FUN_14006b1f0();

struct Cls_140e47050 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_140e47050_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" void FUN_140e47050(Cls_140e47050* self, Cls_140e47050_arg* arg, float value)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    if (arg->unk170 == 5U) {
        *reinterpret_cast<float*>(p + 0x60) = value;
        return;
    }
    void* r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x5c) = value;
        return;
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        *reinterpret_cast<float*>(self->unk10 + 0x64) = value;
        return;
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x68) = value;
        return;
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        *reinterpret_cast<float*>(self->unk10 + 0x6c) = value;
    }
}
}   // namespace f4m_140e47050

// @f4 0x140e47320
namespace f4m_140e47320 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145a01740;

// The part's member at +0x320.  src: reasoned name
struct Part {
    char unknown000[0x320];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e47320() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e47320() const
{
    return part ? &part->member : &DAT_145a01740;
}
}   // namespace f4m_140e47320

// @f4 0x140e47340
namespace f4m_140e47340 {
// addr: 0x140e47340
// src: public symbol PC_PDB_2019 0x140e47340
// AIProcess::FindAttackData(Actor*, const BSFixedString&, NiPointer<BGSAttackData>&)

class NiRefObject_140e47340 {
public:
    virtual ~NiRefObject_140e47340();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long lRef = _InterlockedDecrement(&m_uiRefCount);
        if (lRef == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140e47340 {
public:
    NiPointer_140e47340& operator=(const NiPointer_140e47340& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSFixedString_140e47340 {
    const char* pData;
};

class BGSAttackData_140e47340 : public NiRefObject_140e47340 {
};

class BGSAttackDataMap_140e47340 : public NiRefObject_140e47340 {
public:
    // BGSAttackDataMap::FindAttackData
    bool FUN_1406a4a30(const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData) const;
};

struct Actor_140e47340 {
    // Actor::GetAttackDataMap
    const NiPointer_140e47340<BGSAttackDataMap_140e47340>& FUN_140dff920() const;
};

struct HighProcessData_140e47340 {
    char pad000[0x320];
    NiPointer_140e47340<BGSAttackData_140e47340> spAttackData;
};

struct AIProcess_140e47340 {
    bool FUN_140e47340(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData);

    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData_140e47340* pHigh;
};

bool AIProcess_140e47340::FUN_140e47340(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData)
{
    bool bResult = false;
    if (pHigh) {
        bResult = apActor->FUN_140dff920()->FUN_1406a4a30(arAttackEvent, pHigh->spAttackData);
        arspAttackData = pHigh->spAttackData;
    }
    return bResult;
}
}   // namespace f4m_140e47340

// @f4 0x140e473f0
namespace f4m_140e473f0 {
class RefObject_140e473f0
{
public:
    virtual void v0();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

struct Target_140e473f0
{
    char pad000[0x320];
    RefObject_140e473f0* held;      // 0x320
};

struct Owner_140e473f0
{
    char pad00[0x10];
    Target_140e473f0* target;       // 0x10
};

void FUN_140e473f0(Owner_140e473f0* owner)
{
    Target_140e473f0* target = owner->target;
    if (target)
    {
        RefObject_140e473f0* object = target->held;
        if (object)
        {
            target->held = 0;
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_140e473f0

// @f4 0x140e47430
namespace f4m_140e47430 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57B(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1403]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47430

// @f4 0x140e47450
namespace f4m_140e47450 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e47450(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57b] = v; }
}   // namespace f4m_140e47450

// @f4 0x140e47470
namespace f4m_140e47470 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset588(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1416]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47470

// @f4 0x140e47490
namespace f4m_140e47490 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e47490(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x588] = v; }
}   // namespace f4m_140e47490

// @f4 0x140e474b0
namespace f4m_140e474b0 {
struct FUN_140e474b0_Data
{
    uint8_t  unk000[0x318];
    uint32_t count; // 0x318
};

// Reasoned: whether there is no data (0x10) or its count is 0.
struct FUN_140e474b0_Owner
{
    bool FUN_140e474b0() const;

    uint8_t             unk00[0x10];
    FUN_140e474b0_Data* data; // 0x10
};

bool FUN_140e474b0_Owner::FUN_140e474b0() const
{
    if (!data || data->count == 0)
        return true;
    return false;
}
}   // namespace f4m_140e474b0

// @f4 0x140e474d0
namespace f4m_140e474d0 {
extern void FUN_1424cb200(void *component, NiPoint3 *point, bool alternate);
extern void FUN_14081d430(void *component, const void *key, const NiPoint3 *point);
extern uint8_t DAT_1458d5178;

// src: reasoned update of a reference property from its active motion state.
void UpdateReferenceMotionPoint(const void *capture, void *reference) {
  if (*reinterpret_cast<void *const *>(
          static_cast<const uint8_t *>(capture) + 0x10)) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    void *motion = data + 0x128;
    uint32_t mode = (*reinterpret_cast<const uint32_t *>(
                         static_cast<const uint8_t *>(motion) + 8) >>
                     14) &
                    7;
    if (mode != 0 && mode != 5) {
      NiPoint3 point;
      FUN_1424cb200(motion, &point, false);
      FUN_14081d430(data + 0x48, &DAT_1458d5178, &point);
    }
  }
}
}   // namespace f4m_140e474d0

// @f4 0x140e47530
namespace f4m_140e47530 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e47530(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x2dc) : 0; }
}   // namespace f4m_140e47530

// @f4 0x140e47550
namespace f4m_140e47550 {
// The part's setting at +0x2dc.  src: reasoned name
struct Part {
    char unknown000[0x2dc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e47550(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e47550(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e47550

// @f4 0x140e47900
namespace f4m_140e47900 {
// FUN_140e47900: sets the float at +0x174 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e47900 {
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
    uint32_t unk170;  // 170
    float    value;  // 174
};

struct Object_140e47900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e47900* inner;  // 10

    void FUN_140e47900(float a_value);
};

void Object_140e47900::FUN_140e47900(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e47900

// @f4 0x140e47920
namespace f4m_140e47920 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset174(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[93];
    }
    return 0.0f;
}
}   // namespace f4m_140e47920

// @f4 0x140e47940
namespace f4m_140e47940 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e47940(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x597] = v; }
}   // namespace f4m_140e47940

// @f4 0x140e47960
namespace f4m_140e47960 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset597(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1431]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47960

// @f4 0x140e47980
namespace f4m_140e47980 {
extern "C" int FUN_141b42170(void* self);
extern "C" void FUN_140e6a930(void* self, void* other);

struct Cls_140e47980 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" bool FUN_140e47980(Cls_140e47980* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (FUN_141b42170(static_cast<uint8_t*>(p) + 0x1A0) != 0) {
            FUN_140e6a930(arg, static_cast<uint8_t*>(self->ptr10) + 0x1A0);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e47980

// @f4 0x140e479e0
namespace f4m_140e479e0 {
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds& operator=(const MaxSpeeds& arSpeeds) {
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < 4; ++j) {
                Speeds[i][j] = arSpeeds.Speeds[i][j];
            }
        }
        return *this;
    }

    float Speeds[7][4];
};
}  // namespace Movement

// The high-detail process data; only the cached movement type name (+0x1A0) and speeds (+0x1A8) are read here.
class HighProcessData {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    BSFixedString CachedMovementTypeName;
    Movement::MaxSpeeds CachedMovementSpeeds;
};

class MiddleLowProcessData;
class MiddleHighProcessData;

class AIProcess {
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e479e0
bool AIProcess::GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const {
    bool bCached = pHigh && pHigh->CachedMovementTypeName.QLength();
    if (bCached) {
        arOutSpeeds = pHigh->CachedMovementSpeeds;
    }
    return bCached;
}
}   // namespace f4m_140e479e0

// @f4 0x140e47a70
namespace f4m_140e47a70 {
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct Crime;

struct HighProcessData
{
    char m_unused[0x550];
    Crime* pCrimeToReactTo; // src: PDB 1.10.155
};

struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh; // src: PDB 1.10.155
    HighProcessData* pHigh;             // src: PDB 1.10.155

    void FUN_140e47a70(Crime* apCrime);
};

// src: PDB 1.10.155 - AIProcess::SetCrimeReaction
void AIProcess::FUN_140e47a70(Crime* apCrime)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->pCrimeToReactTo = apCrime;
}
}   // namespace f4m_140e47a70

// @f4 0x140e47a90
namespace f4m_140e47a90 {
// The part's value at +0x550.  src: reasoned name
struct Part {
    char unknown000[0x550];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e47a90() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e47a90() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e47a90

// @f4 0x140e47ab0
namespace f4m_140e47ab0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1420]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47ab0

// @f4 0x140e47ad0
namespace f4m_140e47ad0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e47ad0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58c] = v; }
}   // namespace f4m_140e47ad0

// @f4 0x140e47af0
namespace f4m_140e47af0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1421]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e47af0

// @f4 0x140e47b10
namespace f4m_140e47b10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e47b10(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58d] = v; }
}   // namespace f4m_140e47b10

// @f4 0x140e47b30
namespace f4m_140e47b30 {
// Object probed by the two flags.  src: reasoned name
struct FlagObject {
    char pad000[0x58e];
    uint8_t firstFlag;      // +0x58e
    uint8_t secondFlag;     // +0x58f
};

// Holder of the object pointer.  src: reasoned name
struct FlagHolder {
    char pad000[0x10];
    FlagObject* object;     // +0x10
};

// Reports the two flags of the held object.  src: reasoned name
void FUN_140e47b30(FlagHolder* self, bool* first, bool* second)
{
    FlagObject* object = self->object;
    *first = object && object->firstFlag;

    FlagObject* object2 = self->object;
    if (object2 && object2->secondFlag)
        *second = true;
    else
        *second = false;
}
}   // namespace f4m_140e47b30

// @f4 0x140e47b70
namespace f4m_140e47b70 {
struct FUN_140e47b70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140e47b70(FUN_140e47b70_Struct* self, uint8_t val_dl, uint8_t val_r8b)
{
    uint8_t* p = self->unk10;

    if (p != nullptr)
    {
        p[0x58e] = val_dl;
        p = self->unk10;
        p[0x58f] = val_r8b;
    }
}
}   // namespace f4m_140e47b70

// @f4 0x140e47ba0
namespace f4m_140e47ba0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset53C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[335];
    }
    return 0.0f;
}
}   // namespace f4m_140e47ba0

// @f4 0x140e47bc0
namespace f4m_140e47bc0 {
// name: clamp >= 0 store

// src: reasoned name (stores a clamped-to-nonnegative float into a node's field when the node exists)
void SetNonNegativeFloat_140e47bc0(void* self, float value)
{
    void* node = *(void**)((char*)self + 0x10);
    if (node) {
        if (!(value > 0.0f))
            value = 0.0f;
        *(float*)((char*)node + 0x53c) = value;
    }
}
}   // namespace f4m_140e47bc0

// @f4 0x140e47bf0
namespace f4m_140e47bf0 {
// Forwards to the component at offset 0x448 of the owner object, when there is one.

struct OwnerComponent140e47bf0
{
	void FUN_1401957b0();

	uint64_t unk00;  // 00
};

struct Owner140e47bf0
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	OwnerComponent140e47bf0 component;  // 448
};

struct Holder140e47bf0
{
	void FUN_140e47bf0();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	Owner140e47bf0* owner;  // 10
};

void Holder140e47bf0::FUN_140e47bf0()
{
	if (owner)
		owner->component.FUN_1401957b0();
}
}   // namespace f4m_140e47bf0

// @f4 0x140e47c10
namespace f4m_140e47c10 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e47c10(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x388) : -1; }
}   // namespace f4m_140e47c10

// @f4 0x140e47c30
namespace f4m_140e47c30 {
// AIProcess::SetEventID  // src: PDB 1.10.155
struct HighProcessData
{
    char pad0[0x388];
    unsigned int uiRandomEventID; // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;        // src: PDB 1.10.155
    void* pMiddleHigh;       // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
};

void FUN_140e47c30(AIProcess* aThis, unsigned int aiID)
{
    HighProcessData* pHigh = aThis->pHigh;
    if (pHigh != nullptr)
        pHigh->uiRandomEventID = aiID;
}
}   // namespace f4m_140e47c30

// @f4 0x140e47c50
namespace f4m_140e47c50 {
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
class MiddleHighProcessData {
public:
    uint8_t pad000[0x440];
    BSPointerHandle<Actor> dialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->dialogueTarget = handle;
    }
}
}   // namespace f4m_140e47c50

// @f4 0x140e47c70
namespace f4m_140e47c70 {
extern "C" {
    extern uint32_t DAT_1438cce04;
}

struct FUN_140e47c70_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_140e47c70(FUN_140e47c70_Target* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        uint32_t val_eax = DAT_1438cce04;
        uint32_t* target_u32 = (uint32_t*)rdx_val;
        target_u32[0x180 / 4] = val_eax;
        
        uint64_t* target_u64 = (uint64_t*)rdx_val;
        target_u64[0x188 / 8] = 0;
    }
}
}   // namespace f4m_140e47c70

// @f4 0x140e47ca0
namespace f4m_140e47ca0 {
class RefBase_140e47ca0
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140e47ca0
{
	char pad00[0x20];
	RefBase_140e47ca0 ref;      // 0x20
};

struct Registry_140e47ca0
{
	char pad00[0x180];
	char table[1];              // 0x180
};

struct Owner_140e47ca0
{
	char pad00[0x10];
	Registry_140e47ca0* registry;   // 0x10
};

void FUN_140023740(void* table, Object_140e47ca0** result) throw();

Object_140e47ca0* FUN_140e47ca0(Owner_140e47ca0* self)
{
	Object_140e47ca0* result = 0;
	Registry_140e47ca0* registry = self->registry;
	if (registry)
	{
		Object_140e47ca0* object = 0;
		FUN_140023740(registry->table, &object);
		result = object;
		if (object)
		{
			RefBase_140e47ca0* ref = &object->ref;
			if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
				ref->Destroy();
		}
	}
	return result;
}
}   // namespace f4m_140e47ca0

// @f4 0x140e47d10
namespace f4m_140e47d10 {
// The part's value at +0x188.  src: reasoned name
struct Part {
    char unknown000[0x188];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e47d10() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e47d10() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e47d10

// @f4 0x140e47d30
namespace f4m_140e47d30 {
struct SettingsInner_140e47d30 {
    uint8_t unk00[0x180];   
    uint32_t value180;      
    uint32_t pad184;        
    void* ptr188;           
};

struct SettingsOwner_140e47d30 {
    uint8_t unk00[0x10];             
    SettingsInner_140e47d30* inner;  
};

struct SettingsKey_140e47d30 {
    uint32_t value;   
};

SettingsKey_140e47d30* FUN_1400229c0(SettingsKey_140e47d30** out, void* source);

void FUN_140e47d30(SettingsOwner_140e47d30* owner, uint32_t* keyValue, void* ptr)
{
    if (owner->inner != 0) {
        SettingsKey_140e47d30* key;
        SettingsKey_140e47d30* result = FUN_1400229c0(&key, keyValue);
        owner->inner->value180 = result->value;
        owner->inner->ptr188 = ptr;
    }
}
}   // namespace f4m_140e47d30
