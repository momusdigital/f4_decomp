// Functions of game/magic/ReanimateEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ItemList.h"
#include "AIProcess.h"
#include "shared/TESDataHandler.h"
#include "Actor.h"
#include "types/EffectItem.h"
#include "types/ActiveEffect.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c7ab00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReanimateEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReanimateEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReanimateEffect_lambda_3917b636_operator_call

// @f4 0x140c7ab50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_4b841932_operator_call {
// An item whose word at +0xC carries a three-bit state in bits 28 to 30; the word is shared with other threads.
struct StatefulItem
{
	unsigned long long m_word00;
	unsigned int m_word08;
	volatile unsigned int m_flags0C;
};


struct ItemManager
{
	unsigned long long m_word00;
	unsigned long long m_word08;
	unsigned long long m_word10;
	unsigned long long m_word18;
	unsigned long long m_word20;
	unsigned long long m_word28;
	unsigned long long m_word30;
	unsigned long long m_word38;
	unsigned long long m_word40;
	unsigned long long m_word48;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
	unsigned long long m_word68;
	unsigned long long m_word70;
	unsigned long long m_word78;
	unsigned long long m_word80;
	unsigned long long m_word88;
	unsigned long long m_word90;
	unsigned long long m_word98;
	unsigned long long m_wordA0;
	unsigned long long m_wordA8;
	unsigned long long m_wordB0;
	unsigned long long m_wordB8;
	unsigned long long m_wordC0;
	unsigned long long m_wordC8;
	unsigned long long m_wordD0;
	unsigned long long m_wordD8;
	unsigned long long m_wordE0;
	unsigned long long m_wordE8;
	unsigned long long m_wordF0;
	unsigned long long m_wordF8;
	ItemList m_list;
};

extern ItemManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(ItemList* a_list, StatefulItem* a_item);

struct ItemVisitor
{
	bool ReanimateEffect_lambda_4b841932_operator_call(StatefulItem*& a_item);
};

bool ItemVisitor::ReanimateEffect_lambda_4b841932_operator_call(StatefulItem*& aHandle)
{
	StatefulItem* item = aHandle;
	ItemManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
	unsigned int state = item->m_flags0C & 0x70000000;
	if (state == 0x10000000 || state == 0x20000000)
	{
		BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->m_list, item);
		state = item->m_flags0C;
	}
	return true;
}
}   // namespace ns_ReanimateEffect_lambda_4b841932_operator_call

// @f4 0x140c7abb0  game/ai/AIProcess.h:1380
namespace ns_ReanimateEffect_lambda_cad31c96_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReanimateEffect_lambda_cad31c96_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ReanimateEffect_lambda_cad31c96_operator_call

// @f4 0x140c7abe0  game/ai/AIProcess.h:1395
namespace ns_ReanimateEffect_lambda_85aee578_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ReanimateEffect_lambda_85aee578_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ReanimateEffect_lambda_85aee578_operator_call

// @f4 0x140c7ac10  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ReanimateEffect_lambda_347ff46a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c7ac90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReanimateEffect_lambda_8cb51f91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ReanimateEffect_lambda_8cb51f91_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReanimateEffect_lambda_8cb51f91_operator_call

// @f4 0x140c7ad10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReanimateEffect_lambda_cc1d1b7e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReanimateEffect_lambda_cc1d1b7e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReanimateEffect_lambda_cc1d1b7e_operator_call

// @f4 0x140c7ada0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_d9a4ba23_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ReanimateEffect_lambda_d9a4ba23_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ReanimateEffect_lambda_d9a4ba23_operator_call

// @f4 0x140c7adf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_d9a4ba23_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReanimateEffect_lambda_d9a4ba23_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReanimateEffect_lambda_d9a4ba23_helper_func_cdecl

// @f4 0x140c7ae70  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ReanimateEffect_lambda_3aaa7fdf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c7ae90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_3aaa7fdf_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ReanimateEffect_lambda_3aaa7fdf_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ReanimateEffect_lambda_3aaa7fdf_helper_func_cdecl

