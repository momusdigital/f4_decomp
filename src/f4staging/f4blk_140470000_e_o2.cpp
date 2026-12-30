// src/f4staging/f4blk_140470000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14047e1e0
namespace f4m_14047e1e0 {
// addr: 0x14047e1e0
// src: reasoned

extern void FUN_141b10930(void* lock);
extern void FUN_141b10bf0(void* lock);
extern void* FUN_140080680(void* list, uint8_t type);
extern void FUN_141b10830(uint32_t* crc, uint64_t key, uint32_t seed);
extern bool FUN_1404849f0(void* table, void* entries, uint32_t crc, const uint64_t* key, void* out);
extern bool FUN_140043ea0(void* list, uint8_t type);

struct ReadGuard_14047e1e0
{
    void* lock;
};

struct ExtraSet_14047e1e0
{
    char pad00[0x20];
    uint32_t unk20;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad2C;
    uint64_t unk30;
    uint64_t unk38;
    void* entries;
};

struct ExtraList_14047e1e0
{
    uint64_t unk00;
    char extras[0x18];
    char lock[0x8];
};

struct Owner_14047e1e0
{
    char pad000[0x100];
    ExtraList_14047e1e0* extraList;
};

void FUN_14047e1e0(Owner_14047e1e0* owner, const uint64_t* key)
{
    ExtraSet_14047e1e0* extra;
    {
        ExtraList_14047e1e0* list = owner->extraList;
        ReadGuard_14047e1e0 guard;
        guard.lock = list->lock;
        FUN_141b10930(guard.lock);
        extra = (ExtraSet_14047e1e0*)FUN_140080680(list->extras, 0xcf);
        if (guard.lock)
            FUN_141b10bf0(guard.lock);
    }
    if (extra)
    {
        uint32_t crc;
        bool out;
        FUN_141b10830(&crc, *key, 0);
        if (FUN_1404849f0((char*)extra + 0x20, extra->entries, crc, key, &out))
        {
            if (extra->capacity - extra->freeCount == 0)
                FUN_140043ea0(owner->extraList, 0xcf);
        }
    }
}
}   // namespace f4m_14047e1e0

// @f4 0x14047e380
namespace f4m_14047e380 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;
class NiAVObject;
class BGSSoundKeywordMapping;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (ExtraRefWeaponSounds: the sound mapping at 0x18, the two fire sound handles at 0x20 and 0x28)
class ExtraRefWeaponSounds
{
public:
    char cExtraData[0x18];
    const BGSSoundKeywordMapping* pSoundMapping;   // 0x18
    BSSoundHandle kFireSound;                      // 0x20
    BSSoundHandle kFireSound2D;                    // 0x28
};

enum
{
    EXTRA_REF_WEAPON_SOUNDS = 0xd2,
};

namespace TESAudio
{
    void PlayWeaponFireSounds(const BGSSoundKeywordMapping& arMapping, NiAVObject& arObject, BSSoundHandle& arSound, BSSoundHandle& arSound2D) throw();
}

class TESObjectREFR;

ExtraRefWeaponSounds* FUN_140483370(TESObjectREFR& arRef) throw();   // SetupWeaponSounds (anonymous namespace): adds the sounds extra data

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    void PlayWeaponFireSounds();
    // The weapon sounds kept in the extra data, read under the list's lock.
    ExtraRefWeaponSounds* GetWeaponSounds() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return reinterpret_cast<ExtraRefWeaponSounds*>(pList->kList.GetExtraData(EXTRA_REF_WEAPON_SOUNDS));
    }

    char cRefData[0x100 - 0x08];
    ExtraDataList* spExtraList;          // 0x100
};

// Plays the weapon fire sounds kept with the reference, setting them up first if needed.
// src: PC_PDB_2019 0x14047e380
void TESObjectREFR::PlayWeaponFireSounds()
{
    ExtraRefWeaponSounds* pSounds = GetWeaponSounds();
    if (!pSounds)
        pSounds = FUN_140483370(*this);
    NiAVObject* p3D = Get3D();
    if (pSounds && p3D)
        TESAudio::PlayWeaponFireSounds(*pSounds->pSoundMapping, *p3D, pSounds->kFireSound, pSounds->kFireSound2D);
}
}   // namespace f4m_14047e380

