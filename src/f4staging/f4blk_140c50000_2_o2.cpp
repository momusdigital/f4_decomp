// src/f4staging/f4blk_140c50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x140c52070
namespace f4m_140c52070 {
class ActiveEffect;

// src: RTTI (slot 23 of ActiveEffect's vtable, shared with 9 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c52070(ActiveEffect* object)
{
}
}   // namespace f4m_140c52070

// @f4 0x140c52080
namespace f4m_140c52080 {
struct Obj {
    char m_pad_0x0[0x84];
    unsigned m_value;
};

unsigned FUN_140c52080(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace f4m_140c52080

// @f4 0x140c52090
namespace f4m_140c52090 {
// FUN_140c52090: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct Object_140c52090 {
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
    void**   data;  // 98
    uint32_t capacity;  // A0
    uint32_t unkA4;  // A4
    uint32_t count;  // A8

    void* FUN_140c52090(uint32_t a_index);
};

void* Object_140c52090::FUN_140c52090(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140c52090

// @f4 0x140c520b0
namespace f4m_140c520b0 {
// FUN_140c520b0: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct Object_140c520b0 {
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
    void**   data;  // 98
    uint32_t capacity;  // A0
    uint32_t unkA4;  // A4
    uint32_t count;  // A8

    void* FUN_140c520b0(uint32_t a_index);
};

void* Object_140c520b0::FUN_140c520b0(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140c520b0

// @f4 0x140c520d0
namespace f4m_140c520d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140c520d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c520d0

// @f4 0x140c520e0
namespace f4m_140c520e0 {
extern "C" void FUN_14074b050(void* object);

// A sorted table of 16-bit ids with one spare slot.  src: reasoned name
struct HandleTable
{
    uint8_t m_auGap00[8];
    uint16_t* m_pIds;       // 0x08
    uint8_t m_auGap10[8];
    uint32_t m_uiCount;     // 0x18
};

// src: reasoned name — returns the first id that the table does not contain.
uint16_t FUN_140c520e0(HandleTable* self)
{
    FUN_14074b050(self);

    uint16_t result = 0;
    uint16_t highest = 0;

    for (uint32_t i = 0; i < self->m_uiCount; ++i)
    {
        if (result != 0)
            break;

        if (self->m_pIds[i] > highest + 1)
            result = highest + 1;
        else
            highest = self->m_pIds[i];
    }

    if (result == 0 && highest < 0xffff)
        result = highest + 1;

    return result;
}
}   // namespace f4m_140c520e0

// @f4 0x140c52170
namespace f4m_140c52170 {
// FUN_140c52170: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140c52170 {
    void FUN_140c52170(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_140c52170::FUN_140c52170(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 2);
}
}   // namespace f4m_140c52170

// @f4 0x140c522f0
namespace f4m_140c522f0 {
class ActiveEffect;

// src: RTTI (slot 22 of ActiveEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c522f0(ActiveEffect* object)
{
}
}   // namespace f4m_140c522f0

// @f4 0x140c52300
namespace f4m_140c52300 {
class ActiveEffect;

// src: RTTI (slot 5 of ActiveEffect's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c52300(ActiveEffect* object)
{
}
}   // namespace f4m_140c52300

// @f4 0x140c52310
namespace f4m_140c52310 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c52310(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c52310

// @f4 0x140c52330
namespace f4m_140c52330 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c52330(void **item);
};

bool HolderStub::FUN_140c52330(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c52330

// @f4 0x140c52370
namespace f4m_140c52370 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c52370(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c52370

// @f4 0x140c52380
namespace f4m_140c52380 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c52380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c52380

// @f4 0x140c523d0
namespace f4m_140c523d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c523d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c523d0

// @f4 0x140c52420
namespace f4m_140c52420 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    int mf0; // +0xf0
    int mf4; // +0xf4
    int mf8; // +0xf8
};

extern unsigned char DAT_142d2d638[];
extern unsigned char DAT_142d2d658[];
extern unsigned char DAT_142d2d758[];
extern unsigned char DAT_142d2d838[];
void FUN_1408216e0(void*);
void FUN_140c62d90(void*, void*, int);
void FUN_141b41ca0(void*);

void* FUN_140c52420(Object* apArg1, void* apArg2, int apArg3)
{
    FUN_140c62d90(apArg1, apArg2, apArg3);
    FUN_1408216e0(&apArg1->m48);
    apArg1->m0 = DAT_142d2d658;
    apArg1->m48 = DAT_142d2d758;
    apArg1->m60 = DAT_142d2d838;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = DAT_142d2d638;
    FUN_141b41ca0(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = apArg2;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = apArg3;
    apArg1->mf8 = 0;
    return apArg1;
}
}   // namespace f4m_140c52420

// @f4 0x140c526a0
namespace f4m_140c526a0 {
struct Actor;
struct MagicItem;

enum CannotCastReason // src: PDB 1.10.155
{
    CannotCast_None = 0
};

extern "C" {
extern unsigned char DAT_143786494[];

void FUN_140c550b0(Actor* actor, unsigned int action);
void FUN_140c66260(void* self, MagicItem* spell);
void FUN_140c66750(void* self);
bool FUN_140db84a0(Actor* actor, int source, bool want);
}

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x58 / 8];
    bool (__fastcall *CheckCast)(void* self, MagicItem* spell, bool dual, MagicItem* unused, CannotCastReason* reason, bool flag);
    void* pad1[1];
    Actor* (__fastcall *GetCasterAsActor)(void* self);
    void* pad2[9];
    bool (__fastcall *GetIsDualCasting)(void* self);
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;      // 0x00
    char pad0[0x20];                   // 0x08
    MagicItem* pCurrentSpell;          // 0x28
    char pad1[0x88];                   // 0x30
    Actor* pCasterActor;               // 0xb8
    char pad2[0x34];                   // 0xc0
    int eCastingSource;                // 0xf4
    unsigned int uiFlags;              // 0xf8
};

// Action recorded for each casting source. // src: PDB 1.10.155
struct SourceActionMap
{
    unsigned int eInterruptAction;     // 0x00
    char pad0[0x0c];                   // 0x04
};

// ActorMagicCaster::RequestCastImpl // src: PDB 1.10.155
void FUN_140c526a0(ActorMagicCaster* self)
{
    ActorMagicCasterVtbl* vtable = self->vtable;
    MagicItem* spell = self->pCurrentSpell;
    CannotCastReason reason = CannotCast_None;
    bool secondaryFlag = false;

    if (!vtable->CheckCast(self, spell, vtable->GetIsDualCasting(self), nullptr, &reason, secondaryFlag))
    {
        int source = self->eCastingSource;
        Actor* caster = self->vtable->GetCasterAsActor(self);
        if ((unsigned int)(source - 3) > 1)
        {
            SourceActionMap* map = (SourceActionMap*)DAT_143786494;
            unsigned int action = map[source].eInterruptAction;
            if (action != 0x18a)
                FUN_140c550b0(caster, action);
        }
        FUN_140c66260(self, nullptr);
        self->uiFlags &= 0xfffffffcu;
    }
    else
    {
        Actor* caster = self->pCasterActor;
        if (caster == nullptr || !FUN_140db84a0(caster, self->eCastingSource, true))
            FUN_140c66750(self);
    }
}
}   // namespace f4m_140c526a0

// @f4 0x140c52780
namespace f4m_140c52780 {
class MagicItem;class NiNode;class TESRace;class bhkWorld;class BGSArtObject;class WeaponEnchantmentController;class BGSArtObjectCloneTask;class BSLight;
namespace MagicSystem{enum CannotCastReason{UnknownReason};enum CastingSource{SourceUnknown=-1};}
enum DEFAULT_OBJECT{NoDefaultObject=394};
namespace SourceActionMap{bool DoAction(TESObjectREFR*,DEFAULT_OBJECT);}
extern DEFAULT_OBJECT DAT_143786488[][4];
template<class T,class A>class BSTArray:public A,public BSTArrayBase{};
template<class T>class NiPointer{public:T* pObject;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer{public:T* pPtr;};
template<unsigned int A,unsigned int B>class BSUntypedPointerHandle{public:unsigned int value;};
template<class T,class H>class BSPointerHandle:public H{};
// src: modding community, CommonLibF4 MagicCaster virtual interface
class MagicCaster{
public:virtual ~MagicCaster();virtual void Unk01();virtual void CastSpellImmediate(MagicItem*,bool,TESObjectREFR*,float,bool,float,Actor*);virtual void Unk03();virtual void Unk04();virtual bool StartChargeImpl();virtual void Unk06();virtual void Unk07();virtual void Unk08();virtual void Unk09();virtual void Unk0A();virtual bool CheckCast(MagicItem*,bool,float*,MagicSystem::CannotCastReason*,bool);virtual TESObjectREFR* GetCasterStatsObject()const;virtual Actor* GetCasterAsActor()const;
 BSTArray<BSSoundHandle,BSTArrayHeapAllocator> hSounds;BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDesiredTarget;MagicItem* pCurrentSpell;unsigned int eState;float fCastingTimer,fCurrentSpellCost,fMagnitudeOverride,fNextTargetUpdate,fProjectileTimer;
 void FinishCast();void StartReady();void InterruptCast(bool);
};
class IAnimationGraphManagerHolder{public:virtual ~IAnimationGraphManagerHolder();};
class BSAnimationGraphManager;class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder:public IAnimationGraphManagerHolder{public:BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;};
template<class E>class BSTEventSink{public:virtual ~BSTEventSink();};struct BSAnimationGraphEvent;
struct RefAttachTechniqueInput{unsigned char attachTechniqueInput[32];TESObjectREFR* pObject;TESRace* pRace;bhkWorld* pHavokWorld;unsigned int uiCollisionGroup;BSFixedString TechniqueSuffix;};
class BGSLoadGameSubBuffer{public:unsigned char Buffer[8];};
class ActorMagicCaster:public MagicCaster,public SimpleAnimationGraphManagerHolder,public BSTEventSink<BSAnimationGraphEvent>{
public:RefAttachTechniqueInput CastingArtData;NiPointer<BGSArtObjectCloneTask> spCloneTask;Actor* pCasterActor;NiNode* pMagicNode;NiPointer<BSLight> spLight;void(*pfInterruptHandler)();BGSLoadGameSubBuffer LoadGameSubBuffer;BGSArtObject* pWaitingForCastingArt;WeaponEnchantmentController* pWeaponEnchantmentController;float fCostCharged;MagicSystem::CastingSource eCastingSource;unsigned int uiFlags;
 virtual bool StartChargeImpl();
};
// src: PC_PDB_2019 0x140c52780
bool ActorMagicCaster::StartChargeImpl(){
 if(!pCurrentSpell){FinishCast();return false;}
 MagicSystem::CastingSource source=eCastingSource;fCostCharged=0;
 Actor* actor=GetCasterAsActor();bool acted=false;
 if(source!=3&&source!=4){DEFAULT_OBJECT action=DAT_143786488[source][0];if(action!=NoDefaultObject)acted=SourceActionMap::DoAction(actor,action);}
 bool shouldInterrupt=!acted;
 if(fCastingTimer<=0){fNextTargetUpdate=0;fCastingTimer=0;StartReady();shouldInterrupt=false;}
 if(shouldInterrupt)InterruptCast(false);
 return acted;
}
}   // namespace f4m_140c52780

// @f4 0x140c52850
namespace f4m_140c52850 {
// src: reasoned layout from this function: the caster's actor (slot 105 gives its state)
class CasterOwnerActor {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual int32_t v105();
};

// src: reasoned layout from this function: 16-byte entries indexed by the caster's slot (the first field an ID)
struct CasterSlotEntry {
    uint32_t id;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};
extern CasterSlotEntry DAT_14378648c[];   // the per-slot table

class MagicItem;

// src: RTTI (.?AVActorMagicCaster@@, a MagicCaster); fields from this function; slot 13 gives the current spell
class ActorMagicCasterView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual MagicItem* v13();

    uint8_t unk08[0x20];
    CasterOwnerActor* actor;   // 28
    uint8_t unk30[0xc4];
    int32_t slot;              // F4
};

void FUN_140c66750(ActorMagicCasterView* caster);   // the step without an actor
void FUN_140c66c10(ActorMagicCasterView* caster);   // the interrupt step
bool FUN_140c550b0(MagicItem* spell, uint32_t id);  // whether the spell continues for the slot's ID

// src: RTTI (slot 6 of ActorMagicCaster's vtable); the function's name is not known. Without an actor runs
// FUN_140c66750; for an actor in state 2, for slots 3 and 4, for a slot whose table ID is 0x18A, or when the current
// spell does not continue, runs FUN_140c66c10.
void FUN_140c52850(ActorMagicCasterView* caster)
{
    if (!caster->actor) {
        FUN_140c66750(caster);
        return;
    }
    if (caster->actor->v105() == 2) {
        FUN_140c66c10(caster);
        return;
    }
    int32_t slot = caster->slot;
    MagicItem* spell = caster->v13();
    uint32_t id;
    if (static_cast<uint32_t>(slot - 3) <= 1 || (id = DAT_14378648c[slot].id) == 0x18a || !FUN_140c550b0(spell, id)) {
        FUN_140c66c10(caster);
    }
}
}   // namespace f4m_140c52850

// @f4 0x140c528f0
namespace f4m_140c528f0 {
class Target;
class Subject;

struct StateInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t startId;
    uint32_t stopId;
};

extern StateInfo DAT_143786488[];

bool FUN_140c550b0(Subject* subject, uint32_t id);

class Controller
{
public:
    virtual ~Controller();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual bool Start(Target* target, bool flag, void* data, uint32_t* result, bool force);
    virtual void Slot12();
    virtual Subject* GetSubject();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual bool GetStartFlag();

    void FUN_140c66750();
    void FUN_140c63910(bool started);
    void FUN_140c66260(bool started);
    void FUN_140c528f0();

    uint8_t pad08[0x20];
    Target* target;
    uint8_t pad30[0xc4];
    int32_t state;
    uint32_t flags;
};

// Starts the controller on its target; reports the state's start or stop id to the subject and records the result.
void Controller::FUN_140c528f0()
{
    Target* current = target;
    if (!current) {
        FUN_140c66750();
        return;
    }
    uint32_t result = 0;
    bool started = Start(current, GetStartFlag(), 0, &result, false);
    int32_t currentState = state;
    if (started) {
        Subject* subject = GetSubject();
        if (currentState == 3 || currentState == 4 || DAT_143786488[currentState].startId == 0x18a ||
            !FUN_140c550b0(subject, DAT_143786488[currentState].startId))
            FUN_140c63910(true);
    } else {
        Subject* subject = GetSubject();
        if (currentState != 3 && currentState != 4 && DAT_143786488[currentState].stopId != 0x18a)
            FUN_140c550b0(subject, DAT_143786488[currentState].stopId);
        FUN_140c66260(false);
        flags &= ~3u;
    }
}
}   // namespace f4m_140c528f0

// @f4 0x140c52b10
namespace f4m_140c52b10 {
// Finishes a cast: when the caster has an actor, tells it to stop casting from this caster's source and to stop
// dual casting; then clears the two low flag bits and the value at +0xF0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    void FUN_140db84a0(uint32_t source, bool casting);   // sets whether the actor casts from a source
    void FUN_140e139b0(bool dualCasting);                 // sets whether the actor dual casts
};

// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();

    unsigned char unknown008[0x40];
};

// src: RTTI (ActorMagicCaster; SimpleAnimationGraphManagerHolder at +0x48, BSTEventSink at +0x60)
class ActorMagicCaster : public MagicCaster
{
public:
    void FUN_140c52b10();