// @f4 0x140c7aee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_264cb8b7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ReanimateEffect_lambda_264cb8b7_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ReanimateEffect_lambda_264cb8b7_operator_call

// @f4 0x140c7af30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReanimateEffect_lambda_264cb8b7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReanimateEffect_lambda_264cb8b7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ReanimateEffect_lambda_264cb8b7_helper_func_cdecl

// @f4 0x140c7afb0  game/ai/AIProcess.h:1441
namespace ns_ReanimateEffect_lambda_a1af1317_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ReanimateEffect_lambda_a1af1317_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ReanimateEffect_lambda_a1af1317_operator_call

// @f4 0x140c7aff0  game/ai/AIProcess.h:1453
namespace ns_ReanimateEffect_lambda_6f7da447_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ReanimateEffect_lambda_6f7da447_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ReanimateEffect_lambda_6f7da447_operator_call

// @f4 0x140c7b030  game/ai/AIProcess.h:1441
namespace ns_ReanimateEffect_lambda_3384d8be_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ReanimateEffect_lambda_3384d8be_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ReanimateEffect_lambda_3384d8be_operator_call

// @f4 0x140c7b080  game/magic/ReanimateEffect.cpp:60
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x98];
	unsigned char ua0;
	unsigned char ua1;
};

extern void* ReanimateEffect_vftable[];
void CommandEffect_ctor();

Object* ReanimateEffect_ctor(Object* apThis, void*, void*, void*, bool auiArg4)
{
	CommandEffect_ctor();
	apThis->pVtable = ReanimateEffect_vftable;
	apThis->ua0 = 1;
	apThis->ua1 = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}

// @f4 0x140c7b0d0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ReanimateEffect;

void CommandEffect_dtor(ReanimateEffect* object);  // ReanimateEffect's destructor

