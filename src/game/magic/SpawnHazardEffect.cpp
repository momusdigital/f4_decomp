// Functions of game/magic/SpawnHazardEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/EffectItem.h"
#include "types/ActiveEffect.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140d57540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpawnHazardEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SpawnHazardEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SpawnHazardEffect_lambda_3917b636_operator_call

// @f4 0x140d57590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SpawnHazardEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_SpawnHazardEffect_lambda_4b841932_operator_call

// @f4 0x140d575f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpawnHazardEffect_lambda_fbdc0466_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SpawnHazardEffect_lambda_fbdc0466_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SpawnHazardEffect_lambda_fbdc0466_operator_call

// @f4 0x140d57670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpawnHazardEffect_lambda_2a064219_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SpawnHazardEffect_lambda_2a064219_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SpawnHazardEffect_lambda_2a064219_operator_call

// @f4 0x140d576f0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SpawnHazardEffect_lambda_5dd25053_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140d57780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_e9183c9d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SpawnHazardEffect_lambda_e9183c9d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SpawnHazardEffect_lambda_e9183c9d_operator_call

// @f4 0x140d577a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_e9183c9d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool SpawnHazardEffect_lambda_e9183c9d_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_SpawnHazardEffect_lambda_e9183c9d_helper_func_cdecl

// @f4 0x140d577f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_441cc7a7_operator_call {
struct ResourceCache {
    void* dispatch;
};

struct ResourceManager {
    uint8_t cacheHeader[0x100];
    ResourceCache cache;
};

struct ResourceEntry
{
    const void* dispatch;
    uint32_t resourceId;
    volatile long stateAndReferences;
};

struct ResourceHandle
{
    ResourceEntry* entry;
};

struct ResourceVisitor;
extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceCache* cache, ResourceEntry* entry);

bool SpawnHazardEffect_lambda_441cc7a7_operator_call(ResourceVisitor* visitor, const ResourceHandle& aHandle)
{
    ResourceEntry* entry = aHandle.entry;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = entry->stateAndReferences & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->cache, entry);
        static_cast<void>(entry->stateAndReferences);
    }
    return true;
}
}   // namespace ns_SpawnHazardEffect_lambda_441cc7a7_operator_call

// @f4 0x140d57840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_441cc7a7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpawnHazardEffect_lambda_441cc7a7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SpawnHazardEffect_lambda_441cc7a7_helper_func_cdecl

// @f4 0x140d578a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_12215d00_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpawnHazardEffect_lambda_12215d00_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SpawnHazardEffect_lambda_12215d00_operator_call

// @f4 0x140d578f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpawnHazardEffect_lambda_12215d00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpawnHazardEffect_lambda_12215d00_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SpawnHazardEffect_lambda_12215d00_helper_func_cdecl

// @f4 0x140d57950  game/magic/SpawnHazardEffect.cpp:56
namespace ns_SpawnHazardEffect_ctor {
class MagicItem;
struct ActorCause;

extern "C" {
extern const unsigned char SpawnHazardEffect_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
}

void ActiveEffect_ctor(void* effect, Actor* caster, MagicItem* spell, EffectItem* item);
void MemoryManager_UpdateInitState(unsigned char* state, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* pool, size_t size, unsigned alignment, bool aligned);
ActorCause* ActorCause_ctor_Actor(void* memory, Actor* actor);
void ActorCause_DecRefCount(ActorCause* cause);

struct ActorCause {
    char pad[0x14];
    long iRefCount;
};

struct ActorVtable {
    char pad[0x328];
    void (*SetActorCause)(Actor*, ActorCause*);
    ActorCause* (*GetActorCause)(Actor*);
};

class SpawnHazardEffect {
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    const void* vftable;
    char base[0x90];
    ActorCause* spActorCause;
    unsigned int hHazard;
};

// src: PC_PDB_2019 0x140d57950
SpawnHazardEffect::SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ActiveEffect_ctor(this, apCaster, apSpell, apEffect);
    vftable = SpawnHazardEffect_vftable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    spActorCause = 0;
    hHazard = 0;

    if (!apCaster)
        return;

    ActorCause* cause = (*(ActorVtable**)apCaster)->GetActorCause(apCaster);
    if (!cause) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        cause = memory ? ActorCause_ctor_Actor(memory, apCaster) : 0;
        (*(ActorVtable**)apCaster)->SetActorCause(apCaster, cause);
    }

    ActorCause* oldCause = spActorCause;
    if (oldCause != cause) {
        if (cause)
            _InterlockedIncrement(&cause->iRefCount);
        spActorCause = cause;
        if (oldCause)
            ActorCause_DecRefCount(oldCause);
    }
}
}   // namespace ns_SpawnHazardEffect_ctor