    unsigned char unknown048[0x70];
    Actor* actor;           // 0B8
    unsigned char unknown0C0[0x30];
    float unknown0F0;       // 0F0
    uint32_t source;        // 0F4
    uint32_t flags;         // 0F8
};

void ActorMagicCaster::FUN_140c52b10()
{
    if (actor)
    {
        actor->FUN_140db84a0(source, false);
        actor->FUN_140e139b0(false);
    }
    flags &= ~3u;
    unknown0F0 = 0.0f;
}
}   // namespace f4m_140c52b10

// @f4 0x140c52b60
namespace f4m_140c52b60 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_140c52b60(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c52b60

// @f4 0x140c52b70
namespace f4m_140c52b70 {
class BSFixedString;
const BSFixedString& GetMagicCastingNodeName(uint32_t index);

class NodeLike_140c52b70
{
public:
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual NodeLike_140c52b70* GetNode();
};

class Actor_140c52b70
{
public:
    virtual ~Actor_140c52b70() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
    virtual void d10() {}
    virtual void d11() {}
    virtual void d12() {}
    virtual void d13() {}
    virtual void d14() {}
    virtual void d15() {}
    virtual void d16() {}
    virtual void d17() {}
    virtual void d18() {}
    virtual void d19() {}
    virtual void d20() {}
    virtual void d21() {}
    virtual void d22() {}
    virtual void d23() {}
    virtual void d24() {}
    virtual void d25() {}
    virtual void d26() {}
    virtual void d27() {}
    virtual void d28() {}
    virtual void d29() {}
    virtual void d30() {}
    virtual void d31() {}
    virtual void d32() {}
    virtual void d33() {}
    virtual void d34() {}
    virtual void d35() {}
    virtual void d36() {}
    virtual void d37() {}
    virtual void d38() {}
    virtual void d39() {}
    virtual void d40() {}
    virtual void d41() {}
    virtual void d42() {}
    virtual void d43() {}
    virtual void d44() {}
    virtual void d45() {}
    virtual void d46() {}
    virtual void d47() {}
    virtual void d48() {}
    virtual void d49() {}
    virtual void d50() {}
    virtual void d51() {}
    virtual void d52() {}
    virtual void d53() {}
    virtual void d54() {}
    virtual void d55() {}
    virtual void d56() {}
    virtual void d57() {}
    virtual void d58() {}
    virtual void d59() {}
    virtual void d60() {}
    virtual void d61() {}
    virtual void d62() {}
    virtual void d63() {}
    virtual void d64() {}
    virtual void d65() {}
    virtual void d66() {}
    virtual void d67() {}
    virtual void d68() {}
    virtual void d69() {}
    virtual void d70() {}
    virtual void d71() {}
    virtual void d72() {}
    virtual void d73() {}
    virtual void d74() {}
    virtual void d75() {}
    virtual void d76() {}
    virtual void d77() {}
    virtual void d78() {}
    virtual void d79() {}
    virtual void d80() {}
    virtual void d81() {}
    virtual void d82() {}
    virtual void d83() {}
    virtual void d84() {}
    virtual void d85() {}
    virtual void d86() {}
    virtual void d87() {}
    virtual void d88() {}
    virtual void d89() {}
    virtual void d90() {}
    virtual void d91() {}
    virtual void d92() {}
    virtual void d93() {}
    virtual void d94() {}
    virtual void d95() {}
    virtual void d96() {}
    virtual void d97() {}
    virtual void d98() {}
    virtual void d99() {}
    virtual void d100() {}
    virtual void d101() {}
    virtual void d102() {}
    virtual void d103() {}
    virtual void d104() {}
    virtual void d105() {}
    virtual void d106() {}
    virtual void d107() {}
    virtual void d108() {}
    virtual void d109() {}
    virtual void d110() {}
    virtual void d111() {}
    virtual void d112() {}
    virtual void d113() {}
    virtual void d114() {}
    virtual void d115() {}
    virtual void d116() {}
    virtual void d117() {}
    virtual void d118() {}
    virtual void d119() {}
    virtual void d120() {}
    virtual void d121() {}
    virtual void d122() {}
    virtual void d123() {}
    virtual void d124() {}
    virtual void d125() {}
    virtual void d126() {}
    virtual void d127() {}
    virtual void d128() {}
    virtual void d129() {}
    virtual void d130() {}
    virtual void d131() {}
    virtual void d132() {}
    virtual void d133() {}
    virtual void d134() {}
    virtual void d135() {}
    virtual void d136() {}
    virtual void d137() {}
    virtual void d138() {}
    virtual void* Get458(bool flag);
    virtual NodeLike_140c52b70* Get460();
    virtual bool Get468();
    virtual bool Get470();
};

extern Actor_140c52b70* DAT_1459d6fd0;

NodeLike_140c52b70* FUN_141c93980(void* a, const BSFixedString& name, bool create, bool recurse);

// src: RTTI (class name)
struct ActorMagicCaster
{
    void* vtable;
    char pad[0xb8 - 8];
    Actor_140c52b70* actor;      // 0xb8
    NodeLike_140c52b70* node;    // 0xc0
    char pad2[0xf4 - 0xc8];
    uint32_t index;              // 0xf4

    NodeLike_140c52b70* FUN_140c52b70();
};

NodeLike_140c52b70* ActorMagicCaster::FUN_140c52b70()
{
    if (node)
        return node;
    if (!actor->Get460())
        return 0;
    bool flag;
    if (actor == DAT_1459d6fd0)
        flag = !actor->Get470();
    else
        flag = false;
    const BSFixedString& name = GetMagicCastingNodeName(index);
    bool create = true;
    NodeLike_140c52b70* found = FUN_141c93980(actor->Get458(flag), name, create, create);
    node = found ? found->GetNode() : 0;
    return node;
}
}   // namespace f4m_140c52b70

// @f4 0x140c52c40
namespace f4m_140c52c40 {
// FUN_140c52c40: clears the pointer at +0xC0.
// src: reasoned (name unknown)
struct Object_140c52c40 {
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
    void*    value;  // C0

    void FUN_140c52c40();
};

void Object_140c52c40::FUN_140c52c40()
{
    value = 0;
}
}   // namespace f4m_140c52c40