// src: RTTI (slot 0 of ReanimateEffect's vtable, .?AVReanimateEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReanimateEffect* object, unsigned int flags)
{
    CommandEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x140c7b130  game/magic/ReanimateEffect.cpp:83
namespace ns_ReanimateEffect_CheckTarget {
struct CheckTargetArgs;

struct CheckTargetArgs
{
	unsigned __int64 pTarget;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char MagicUtilities_CanBeReanimated(unsigned __int64);
unsigned short Actor_GetLevel(unsigned __int64);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, CheckTargetArgs*);

unsigned char ReanimateEffect_CheckTarget(CheckTargetArgs* arArgs)
{
	unsigned __int64 v0 = arArgs->pTarget;
	if (v0)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(v0);
	if (targetAsActor)
	{
	unsigned char canBeReanimated = MagicUtilities_CanBeReanimated(targetAsActor);
	if ((unsigned char)canBeReanimated)
	{
	unsigned short level = Actor_GetLevel(targetAsActor);
	unsigned char checkTargetLevelMagnitude = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)level, arArgs);
	if ((unsigned char)checkTargetLevelMagnitude)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_ReanimateEffect_CheckTarget

// @f4 0x140c7b190  game/magic/ReanimateEffect.cpp:187
namespace ns_ReanimateEffect_Finish {
// ReanimateEffect::Finish  // src: PC_PDB_2019 0x140c7b190

struct Actor;

// The reference-count base carried by handle objects.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void Destroy() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

// The parts of an actor's vtable used here: the death check sits at +0x600.
struct ActorVtbl
{
    char pad000[0x600];
    bool (*IsDead)(Actor* apActor, bool abKilledByScript);
};

// The actor fields touched by this function.  // src: CommonLibF4
struct Actor
{
    ActorVtbl* vtable;           // +0x000
    char pad008[0x18];           // +0x008
    NiRefObject handleRefObject; // +0x020
    char pad030[0x104];          // +0x030
    unsigned int stateFlags;     // +0x134
    char pad138[0x1C8];          // +0x138
    AIProcess* pCurrentProcess;  // +0x300
    char pad308[0x7C];           // +0x308
    unsigned int hMyKiller;      // +0x384
    char pad388[0xB4];           // +0x388
    unsigned int flags;          // +0x43C
};

// The object pointer a handle resolves to.  // src: PDB 1.10.155
struct NiPointerActor
{
    Actor* m_pObject;
};

// How an actor is laid out for an instant ragdoll.  // src: PDB 1.10.155
struct RagdollInstantData
{
    void* pTarget;                           // +0x0
    bool bChangeMotionOnAttachments;         // +0x8
    bool bSetUnlockedBoneConstraintsEnabled; // +0x9
    bool bWarnOnFailure;                     // +0xA
};

// The active-effect fields used here.  // src: PDB 1.10.155
struct ReanimateEffect
{
    char pad000[0x84];           // +0x000
    unsigned int uiFlags;        // +0x084
    char pad088[0x10];           // +0x088
    unsigned int hCommandedActor; // +0x098
    char pad09C[0x4];            // +0x09C
    bool bGettingUp;             // +0x0A0
    bool bPermanent;             // +0x0A1

    void Finish();
};


extern "C"
{
    extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(unsigned int* apHandle, Actor** appObject);
    void CommandEffect_Finish(ReanimateEffect* pEffect);
    void Actor_RagdollInstant(Actor* apActor, RagdollInstantData* apData);
    void Actor_Kill(Actor* apActor, Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    void AIProcess_InvalidateReanimateData(AIProcess* pProcess);
}

void ReanimateEffect::Finish()
{
    if (bPermanent)
        return;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
        return;

    Actor* pPrevAttacker = nullptr;
    unsigned int commandedHandle = hCommandedActor;
    NiPointerActor spcommandedActor;
    spcommandedActor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&commandedHandle, &spcommandedActor.m_pObject);
    Actor* pObject = spcommandedActor.m_pObject;

    if (pObject != nullptr)
    {
        bool bForceKill = (uiFlags & 0x80000000u) != 0;
        if (bForceKill || pObject->vtable->IsDead(pObject, false))
        {
            if (bGettingUp)
            {
                if (pObject->pCurrentProcess != nullptr)
                    AIProcess_InvalidateReanimateData(pObject->pCurrentProcess);
                RagdollInstantData data;
                data.pTarget = nullptr;
                data.bSetUnlockedBoneConstraintsEnabled = true;
                data.bWarnOnFailure = true;
                data.bChangeMotionOnAttachments = true;
                Actor_RagdollInstant(pObject, &data);
            }
        }
        else
        {
            bool bHasKiller = (pObject->flags & 0x80000u) != 0;
            if (bHasKiller)
            {
                unsigned int killerHandle = pObject->hMyKiller;
                NiPointerActor spprevAttacker;
                spprevAttacker.m_pObject = nullptr;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&killerHandle, &spprevAttacker.m_pObject);
                pPrevAttacker = spprevAttacker.m_pObject;
                if (pPrevAttacker != nullptr)
                {
                    NiRefObject* pRef = &pPrevAttacker->handleRefObject;
                    if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                        pRef->DeleteThis();
                    pObject = spcommandedActor.m_pObject;
                }
            }
            Actor_Kill(pObject, pPrevAttacker, 0.0f, true, false);
        }
        pObject->stateFlags &= 0xfffffffeu;
    }

    CommandEffect_Finish(this);

    if (pObject != nullptr)
    {
        NiRefObject* pRef = &pObject->handleRefObject;
        if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace ns_ReanimateEffect_Finish

// @f4 0x140c7b310  game/magic/ReanimateEffect.cpp:97
namespace ns_ReanimateEffect_Instantiate {
// src: PC_PDB_2019 0x140c7b310 (ReanimateEffect::Instantiate, Game/Magic/ReanimateEffect.cpp)

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class MagicItem;

// src: PC_PDB_2019 (ActiveEffect, reduced)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory);
};

// src: PC_PDB_2019 (CommandEffect, 160 bytes)
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();

    char unk008[0xa0 - 0x8];
};

// src: PC_PDB_2019 (ReanimateEffect, 168 bytes)
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(false)
    {
    }
    virtual ~ReanimateEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    bool bGettingUp;  // a0
    bool bPermanent;  // a1
};

ActiveEffect* ReanimateEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextScope scope(0x5c);
    return new ReanimateEffect(apCaster, apSpell, apEffect);
}
}   // namespace ns_ReanimateEffect_Instantiate

// @f4 0x140c7b3e0  game/magic/ReanimateEffect.cpp:109
namespace ns_ReanimateEffect_InstantiatePermanent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class MagicItem;


// src: RTTI.
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    char pad98[0xa0 - 0x98];
};