// @f4 0x140d57a50  game/magic/SpawnHazardEffect.cpp:72
void ActorCause_DecRefCount(char*);
void ActiveEffect_dtor(char*);
extern char SpawnHazardEffect_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SpawnHazardEffect_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = SpawnHazardEffect_vftable;
    char* value1 = *reinterpret_cast<char**>((self + 0x98));
    if (value1 != 0) {
        *reinterpret_cast<char**>((self + 0x98)) = 0;
        ActorCause_DecRefCount(value1);
    }
    char* value4 = *reinterpret_cast<char**>((self + 0x98));
    if (value4 != 0) {
        ActorCause_DecRefCount(value4);
    }
    ActiveEffect_dtor(self);
}

// @f4 0x140d57aa0
namespace ns_SpawnHazardEffect_scalar_deleting_dtor {
struct SpawnHazardEffect;

class ActorCause;
struct SpawnHazardEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    ActorCause* spActorCause; // +0x98
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SpawnHazardEffect_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ActorCause_DecRefCount(void*);
void* ActiveEffect_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SpawnHazardEffect_scalar_deleting_dtor(SpawnHazardEffect* apArg1, int apArg2)
{
    apArg1->m0 = SpawnHazardEffect_vftable;
    if (apArg1->spActorCause != 0)
    {
        void* value = apArg1->spActorCause;
        apArg1->spActorCause = 0;
        ActorCause_DecRefCount(value);
    }
    if (apArg1->spActorCause != 0)
    {
        ActorCause_DecRefCount(apArg1->spActorCause);
    }
    ActiveEffect_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SpawnHazardEffect_scalar_deleting_dtor

// @f4 0x140d57bb0  game/magic/SpawnHazardEffect.cpp:90
namespace ns_SpawnHazardEffect_HandleQueuedStart {
// Handles a queued start: spawns the hazard unless bit 18 of the effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (SpawnHazardEffect)
class SpawnHazardEffect : public ActiveEffect
{
public:
    void HandleQueuedStart();
    void SpawnHazard();   // spawns the hazard
};

void SpawnHazardEffect::HandleQueuedStart()
{
    if (!IsFlagSet(18))
        SpawnHazard();
}
}   // namespace ns_SpawnHazardEffect_HandleQueuedStart

// @f4 0x140d57bd0  game/magic/SpawnHazardEffect.cpp:45
namespace ns_SpawnHazardEffect_Instantiate {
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
class SpawnHazardEffect : public ActiveEffect
{
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    char pad98[0xa8 - 0x98];
};

// src: PC_PDB_2019 0x140d57bd0
ActiveEffect* SpawnHazardEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext scope(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0xa8, 0, false);
    return memory ? new (memory) SpawnHazardEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace ns_SpawnHazardEffect_Instantiate

// @f4 0x140d57c80  game/magic/SpawnHazardEffect.cpp:97
namespace ns_SpawnHazardEffect_SpawnHazard {
class ActorCause;
class BGSHazard;
class TESObjectCELL;
class MagicItem;
class EffectSetting;
class NiNode;
class TESBoundObject;
struct AddTargetData;

extern const NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject) {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = BSUntypedPointerHandle_21_5_hNull;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};






class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Hazard : public TESObjectREFR {
public:
    static Hazard* Spawn(const struct SpawnData& arData);
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
};


class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSKeywordForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class ActorValueInfo;

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        uint32_t uiFlags;
        uint32_t uiUnknown04;
        BGSHazard* pHazard;
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
        uint64_t uiUnknown20;
        uint64_t uiUnknown28;
        uint64_t uiUnknown30;
        uint64_t uiUnknown38;
        uint64_t uiUnknown40;
        uint64_t uiUnknown48;
        uint64_t uiUnknown50;
        uint64_t uiUnknown58;
        int32_t eArchetype;
        uint32_t uiUnknown64;
        ActorValueInfo* pPrimaryActorValue;
        uint64_t uiUnknown70;
        uint64_t uiUnknown78;
        uint64_t uiUnknown80;
        ActorValueInfo* pSecondaryActorValue;
        uint64_t uiUnknown90;
        uint64_t uiUnknown98;
        uint64_t uiUnknownA0;
        uint64_t uiUnknownA8;
        uint64_t uiUnknownB0;
        float fHazardScale;
    };

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
};

struct SpawnData {
    SpawnData()
        : fDuration(0.0f)
        , fRadius(0.0f)
        , fMagnitude(0.0f)
        , bMustSpawn(true)
        , bPersistent(false)
    {
        ImpactNormal.x = NiPoint3_ZERO.x;
        ImpactNormal.y = NiPoint3_ZERO.y;
        ImpactNormal.z = NiPoint3_ZERO.z;
        ForwardVector.x = NiPoint3_ZERO.x;
        ForwardVector.y = NiPoint3_ZERO.y;
        ForwardVector.z = NiPoint3_ZERO.z;
    }