// @f4 0x14047e560
namespace f4m_14047e560 {
extern const float DAT_142c4b7a8;

class ActorValueOwner {
public:
    virtual void v00();
    virtual float GetActorValue(void* info);
};

struct ActorValues {
    uint8_t unk00[0xd8];
    void* health;
};
ActorValues* FUN_14006b1f0();

struct TESForm {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01b[0x3d];
    ActorValueOwner valueOwner;
    uint8_t unk060[0x80];
    void* baseForm;
    uint8_t unk0e8[0x18];
    void* extraList;
    uint8_t unk108[0x28];
    uint32_t flags;
};

float FUN_14008b2b0(void* extraList, void* baseForm);

// Returns the reference's health.
float FUN_14047e560(TESForm* form) {
    TESForm* actor = form->formType == 0x41 ? form : 0;
    if (actor) {
        if ((actor->flags & 0x1e0000) == 0xe0000) {
            return DAT_142c4b7a8;
        }
        void* health = FUN_14006b1f0()->health;
        return actor->valueOwner.GetActorValue(health);
    }
    return FUN_14008b2b0(form->extraList, form->baseForm);
}
}   // namespace f4m_14047e560

// @f4 0x14047e5d0
namespace f4m_14047e5d0 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

void FUN_140086e60(unsigned __int64, unsigned __int64, float);

void FUN_14047e5d0(Object* apThis, float afArg1)
{
	FUN_140086e60(apThis->u100, apThis->ue0, afArg1);
}
}   // namespace f4m_14047e5d0

// @f4 0x14047e5f0
namespace f4m_14047e5f0 {
// FUN_14047e5f0: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047e5f0 {
    uint64_t unk00;  // 00

    void FUN_14008b320();
};

struct Object_14047e5f0 {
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
    Inner_14047e5f0* inner;  // 100

    void FUN_14047e5f0();
};

void Object_14047e5f0::FUN_14047e5f0()
{
    inner->FUN_14008b320();
}
}   // namespace f4m_14047e5f0

// @f4 0x14047e770
#pragma push_macro("ExtraDataList_14047e770")
#pragma push_macro("FormTypeBits_14047e770")
#pragma push_macro("LOADED_REF_DATA_14047e770")
#pragma push_macro("TESForm_14047e770")
#pragma push_macro("TESObjectREFR_14047e770")
namespace f4m_14047e770 {
// addr: 0x14047e770
// src: public symbol name, PC_PDB_2019 0x14047e770
// TESObjectREFR::SetRadius: stores a radius on the reference extra data and loaded data.

#define FormTypeBits_14047e770 FormTypeBits
#define TESForm_14047e770 TESForm
#define LOADED_REF_DATA_14047e770 LOADED_REF_DATA
#define ExtraDataList_14047e770 ExtraDataList
#define TESObjectREFR_14047e770 TESObjectREFR

struct FormTypeBits_14047e770
{
    unsigned int reserved : 16;
    unsigned int kind : 8;
    unsigned int rest : 8;
};

struct TESForm_14047e770
{
    char          padding0[0x10];
    unsigned int  formFlags;
    char          padding14[4];
    FormTypeBits_14047e770  typeBits;
    char          padding1c[0x130];
    unsigned int  cellRadiusValue;
};

struct LOADED_REF_DATA_14047e770
{
    char  padding0[0x1c];
    float radius;
};

struct ExtraDataList_14047e770
{
    void SetRadius(float afVal);
};

extern TESForm_14047e770* DAT_1459d6f30;
extern int      DAT_143730328;
extern float    DAT_142c4b194;

struct TESObjectREFR_14047e770
{
    char              padding0[0x10];
    unsigned int      formFlags;
    char              padding14[0xcc];
    TESForm_14047e770*          parentForm;
    char              paddinge8[8];
    LOADED_REF_DATA_14047e770*  loadedData;
    char              paddingf8[8];
    ExtraDataList_14047e770*    extraList;

    bool IsMarker() const;
};


void FUN_14047e770(TESObjectREFR_14047e770* self, float afVal)
{
    float radius = 0.0f;

    if (self->IsMarker() && ((unsigned char)(self->formFlags >> 13) & 1))
        radius = afVal;

    TESForm_14047e770* pParent = self->parentForm;
    switch (pParent->typeBits.kind)
    {
    case 0x22:
    {
        float cellRadius = (float)pParent->cellRadiusValue;
        bool same;
        if (cellRadius > afVal)
            same = !((cellRadius - afVal) >= DAT_142c4b194);
        else
            same = !((afVal - cellRadius) >= DAT_142c4b194);
        if (!same)
            radius = afVal - cellRadius;
        break;
    }
    case 0x24:
        if (pParent == DAT_1459d6f30)
        {
            radius = afVal;
            float worldRadius = (float)DAT_143730328;
            bool same;
            if (worldRadius > afVal)
                same = !((worldRadius - afVal) >= DAT_142c4b194);
            else
                same = !((afVal - worldRadius) >= DAT_142c4b194);
            if (same)
                radius = 0.0f;
        }
        break;
    }

    self->extraList->SetRadius(radius);
    if (self->loadedData)
        self->loadedData->radius = radius;
}
}   // namespace f4m_14047e770
#pragma pop_macro("ExtraDataList_14047e770")
#pragma pop_macro("FormTypeBits_14047e770")
#pragma pop_macro("LOADED_REF_DATA_14047e770")
#pragma pop_macro("TESForm_14047e770")
#pragma pop_macro("TESObjectREFR_14047e770")