// src: RTTI.
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(true) {}
    static ActiveEffect* InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    bool bGettingUp;        // 0xa0
    bool bPermanent;        // 0xa1
};

// src: PC_PDB_2019 0x140c7b3e0
ActiveEffect* ReanimateEffect::InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext scope(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0xa8, 0, false);
    return memory ? new (memory) ReanimateEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace ns_ReanimateEffect_InstantiatePermanent

// @f4 0x140c7b4b0  game/magic/ReanimateEffect.cpp:127
namespace ns_ReanimateEffect_LoadGame {
// Loads the effect: reads the byte at +0xA0, then loads as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer)
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);   // reads data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);   // the command effect's own LoadGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown008[0x98];
    bool bGettingUp;   // 0A0
};

void ReanimateEffect::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bGettingUp, 1, 1);
    CommandEffect::LoadGame(apLoadGameBuffer);
}
}   // namespace ns_ReanimateEffect_LoadGame

// @f4 0x140c7b510  game/magic/ReanimateEffect.cpp:118
namespace ns_ReanimateEffect_SaveGame {
// Saves the effect: the byte at +0xA0, then as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);   // the command effect's own SaveGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);   // SaveGame

    unsigned char unknown008[0x98];
    bool bGettingUp;   // 0A0
};

void ReanimateEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(bGettingUp);
    CommandEffect::SaveGame(apSaveGameBuffer);
}
}   // namespace ns_ReanimateEffect_SaveGame

// @f4 0x140c7b5b0  game/magic/ReanimateEffect.cpp:135
namespace ns_ReanimateEffect_ShouldDispelOnDeath {
// Whether the effect is dispelled when its target dies: not while the byte at +0xA0 is set, otherwise as any active effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    bool ShouldDispelOnDeath() const;   // the active effect's own test

};

// src: RTTI (ReanimateEffect)
class ReanimateEffect : public ActiveEffect
{
public:
    bool ShouldDispelOnDeath() const;

    unsigned char unknown008[0x98];
    bool bGettingUp;   // 0A0
};

bool ReanimateEffect::ShouldDispelOnDeath() const
{
    return !bGettingUp && ActiveEffect::ShouldDispelOnDeath();
}
}   // namespace ns_ReanimateEffect_ShouldDispelOnDeath

// @f4 0x142a97b10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ReanimateEffect {
extern float DEG_1_ReanimateEffect;
extern float real_41700000;
extern float DEG_15_ReanimateEffect;

void init_DEG_15_ReanimateEffect()
{
	DEG_15_ReanimateEffect = real_41700000 * DEG_1_ReanimateEffect;
}
}   // namespace ns_init_DEG_15_ReanimateEffect

// @f4 0x142a97b30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ReanimateEffect {
extern float DEG_TO_RAD_ReanimateEffect;
extern float DEG_1_ReanimateEffect;

void init_DEG_1_ReanimateEffect()
{
    DEG_1_ReanimateEffect = DEG_TO_RAD_ReanimateEffect;
}
}   // namespace ns_init_DEG_1_ReanimateEffect

// @f4 0x142a97b50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ReanimateEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ReanimateEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ReanimateEffect, 0);
}

// @f4 0x142a97b60  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ReanimateEffect;
extern float fBS2HkScaleSC_ReanimateEffect;