    void SetLocation(const NiPoint3& arLoc) {
        Location.x = arLoc.x;
        Location.y = arLoc.y;
        Location.z = arLoc.z;
    }

    void InheritAndScale(MagicItem* apSpell, EffectSetting* apEffectSetting, bool abFlag, float afScale);

    BGSHazard* pHazard;
    TESObjectCELL* pCell;
    NiPoint3 Location;
    NiPoint3 ImpactNormal;
    NiPoint3 ForwardVector;
    ActorCause* pActorCause;
    float fDuration;
    float fRadius;
    float fMagnitude;
    bool bMustSpawn;
    bool bPersistent;
    bool bIgnoreRadiusCheck;
};

class EffectItem {
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    EffectSetting* pEffectSetting;
};


class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};


class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<class Actor> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    int32_t eConditionStatus;
    uint16_t usUniqueID;
    int32_t eCastingSource;
};

class SpawnHazardEffect : public ActiveEffect {
public:
    void SpawnHazard();

    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<Hazard> hHazard;
};

// src: PC_PDB_2019 0x140d57c80
void SpawnHazardEffect::SpawnHazard() {
    TESObjectREFR* pTargetRef = pTarget->GetTargetStatsObject();
    BGSHazard* pHazard = QEffectSetting()->data.pHazard;
    if (pHazard && pTargetRef && pTargetRef->pParentCell) {
        SpawnData spawnData;
        spawnData.pHazard = pHazard;
        spawnData.pCell = pTargetRef->pParentCell;
        spawnData.SetLocation(pTargetRef->data.Location);
        spawnData.pActorCause = spActorCause;
        spawnData.bIgnoreRadiusCheck = true;
        spawnData.fMagnitude = GetMagnitude();
        float fScale = QEffectSetting()->data.fHazardScale;
        bool bDualCast = (uiFlags & 0x1000) != 0;
        MagicItem* pItem = pSpell;
        spawnData.InheritAndScale(pItem, QEffectSetting(), bDualCast, fScale);
        hHazard = BSPointerHandleManagerInterface<Hazard, HandleManager>::GetHandle(Hazard::Spawn(spawnData));
    }
}
}   // namespace ns_SpawnHazardEffect_SpawnHazard

// @f4 0x140d57e30  game/magic/SpawnHazardEffect.cpp:78
namespace ns_SpawnHazardEffect_Start {
struct SpawnHazardEffect;
class MagicTarget;
struct Result1;

struct SpawnHazardEffect
{
	char pad00[0x58];
	MagicTarget* pTarget;
};

class MagicTarget
{

public:
	virtual void V0();
	virtual void AddTarget();
	virtual unsigned __int64 GetTargetStatsObject();
};

struct Result1
{
	char pad00[0x78];
	unsigned __int64 u78;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
Result1* ActiveEffect_QEffectSetting(SpawnHazardEffect*);
void TaskQueueInterface_QueueActiveEffectStart(unsigned __int64, SpawnHazardEffect*);
void ActiveEffect_Dispel(SpawnHazardEffect*, unsigned char);

void SpawnHazardEffect_Start(SpawnHazardEffect* apThis)
{
	unsigned __int64 r0 = apThis->pTarget->GetTargetStatsObject();
	unsigned __int64 v0 = r0;
	Result1* effectSetting = ActiveEffect_QEffectSetting(apThis);
	if (effectSetting->u78)
	{
	if (v0)
	{
	TaskQueueInterface_QueueActiveEffectStart(TaskQueueInterface_pInstance, apThis);
	return;
	}
	}
	ActiveEffect_Dispel(apThis, 1);
}
}   // namespace ns_SpawnHazardEffect_Start

// @f4 0x142aa3c10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SpawnHazardEffect {
extern float DEG_1_SpawnHazardEffect;
extern float real_41700000;
extern float DEG_15_SpawnHazardEffect;

void init_DEG_15_SpawnHazardEffect()
{
	DEG_15_SpawnHazardEffect = real_41700000 * DEG_1_SpawnHazardEffect;
}
}   // namespace ns_init_DEG_15_SpawnHazardEffect