// @f4 0x14047e870
namespace f4m_14047e870 {
// Looks a value up on the owner.  src: traced callee
extern "C" float FUN_140092430(void* p);

// The effect object.  src: reasoned name
struct EffectObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;     // +0x1a
    uint8_t m_pad01b[0x141];
    float m_fField15c;      // +0x15c
};

// The owner.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad000[0xe0];
    EffectObject* m_pField0e0;   // +0xe0
    uint8_t m_pad0e8[0x18];
    void* m_pField100;           // +0x100
};

// Returns the object's base value plus the looked-up contribution.  src: reasoned name
float FUN_14047e870(EffectOwner* self)
{
    EffectObject* object = self->m_pField0e0;
    float result = 0.0f;

    if (object->m_ucKind1a == 0x22)
    {
        result = object->m_fField15c;
        result += FUN_140092430(self->m_pField100);
    }

    return result;
}
}   // namespace f4m_14047e870

// @f4 0x14047ea70
namespace f4m_14047ea70 {
struct FUN_14047ea70_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct FUN_14047ea70_Data;
float FUN_140092ac0(FUN_14047ea70_Data* data);

// Reasoned: the value of the data at 0x100 when the form at 0xe0 is of type 0x22, else 0.
struct FUN_14047ea70_Object
{
    float FUN_14047ea70() const;

    uint8_t             unk00[0xe0];
    FUN_14047ea70_Form* form;   // 0xe0
    uint8_t             unkE8[0x18];
    FUN_14047ea70_Data* data;   // 0x100
};

float FUN_14047ea70_Object::FUN_14047ea70() const
{
    if (form->formType == 0x22)
        return FUN_140092ac0(data);
    return 0.0f;
}
}   // namespace f4m_14047ea70

// @f4 0x14047eaa0
namespace f4m_14047eaa0 {
struct Tag {};

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t kind;
};

struct Owner
{
    uint8_t pad0[0xe0];
    Object* object;
    uint8_t pade8[0x18];
    void* target;
};

void FUN_1400928c0(void*);

void FUN_14047eaa0(Owner* owner, Tag)
{
    if (owner->object->kind == 0x22)
    {
        FUN_1400928c0(owner->target);
    }
}
}   // namespace f4m_14047eaa0

// @f4 0x14047ebc0
namespace f4m_14047ebc0 {
// addr: 0x14047ebc0
// src: reasoned from the PC_PDB_2019 name TESObjectREFR::GetTimeLeft at 0x14047ebc0

struct BSExtraData14047ebc0
{
    char pad00[0x18];
    float timeLeft;
};

struct BSReadWriteLock14047ebc0
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct ReadLockGuard14047ebc0
{
    BSReadWriteLock14047ebc0* lock;
};

struct ExtraDataList14047ebc0
{
    char pad00[0x08];
    char baseList[0x18];
    BSReadWriteLock14047ebc0 lock;
};

struct TESBoundObject14047ebc0
{
    char pad000[0x1a];
    uint8_t formType;
    char pad01b[0x148 - 0x1b];
    int32_t timeLeft;
};

struct TESObjectREFR14047ebc0
{
    char pad000[0xe0];
    TESBoundObject14047ebc0* objectReference;
    char pad0e8[0x100 - 0xe8];
    ExtraDataList14047ebc0* extraList;
};

void FUN_141b10930(BSReadWriteLock14047ebc0* lock);
void FUN_141b10bf0(BSReadWriteLock14047ebc0* lock);
BSExtraData14047ebc0* FUN_140080680(void* baseList, uint8_t type);

// Returns the time left stored on the reference, or the base object's default time.
float FUN_14047ebc0(TESObjectREFR14047ebc0* self)
{
    float result = -1.0f;
    if (self->objectReference->formType == 0x22) {
        TESBoundObject14047ebc0* base = self->objectReference;
        if (base) {
            ExtraDataList14047ebc0* list = self->extraList;
            BSExtraData14047ebc0* extra;
            {
                ReadLockGuard14047ebc0 guard = { &list->lock };
                FUN_141b10930(guard.lock);
                extra = FUN_140080680(list->baseList, 0x27);
                if (guard.lock)
                    FUN_141b10bf0(guard.lock);
            }
            if (extra)
                result = extra->timeLeft;
            else
                result = (float)base->timeLeft;
        }
    }
    return result;
}
}   // namespace f4m_14047ebc0