float init_bhkConvert_fBS2HkScaleSC_ReanimateEffect()
{
    fBS2HkScaleSC_ReanimateEffect = 1.0f / fHk2BSScaleSC_ReanimateEffect;
    return 1.0f / fHk2BSScaleSC_ReanimateEffect;
}

// @f4 0x142a97b80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReanimateEffect {
extern float DEG_15_ReanimateEffect;
extern float fMaxAngleToConsiderForwardC_ReanimateEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ReanimateEffect()
{
    fMaxAngleToConsiderForwardC_ReanimateEffect = DEG_15_ReanimateEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReanimateEffect

// @f4 0x142a97ba0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReanimateEffect {
extern float DEG_15_ReanimateEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReanimateEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReanimateEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReanimateEffect = DEG_15_ReanimateEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ReanimateEffect

// @f4 0x142a97bc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ReanimateEffect {
extern float DEG_1_ReanimateEffect;
extern float fSmallAngleS_ReanimateEffect;

void init_Movement_Constants_fSmallAngleS_ReanimateEffect()
{
    fSmallAngleS_ReanimateEffect = DEG_1_ReanimateEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ReanimateEffect

// @f4 0x142a97be0  bspathfinding/MovementDefines.h:208
extern float DEG_1_ReanimateEffect;
extern float fSmallAngleSpeedS_ReanimateEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ReanimateEffect()
{
    fSmallAngleSpeedS_ReanimateEffect = DEG_1_ReanimateEffect;
}

// @f4 0x142a97c00  game/magic/ReanimateEffect.cpp:238
namespace ns_init_permanentReanimateRegistrar {
extern unsigned char permanentReanimateRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ReanimateEffect_CheckTarget();
void ReanimateEffect_InstantiatePermanent();

void init_permanentReanimateRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(permanentReanimateRegistrar, EffectArchetypes::PERMANENT_REANIMATE, ReanimateEffect_InstantiatePermanent, 0, ReanimateEffect_CheckTarget);
}
}   // namespace ns_init_permanentReanimateRegistrar

// @f4 0x142a97c30  game/magic/ReanimateEffect.cpp:237
namespace ns_init_reanimateRegistrar {
extern unsigned char reanimateRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ReanimateEffect_CheckTarget();
void ReanimateEffect_Instantiate();

void init_reanimateRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(reanimateRegistrar, EffectArchetypes::REANIMATE, ReanimateEffect_Instantiate, 0, ReanimateEffect_CheckTarget);
}
}   // namespace ns_init_reanimateRegistrar

// @f4 0x142a97c60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ReanimateEffect {
extern float fBS2HkScaleSC_ReanimateEffect;
extern float vBS2HkScaleSC_ReanimateEffect;
extern float vBS2HkScaleSC_m128_f32_1_ReanimateEffect;
extern float vBS2HkScaleSC_m128_f32_2_ReanimateEffect;

void init_bhkConvert_vBS2HkScaleSC_ReanimateEffect()
{
	vBS2HkScaleSC_ReanimateEffect = fBS2HkScaleSC_ReanimateEffect;
	vBS2HkScaleSC_m128_f32_1_ReanimateEffect = fBS2HkScaleSC_ReanimateEffect;
	vBS2HkScaleSC_m128_f32_2_ReanimateEffect = fBS2HkScaleSC_ReanimateEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ReanimateEffect

// @f4 0x142a97c90  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ReanimateEffect;
extern float vHk2BSScaleSC_ReanimateEffect;
extern float vHk2BSScaleSC_m128_f32_1_ReanimateEffect;
extern float vHk2BSScaleSC_m128_f32_2_ReanimateEffect;

void init_bhkConvert_vHk2BSScaleSC_ReanimateEffect()
{
	vHk2BSScaleSC_ReanimateEffect = fHk2BSScaleSC_ReanimateEffect;
	vHk2BSScaleSC_m128_f32_1_ReanimateEffect = fHk2BSScaleSC_ReanimateEffect;
	vHk2BSScaleSC_m128_f32_2_ReanimateEffect = fHk2BSScaleSC_ReanimateEffect;
}

// @f4 0x142bd5c40
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
