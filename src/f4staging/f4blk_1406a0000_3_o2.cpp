// src/f4staging/f4blk_1406a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1406a3000
namespace f4m_1406a3000 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406a3000(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a3000

// @f4 0x1406a3050
namespace f4m_1406a3050 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406a3050(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a3050

// @f4 0x1406a30a0
namespace f4m_1406a30a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406a30a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a30a0

// @f4 0x1406a33f0
namespace f4m_1406a33f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a33f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a33f0

// @f4 0x1406a3470
namespace f4m_1406a3470 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a3470(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a3470

// @f4 0x1406a3540
namespace f4m_1406a3540 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406a3540(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a3540

// @f4 0x1406a3590
namespace f4m_1406a3590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406a3590(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a3590

// @f4 0x1406a3610
namespace f4m_1406a3610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406a3610(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406a3610

// @f4 0x1406a3630
namespace f4m_1406a3630 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406a3630(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a3630

// @f4 0x1406a3670
namespace f4m_1406a3670 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a3670(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a3670

// @f4 0x1406a36c0
namespace f4m_1406a36c0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406a36c0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a36c0

// @f4 0x1406a3750
namespace f4m_1406a3750 {
struct AttackData {
    float damageMultiplier;
    float attackChance;
    unsigned __int64 attackSpell;
    unsigned flags;
    float attackAngle;
    float strikeAngle;
    int staggerOffset;
    unsigned __int64 attackType;
    float knockdown;
    float recoveryTime;
    float actionPointsMultiplier;
};

struct AttackRecordReader {
    const unsigned char* begin;
    unsigned length;
    const unsigned char* cursor;
    unsigned short version;

    template<class T> void read(T& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }
};

void FUN_1406a3750(AttackData& attack, AttackRecordReader& reader) {
    unsigned spell = 0;
    unsigned type = 0;
    reader.read(attack.damageMultiplier);
    reader.read(attack.attackChance);
    reader.read(spell);
    reader.read(attack.flags);
    reader.read(attack.attackAngle);
    reader.read(attack.strikeAngle);
    if (reader.version < 87)
        reader.cursor += 4;
    reader.read(type);
    reader.read(attack.knockdown);
    reader.read(attack.recoveryTime);
    reader.read(attack.actionPointsMultiplier);
    attack.attackSpell = spell;
    attack.attackType = type;
    attack.staggerOffset = 0;
    if (reader.version >= 87)
        reader.read(attack.staggerOffset);
}
}   // namespace f4m_1406a3750

// @f4 0x1406a3a20
namespace f4m_1406a3a20 {
extern long DAT_145c08e70;
extern float DAT_143727320;

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw() {}
    unsigned refCount;
};

struct Member_FUN_141b41ca0
{
    Member_FUN_141b41ca0() throw();
    void* data;
};

struct Pair2 { Pair2() throw() : a(0), b(0) {} void* a; void* b; };

class BGSAttackData : public NiRefObject
{
public:
    BGSAttackData() throw();
    virtual ~BGSAttackData() throw() {}
    Member_FUN_141b41ca0 member;
    float f18;
    float f1c;
    void* p20;
    void* p28;
    float f30;
    uint32_t i34;
    void* p38;
    void* p40;
    float f48;
    Pair2 tail;
};

BGSAttackData::BGSAttackData() throw()
    : f18(1.0f), f1c(1.0f), p20(0), p28(0), f30(DAT_143727320), i34(0), p38(0), p40(0), f48(1.0f), tail()
{
}
}   // namespace f4m_1406a3a20

// @f4 0x1406a3ab0
namespace f4m_1406a3ab0 {
struct FixedString
{
    const char* text;
};

void FUN_141b41ed0(FixedString* destination, const FixedString* source);

struct Record
{
    const void* dispatch;
    uint64_t recordHeader;
    FixedString name;
    uint8_t properties[0x38];
    void* parent;
    void* metadata;

    void FUN_1406a3ab0(const Record& source);
};

void Record::FUN_1406a3ab0(const Record& source)
{
    FUN_141b41ed0(&name, &source.name);
    memcpy_s(properties, sizeof(properties), source.properties, sizeof(source.properties));
    parent = source.parent;
    metadata = source.metadata;
}
}   // namespace f4m_1406a3ab0

// @f4 0x1406a3b10
namespace f4m_1406a3b10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int FUN_142936d3e(const void* first, const void* second, uint64_t count);

class BGSEquipSlot
{
};

class AttackData
{
public:
    uint8_t unknown000[0x38];
};

class BGSAttackData
{
public:
    bool FUN_1406a3b10(BGSAttackData* apCompare);

    uint8_t unknown000[0x10];
    BSFixedString Event;
    AttackData Data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

bool BGSAttackData::FUN_1406a3b10(BGSAttackData* apCompare)
{
    bool result = false;
    if (*(uint64_t*)&Event != *(uint64_t*)&apCompare->Event)
        result = true;
    else if (FUN_142936d3e(&Data, &apCompare->Data, 0x38) != 0)
        result = true;
    else if (pWeaponEquipSlot != apCompare->pWeaponEquipSlot)
        result = true;
    else if (pRequiredEquipSlot != apCompare->pRequiredEquipSlot)
        result = true;
    return result;
}
}   // namespace f4m_1406a3b10

// @f4 0x1406a3b90
namespace f4m_1406a3b90 {
class AnimationClipDataSingleton;
class BSFixedString;
class BoundAnimationData;
class NiPoint3;
struct SubgraphIdentifier;
namespace BSSubBehaviorUtils { bool CreateID(char const *, SubgraphIdentifier &); }
bool FUN_1406a3b90(char *a1,uint8_t *a2,float *a3,uint8_t *a4, uint8_t *a5);
class AnimationClipDataSingleton {
public:
    class AnimationClipData;
    class AnimationClipData {
    public:
        bool GetEventTime(BSFixedString const &, float &) const;
    };
public:
    bool GetClipInformation(SubgraphIdentifier const &, BSFixedString const &, AnimationClipDataSingleton::AnimationClipData &) const;
};
class BoundAnimationData {
public:
    void GetTranslationAtTime(float, NiPoint3 &) const;
};

extern uint8_t * DAT_1458d0770;
extern uint8_t DAT_1458d50a8;
uint8_t FUN_1414a5bd0(uint8_t *);

uint64_t FUN_141610730(uint8_t *);

bool FUN_1406a3b90(char *a1,uint8_t *a2,float *a3,uint8_t *a4, uint8_t *a5)
{
    bool v1;
    uint32_t *v2;
    float s28 [2];
    uint8_t s20[8];
    struct { int64_t f0; uint8_t *f1; } m_s18;

    m_s18.f0 = 0;
    m_s18.f1 = (uint8_t *)0x0;
    FUN_1414a5bd0(s20);
    v1 = BSSubBehaviorUtils::CreateID((char const *)(a1), *(SubgraphIdentifier *)(s20));
    if ((v1) && (v1 = ((AnimationClipDataSingleton *)(DAT_1458d0770))->GetClipInformation(*(SubgraphIdentifier const *)(s20), *(BSFixedString const *)(a2), *(AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&m_s18.f0)), v1)) {
        s28[0] = 0.0f;
        v1 = ((AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&m_s18.f0))->GetEventTime(*(BSFixedString const *)((uint8_t *)&DAT_1458d50a8), *(float *)(s28));
        if (v1) {
            *a3 = (s28[0] - *(float *)(m_s18.f0 + 0xc)) / *(float *)(m_s18.f0 + 8);
            if (*(uint32_t *)(m_s18.f1 + 0x10) > (uint32_t)(((uint8_t)~(uint8_t)m_s18.f1[8] & 1))) {
                v2 = (uint32_t *)((*(uint64_t *)(m_s18.f1 + 8) & 0xfffffffffffffffe) + (uint64_t)(*(uint32_t *)(m_s18.f1 + 0x10) - 1) * 0xc);
            }
            else {
                v2 = (uint32_t *)FUN_141610730(m_s18.f1 + 8);
            }
            *(uint32_t *)a5 = *v2;
            *(uint32_t *)(a5 + 4) = v2[1];
            *(uint32_t *)(a5 + 8) = v2[2];
            ((BoundAnimationData *)(m_s18.f1))->GetTranslationAtTime(s28[0], *(NiPoint3 *)(a4));
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1406a3b90

// @f4 0x1406a3cd0
namespace f4m_1406a3cd0 {
template <class T>
class BSTInterpolatorData {
public:
    const T& FUN_141610730() const;

    bool IsCompact() const { return (*reinterpret_cast<const uint8_t*>(&uiData) & 1) != 0; }
    const T* GetData() const { return reinterpret_cast<const T*>(uiData & ~static_cast<uint64_t>(1)); }
    const T& GetLastValue() const
    {
        if (uiCount > static_cast<uint32_t>(!IsCompact()))
            return GetData()[uiCount - 1];
        return FUN_141610730();
    }

    uint64_t uiData;
    uint32_t uiCount;
};

class BoundAnimationData {
public:
    void GetTranslationAtTime(float afTime, NiPoint3& arTranslation) const;

    uint64_t unk00;
    BSTInterpolatorData<NiPoint3> Translations;
};

struct AnimationClipInfo {
    uint64_t unk00;
    float unk08;
    float unk0C;
    uint8_t unk10;
    bool unk11;
};

namespace AnimationClipDataSingleton {
class AnimationClipData {
public:
    bool GetEventTime(const BSFixedString& arEvent, float& arfTime) const;

    AnimationClipInfo* pInfo;
    BoundAnimationData* pBoundData;
};
}

struct SubgraphIdentifier {
    uint64_t unk00;
};

namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};
}

extern BSFixedString DAT_1458d50a8;

class BGSAttackData {
public:
    static bool GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation);
};

// src: PC_PDB_2019 0x1406a3cd0
bool BGSAttackData::GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation)
{
    float fhitFrameEventTime = 0.0f;
    bool bResult = false;
    if (arAttackAnimation.ClipData.GetEventTime(DAT_1458d50a8, fhitFrameEventTime)) {
        arfHitFrameTime = (fhitFrameEventTime - arAttackAnimation.ClipData.pInfo->unk0C) / arAttackAnimation.ClipData.pInfo->unk08;
        arClipTranslation = arAttackAnimation.ClipData.pBoundData->Translations.GetLastValue();
        arAttackAnimation.ClipData.pBoundData->GetTranslationAtTime(fhitFrameEventTime, arHitFrameTranslation);
        if (arAttackAnimation.ClipData.pInfo->unk11) {
            arHitFrameTranslation.x = -arHitFrameTranslation.x;
            arClipTranslation.x = -arClipTranslation.x;
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1406a3cd0

// @f4 0x1406a3dd0
namespace f4m_1406a3dd0 {
extern void*         DAT_142c4cc38[]; // ??_7NiRefObject@@6B@
extern void*         DAT_142cedff8[]; // ??_7BGSAttackDataMap@@6B@
extern volatile long DAT_145c08e70;   // NiRefObject's live object count
extern uint8_t       DAT_143734dc4[];

#pragma pack(push, 4)
// The attack-data hash map (same layout as the other maps in this family).
struct Map_1406a3dd0
{
    void Init()
    {
        unk0C = 0;
        unk18 = DAT_143734dc4;
        unk14 = 0;
        unk28 = 0;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x1c
    uint32_t unk14; // 0x24
    void*    unk18; // 0x28
    uint8_t  unk20[8];
    uint64_t unk28; // 0x38
};
#pragma pack(pop)

// src: RTTI (BGSAttackDataMap : NiRefObject)
struct BGSAttackDataMap_1406a3dd0
{
    BGSAttackDataMap_1406a3dd0* FUN_1406a3dd0(); // constructor

    void**        vtable;   // 0x00
    volatile long refCount; // 0x08
    uint32_t      unk0C;
    Map_1406a3dd0 map;      // 0x10
    void*         unk40;    // 0x40
};

BGSAttackDataMap_1406a3dd0* BGSAttackDataMap_1406a3dd0::FUN_1406a3dd0()
{
    vtable = DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    vtable = DAT_142cedff8;
    map.Init();
    unk40 = NULL;
    return this;
}
}   // namespace f4m_1406a3dd0

// @f4 0x1406a3e20
namespace f4m_1406a3e20 {
extern "C" void* DAT_142cedff8;
extern "C" void* DAT_142c4cc38;
extern "C" void FUN_1406a3e60(void* self);
extern "C" void FUN_1406a58f0(void* self);
extern "C" volatile long DAT_145c08e70;

struct BGSAttackDataMap_1406a3e20 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1406a3e20(BGSAttackDataMap_1406a3e20* self)
{
    self->vtable = &DAT_142cedff8;
    FUN_1406a3e60(self);
    FUN_1406a58f0(&self->unk18);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1406a3e20

// @f4 0x1406a3e60
namespace f4m_1406a3e60 {
struct BGSAttackDataMap;
struct Object2;
struct Object3;

struct BGSAttackDataMap
{
    bool pad0[0x1c];
    unsigned int m1c;
    int m20;
    int m24;
    uint8_t pad28[0x10];
    void* m38;
    void FUN_1406a3e60();
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1() throw();
    unsigned int m8;
};

void FUN_1406a64a0(void*, void*);
void FUN_141b41e60(void*);

void BGSAttackDataMap::FUN_1406a3e60()
{
    int cur2;
    Object2* __restrict cur;
    Object3* __restrict value6;
    if ((&this->m38)[0])
    {
        if (this->m1c == 0)
        {
            goto L_73;
        }
        cur = (Object2*)this->m38;
        cur2 = this->m1c;
        do
        {
            --cur2;
            if (cur->m10)
            {
                FUN_1406a64a0(cur, 8u + ((uint8_t*)cur));
                value6 = (&cur->m8)[0];
                cur->m10 = 0;
                if (value6)
                {
                    int count0;
                    count0 = _InterlockedDecrement((long*)&value6->m8);
                    if (0 == count0)
                    {
                        value6->vf1();
                    }
                }
                FUN_141b41e60(cur);
            }
            cur = (Object2*)(((uint8_t*)cur) + 0x18);
        } while (0 != (cur2));
    }
    else
    {
        this->m1c = 0;
    }
    L_73: ;
    this->m20 = (&this->m1c)[0];
    this->m24 = this->m1c;
}
}   // namespace f4m_1406a3e60

// @f4 0x1406a3ef0
namespace f4m_1406a3ef0 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (CHUNK_ID values)
enum CHUNK_ID {
    CHUNK_ATKD = 0x444b5441,
    CHUNK_ATKR = 0x524b5441,
    CHUNK_ATKS = 0x534b5441,
    CHUNK_ATKW = 0x574b5441,
};

// src: modding community
class BSFixedString {
public:
    BSFixedString* FUN_141b41d40(const char* apString);              // constructor
    BSFixedString& FUN_141b41ed0(const BSFixedString& arString);     // operator=
    void FUN_141b41e60();                                            // destructor

    const char* pData;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (layout)
struct AttackData {
    uint8_t pad00[0x38];
};

class BGSEquipSlot;
class TESRace;

// src: PC_PDB_2019 (layout)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (layout)
class BGSAttackData : public NiRefObject {
public:
    BGSAttackData* FUN_1406a3a20();                                  // constructor

    BSFixedString strEventName;     // 10
    AttackData Data;                // 18
    BGSEquipSlot* pWeaponEquipSlot;     // 50
    BGSEquipSlot* pRequiredEquipSlot;   // 58
};

// src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool FUN_1401317f0(void* apData, uint32_t auiSize);              // GetChunkData
    bool FUN_140131a50(char* apData);                                // GetChunkData (string)
    bool FUN_1406a5300(AttackData& arData);                          // GetChunkDataStructStream<AttackData>
};

// src: PC_PDB_2019 (layout)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

struct NoOpPreviousValueFunctor {
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable>)
struct AttackDataTable {
    bool FUN_1406a54f0(void* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                       const NiPointer<BGSAttackData>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt
    void FUN_1406a65f0();                                                                                // Rehash

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)arKey.pData, 0);
        return uiHash;
    }

    __forceinline void Insert(const BSFixedString& arKey, const NiPointer<BGSAttackData>& arValue)
    {
        const uint32_t uiHash = CalcHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_1406a54f0(pEntries, uiHash, arKey, arValue, functor))
            FUN_1406a65f0();
    }

    uint8_t pad00[0x20];
    void* pEntries;     // 20
};

extern BGSAttackData* DAT_145a01748;    // plastAttackData

// src: PC_PDB_2019 (layout)
class BGSAttackDataMap : public NiRefObject {
public:
    void Load(TESForm* apOwner, TESFile* apFile);

    uint8_t pad10[0x18 - 0x10];
    AttackDataTable AttackDataMap;  // 18
    TESRace* pDefaultDataRace;      // 40
};

// src: PC_PDB_2019 0x1406a3ef0
void BGSAttackDataMap::Load(TESForm* apOwner, TESFile* apFile)
{
    switch (apFile->GetTESChunk()) {
    case CHUNK_ATKD: {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSAttackData), 0, false);
        BGSAttackData* pData = pMemory ? ((BGSAttackData*)pMemory)->FUN_1406a3a20() : 0;
        NiPointer<BGSAttackData> spattackData(pData);
        DAT_145a01748 = pData;
        apFile->FUN_1406a5300(pData->Data);
        apFile->NextChunk();
        apFile->GetTESChunk();
        char pstring[1000];
        apFile->FUN_140131a50(pstring);
        BSFixedString tmp;
        pData->strEventName.FUN_141b41ed0(*tmp.FUN_141b41d40(pstring));
        tmp.FUN_141b41e60();
        AttackDataMap.Insert(pData->strEventName, spattackData);
        if (_InterlockedDecrement(&pData->m_uiRefCount) == 0)
            pData->DeleteThis();
        break;
    }
    case CHUNK_ATKW: {
        uint32_t uiweaponEquipSlot = 0;
        apFile->FUN_1401317f0(&uiweaponEquipSlot, sizeof(uiweaponEquipSlot));
        if (DAT_145a01748)
            DAT_145a01748->pWeaponEquipSlot = (BGSEquipSlot*)(uintptr_t)uiweaponEquipSlot;
        break;
    }
    case CHUNK_ATKS: {
        uint32_t uirequiredEquipSlot = 0;
        apFile->FUN_1401317f0(&uirequiredEquipSlot, sizeof(uirequiredEquipSlot));
        if (DAT_145a01748)
            DAT_145a01748->pRequiredEquipSlot = (BGSEquipSlot*)(uintptr_t)uirequiredEquipSlot;
        break;
    }
    case CHUNK_ATKR: {
        uint32_t uidefaultDataRaceID = 0;
        apFile->FUN_1401317f0(&uidefaultDataRaceID, sizeof(uidefaultDataRaceID));
        if (apOwner && apOwner->cFormType != 0x11)
            pDefaultDataRace = (TESRace*)(uintptr_t)uidefaultDataRaceID;
        break;
    }
    }
}
}   // namespace f4m_1406a3ef0