// @f4 0x14047ed20
namespace f4m_14047ed20 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

unsigned __int64 FUN_14008b010(unsigned __int64);
void FUN_14008af70(unsigned __int64);

void FUN_14047ed20(Object* apThis)
{
	unsigned __int64 r0 = FUN_14008b010(apThis->u100);
	if (!r0)
	{
	unsigned __int64 v0 = r0;
	FUN_14008af70(apThis->u100);
	return;
	}
}
}   // namespace f4m_14047ed20

// @f4 0x14047ed60
namespace f4m_14047ed60 {
// FUN_14047ed60: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ed60 {
    uint64_t unk00;  // 00

    void FUN_14008b010();
};

struct Object_14047ed60 {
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
    Inner_14047ed60* inner;  // 100

    void FUN_14047ed60();
};

void Object_14047ed60::FUN_14047ed60()
{
    inner->FUN_14008b010();
}
}   // namespace f4m_14047ed60

// @f4 0x14047ed80
namespace f4m_14047ed80 {
// FUN_14047ed80: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ed80 {
    uint64_t unk00;  // 00

    void FUN_14008af70();
};

struct Object_14047ed80 {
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
    Inner_14047ed80* inner;  // 100

    void FUN_14047ed80();
};

void Object_14047ed80::FUN_14047ed80()
{
    inner->FUN_14008af70();
}
}   // namespace f4m_14047ed80

// @f4 0x14047eda0
namespace f4m_14047eda0 {
struct HandleRefObject_14047eda0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct ExtraDataList_14047eda0;

struct Form_14047eda0
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x20 - 0x1b];
    void* owner;                      // 0x20
};

struct ExtraHandle_14047eda0
{
    char pad00[8];
    uint32_t handle;                  // 0x08
};

struct TESObjectREFR_14047eda0
{
    char pad00[0x1a];
    uint8_t formType;                                // 0x1a
    char pad1b[0x20 - 0x1b];
    HandleRefObject_14047eda0 handleRefObject;       // 0x20
    char pad30[0xb8 - 0x30];
    void* parentCell;                                // 0xb8
    char padc0[0xe0 - 0xc0];
    Form_14047eda0* baseForm;                        // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList_14047eda0* extraList;              // 0x100
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_14047eda0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void* FUN_14008afa0(ExtraDataList_14047eda0* list);
ExtraHandle_14047eda0* FUN_14008aee0(ExtraDataList_14047eda0* list);
Form_14047eda0* FUN_14047f420(TESObjectREFR_14047eda0* ref);
void* FUN_1403b3220(void* cell);
extern Form_14047eda0* DAT_1459d6470;

static TESObjectREFR_14047eda0* LookupRef(uint32_t handle)
{
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&handle, sp);
    return sp.ptr;
}