// @f4 0x142aa3c30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SpawnHazardEffect {
extern float DEG_TO_RAD_SpawnHazardEffect;
extern float DEG_1_SpawnHazardEffect;

void init_DEG_1_SpawnHazardEffect()
{
    DEG_1_SpawnHazardEffect = DEG_TO_RAD_SpawnHazardEffect;
}
}   // namespace ns_init_DEG_1_SpawnHazardEffect

// @f4 0x142aa3c50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SpawnHazardEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SpawnHazardEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SpawnHazardEffect, 0);
}

// @f4 0x142aa3c60  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_SpawnHazardEffect;
extern float fBS2HkScaleSC_SpawnHazardEffect;

float init_bhkConvert_fBS2HkScaleSC_SpawnHazardEffect()
{
    fBS2HkScaleSC_SpawnHazardEffect = 1.0f / fHk2BSScaleSC_SpawnHazardEffect;
    return 1.0f / fHk2BSScaleSC_SpawnHazardEffect;
}

// @f4 0x142aa3c80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpawnHazardEffect {
extern float DEG_15_SpawnHazardEffect;
extern float fMaxAngleToConsiderForwardC_SpawnHazardEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SpawnHazardEffect()
{
    fMaxAngleToConsiderForwardC_SpawnHazardEffect = DEG_15_SpawnHazardEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpawnHazardEffect

// @f4 0x142aa3ca0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SpawnHazardEffect {
extern float DEG_1_SpawnHazardEffect;
extern float fSmallAngleS_SpawnHazardEffect;

void init_Movement_Constants_fSmallAngleS_SpawnHazardEffect()
{
    fSmallAngleS_SpawnHazardEffect = DEG_1_SpawnHazardEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SpawnHazardEffect

// @f4 0x142aa3cc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpawnHazardEffect {
extern float DEG_1_SpawnHazardEffect;
extern float fSmallAngleSpeedS_SpawnHazardEffect;

void init_Movement_Constants_fSmallAngleSpeedS_SpawnHazardEffect()
{
    fSmallAngleSpeedS_SpawnHazardEffect = DEG_1_SpawnHazardEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpawnHazardEffect

// @f4 0x142aa3ce0  game/magic/SpawnHazardEffect.cpp:141
extern unsigned char spawnHazardRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);
void SpawnHazardEffect_Instantiate();

void init_spawnHazardRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(spawnHazardRegistrar, EffectArchetypes::SPAWN_HAZARD, SpawnHazardEffect_Instantiate, 0, 0);
}

// @f4 0x142aa3d10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SpawnHazardEffect {
extern float fBS2HkScaleSC_SpawnHazardEffect;
extern float vBS2HkScaleSC_SpawnHazardEffect;
extern float vBS2HkScaleSC_m128_f32_1_SpawnHazardEffect;
extern float vBS2HkScaleSC_m128_f32_2_SpawnHazardEffect;

void init_bhkConvert_vBS2HkScaleSC_SpawnHazardEffect()
{
	vBS2HkScaleSC_SpawnHazardEffect = fBS2HkScaleSC_SpawnHazardEffect;
	vBS2HkScaleSC_m128_f32_1_SpawnHazardEffect = fBS2HkScaleSC_SpawnHazardEffect;
	vBS2HkScaleSC_m128_f32_2_SpawnHazardEffect = fBS2HkScaleSC_SpawnHazardEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SpawnHazardEffect

// @f4 0x142aa3d40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SpawnHazardEffect {
extern float fHk2BSScaleSC_SpawnHazardEffect;
extern float vHk2BSScaleSC_SpawnHazardEffect;
extern float vHk2BSScaleSC_m128_f32_1_SpawnHazardEffect;
extern float vHk2BSScaleSC_m128_f32_2_SpawnHazardEffect;

void init_bhkConvert_vHk2BSScaleSC_SpawnHazardEffect()
{
	vHk2BSScaleSC_SpawnHazardEffect = fHk2BSScaleSC_SpawnHazardEffect;
	vHk2BSScaleSC_m128_f32_1_SpawnHazardEffect = fHk2BSScaleSC_SpawnHazardEffect;
	vHk2BSScaleSC_m128_f32_2_SpawnHazardEffect = fHk2BSScaleSC_SpawnHazardEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SpawnHazardEffect

// @f4 0x142bdc660
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpawnHazardEffect()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