void* FUN_14047eda0(TESObjectREFR_14047eda0* self)
{
    void* result = FUN_14008afa0(self->extraList);
    TESObjectREFR_14047eda0* actor = self->formType == 0x41 ? self : 0;
    if (actor)
        return result;
    if (!result)
    {
        ExtraHandle_14047eda0* extra = FUN_14008aee0(self->extraList);
        if (extra)
        {
            TESObjectREFR_14047eda0* ref = LookupRef(extra->handle);
            if (ref)
            {
                result = FUN_14008afa0(ref->extraList);
                HandleRefObject_14047eda0* o = &ref->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        if (!result)
        {
            Form_14047eda0* base = self->baseForm;
            if (!(base && (base->formType == 0x2a || base->formType == 0x37)))
            {
                uint8_t type = base->formType;
                if (!(type == 0x1b || type == 0x20 || type == 0x31))
                {
                    Form_14047eda0* form = FUN_14047f420(self);
                    if (form && form != DAT_1459d6470)
                        result = form->owner;
                    if (!result && self->parentCell)
                        result = FUN_1403b3220(self->parentCell);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14047eda0

// @f4 0x14047eed0
namespace f4m_14047eed0 {
// addr: 0x14047eed0
// src: reasoned; PC_PDB_2019 0x14047eed0 (TESObjectREFR::GetOwnershipGlobal); RTTI (BSHandleRefObject)

struct TESGlobal_14047eed0;
struct TESObjectCELL_14047eed0;
struct DoorTeleportData_14047eed0;

struct BSHandleRefObject_14047eed0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

struct TESObjectREFR_14047eed0
{
    char pad00[0x20];
    BSHandleRefObject_14047eed0 handleRefObject;   // 0x20
    char pad30[0x88];
    TESObjectCELL_14047eed0* pParentCell;          // 0xb8
    char padc0[0x40];
    void* extraList;                               // 0x100
};

template <class T>
struct NiPointer_14047eed0
{
    T* m_pObject;

    ~NiPointer_14047eed0() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14047eed0* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t DAT_1438cce04;

TESGlobal_14047eed0* FUN_14008b160(void* extraList) throw();
DoorTeleportData_14047eed0* FUN_14008aee0(void* extraList) throw();
bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_14047eed0** out) throw();
void FUN_140486670(DoorTeleportData_14047eed0* teleport, TESObjectREFR_14047eed0** out) throw();
TESGlobal_14047eed0* FUN_1403b3290(TESObjectCELL_14047eed0* cell) throw();

TESGlobal_14047eed0* FUN_14047eed0(TESObjectREFR_14047eed0* refr)
{
    TESGlobal_14047eed0* global = FUN_14008b160(refr->extraList);
    if (!global)
    {
        {
            DoorTeleportData_14047eed0* teleport = FUN_14008aee0(refr->extraList);
            uint32_t handle = DAT_1438cce04;
            TESObjectREFR_14047eed0* linked = 0;
            FUN_14000ac90(&handle, &linked);
            FUN_140486670(teleport, &linked);
            NiPointer_14047eed0<TESObjectREFR_14047eed0> spdoor;
            spdoor.m_pObject = linked;
            if (spdoor.m_pObject)
                global = FUN_14008b160(spdoor.m_pObject->extraList);
        }
        if (!global && refr->pParentCell)
            global = FUN_1403b3290(refr->pParentCell);
    }
    return global;
}
}   // namespace f4m_14047eed0

// @f4 0x14047efb0
namespace f4m_14047efb0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class DoorTeleportData;
class HandleManager;
class TESObjectREFR;
class TESObjectCELL;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    int GetRank() const throw();
    DoorTeleportData* GetTeleport() const throw();
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

__declspec(noalias) bool FUN_14000ac90(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
__declspec(noalias) void GetLinkedDoorFromTeleportData(DoorTeleportData* apTeleport, ObjectRefSmartPointer& arspdoor) throw();

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

// src: PC_PDB_2019 (BGSEncounterZone: its owner rank at 0x30)
class BGSEncounterZone
{
public:
    char cData00[0x30];
    signed char cOwnerRank;   // 0x30
};

extern BGSEncounterZone* DAT_1459d6470;   // the default encounter zone

// src: PC_PDB_2019 (TESObjectCELL::GetOwnershipRank)
class TESObjectCELL
{
public:
    int GetOwnershipRank() throw();
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    __declspec(noalias) virtual bool AddChange(int aiChangeFlags) throw();   // slot 13 (+0x68)

    int GetOwnershipRank();
    BGSEncounterZone* GetEncounterZone() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;           // 0xb8
    char cReferenceDataC0[0x100 - 0xc0];
    ExtraDataList* pExtraList;            // 0x100
};

// The reference's ownership rank: its own, else that of the door it links to, its encounter zone or its cell (0 when
// none has one).
// src: PC_PDB_2019 0x14047efb0
int TESObjectREFR::GetOwnershipRank()
{
    int iRank = pExtraList->GetRank();
    if (iRank == -1)
    {
        DoorTeleportData* pTeleport = pExtraList->GetTeleport();
        BSPointerHandle<TESObjectREFR> hDoor = DAT_1438cce04;
        ObjectRefSmartPointer spdoor;
        FUN_14000ac90(hDoor, spdoor);
        GetLinkedDoorFromTeleportData(pTeleport, spdoor);
        if (spdoor)
            iRank = spdoor->pExtraList->GetRank();
    }
    if (iRank == -1)
    {
        BGSEncounterZone* pZone = GetEncounterZone();
        if (pZone && pZone != DAT_1459d6470)
            iRank = pZone->cOwnerRank;
        if (iRank == -1)
        {
            if (pParentCell)
                iRank = pParentCell->GetOwnershipRank();
            if (iRank == -1)
                iRank = 0;
        }
    }
    return iRank;
}
}   // namespace f4m_14047efb0
