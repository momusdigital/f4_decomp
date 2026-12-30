// Functions of game/ai/combat/ChainExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/TESObjectWEAP.h"
#include "BSTEventSink.h"
#include "shared/BGSObjectInstanceT.h"
#include "MemoryManager.h"
#include "types/Projectile.h"

// @f4 0x140d20090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChainExplosion_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ChainExplosion_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ChainExplosion_lambda_3917b636_operator_call

// @f4 0x140d200e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChainExplosion_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ChainExplosion_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ChainExplosion_lambda_4b841932_operator_call

// @f4 0x140d204a0  game/ai/combat/ChainExplosion.cpp:108
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void Explosion_Manager_Add(void*, void*);

void ChainExplosion_Initialize(void* apArg1)
{
    Explosion_Manager_Add(BSTSingletonSDMBase_pinstanceS_Explosion, apArg1);
}

// @f4 0x140d20770  game/ai/combat/ChainExplosion.cpp:428
namespace ns_ChainExplosion_LoadGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


class BGSProjectile;
class MagicItem;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;

// src: PC_PDB_2019
class Explosion
{
public:
    virtual ~Explosion();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad008[0x600 - 0x008];
};

struct BeamProjectileImpactEvent;



// src: PC_PDB_2019
namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
    };
}

// src: PC_PDB_2019
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 NextProjectileOrigin;                                  // 608
    BSTArray<ActorHandle, BSTArrayHeapAllocator> hPastTargetsA;     // 618
    ActorHandle hCurrentTarget;                                     // 630
    ProjectileHandle hProjectile;                                   // 634
    BGSProjectile* pOriginalProjectileBase;                         // 638
    MagicItem* pSpell;                                              // 640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                 // 648
    MagicSystem::CastingSource eCastingSource;                      // 658
    float fTimer;                                                   // 65c
    float fEffectiveness;                                           // 660
    float fProjectilePower;                                         // 664
    bool bWaiting;                                                  // 668
};

// src: PC_PDB_2019 0x140d20770
void ChainExplosion::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5d);
    Explosion::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveness, sizeof(fEffectiveness), sizeof(fEffectiveness));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&bWaiting, sizeof(bWaiting), sizeof(bWaiting));
    apLoadGameBuffer->LoadDataEndian(&fProjectilePower, sizeof(fProjectilePower), sizeof(fProjectilePower));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
    apLoadGameBuffer->LoadFormID(hProjectile);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<ActorHandle, BSTArrayHeapAllocator>& targets = hPastTargetsA;
    targets.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apLoadGameBuffer->LoadFormID(targets[i]);
    scope.Restore();
}
}   // namespace ns_ChainExplosion_LoadGame

// @f4 0x140d208a0  game/ai/combat/ChainExplosion.cpp:446
void Explosion_InitLoadGame();

void ChainExplosion_InitLoadGame(void)
{
    Explosion_InitLoadGame();
    return;
}

// @f4 0x140d208b0  game/ai/combat/ChainExplosion.cpp:453
void Explosion_FinishLoadGame();

void ChainExplosion_FinishLoadGame(void)
{
    Explosion_FinishLoadGame();
    return;
}

// @f4 0x140d208c0  game/ai/combat/ChainExplosion.cpp:460
namespace ns_ChainExplosion_Revert {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21,5>::hNull.iBits  // src: PDB 1.10.155

// Thread-local marker at .tls + 0x9c0: the load state of the form being reverted.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class BGSLoadFormBuffer;

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>: the actors this explosion already hit.
// src: PDB 1.10.155
struct PastTargetArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Deallocate() { allocator.Deallocate(); }
};

// ChainExplosion, virtual function slot 21.  // src: RTTI
struct ChainExplosion
{
    char pad_0000[0x618];                  // Explosion base object
    PastTargetArray hPastTargetsA;         // 0x618
    unsigned int hCurrentTarget;           // 0x630
    unsigned int hProjectile;              // 0x634
    char pad_0638[0x65c - 0x638];
    float fTimer;                          // 0x65c
    float fEffectiveness;                  // 0x660
    float fProjectilePower;                // 0x664
    bool bWaiting;                         // 0x668

    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);  // ChainExplosion::Revert  // src: PDB 1.10.155
};

// Remembers the thread-local revert marker and sets the new one.  // src: reasoned
struct RevertState
{
    int saved;

    RevertState(int aState) : saved(etMemContextS) { etMemContextS = aState; }
};

void Explosion_Revert(ChainExplosion* apThis, BGSLoadFormBuffer* apLoadGameBuffer);  // Explosion::Revert  // src: PDB 1.10.155

// ChainExplosion::Revert  // src: PDB 1.10.155
void ChainExplosion::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    PastTargetArray* pTargets = &hPastTargetsA;
    RevertState state(0x5d);

    Explosion_Revert(this, apLoadGameBuffer);

    if (pTargets->allocator.data != nullptr)
    {
        pTargets->Deallocate();
        pTargets->base.size = 0;
    }

    unsigned int& rTarget = hCurrentTarget;
    unsigned int& rProjectile = hProjectile;
    rTarget = BSUntypedPointerHandle_21_5_hNull;
    rProjectile = BSUntypedPointerHandle_21_5_hNull;
    fTimer = 0.0f;
    fEffectiveness = 1.0f;
    fProjectilePower = 1.0f;
    bWaiting = false;

    etMemContextS = state.saved;
}
}   // namespace ns_ChainExplosion_Revert

// @f4 0x140d20ab0  game/ai/combat/ChainExplosion.cpp:475
namespace ns_ChainExplosion_FindTargets {
class ChainExplosion;

// src: RTTI (slot 200 of ChainExplosion's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ChainExplosion_FindTargets(ChainExplosion* object)
{
}
}   // namespace ns_ChainExplosion_FindTargets

// @f4 0x140d20e50  game/ai/combat/ChainExplosion.cpp:402
namespace ns_ChainExplosion_SetCurrentTarget {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Actor* reference);

// Remembers the references it is handed, one handle each.  src: reasoned name
class ChainExplosion {
public:
    uint8_t unk0000[0x618];   // 0x000, fields this function does not touch
    HandleArray hPastTargetsA;      // 0x618
    uint32_t hCurrentTarget;   // 0x630
public:
    void SetCurrentTarget(Actor* reference);
};

void ChainExplosion::SetCurrentTarget(Actor* apTarget)
{
    uint32_t handle;
    if (apTarget != 0 && (apTarget->m_uiRefCount & 0x3FF) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&resolved, apTarget);
        handle = resolved;
    }

    hCurrentTarget = handle;
    if (handle != BSUntypedPointerHandle_21_5_hNull)
    {
        HandleArray* array = &hPastTargetsA;
        HeapAllocatorFunctor allocator(array);
        uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(array->data) + index;
            if (slot)
                *slot = hCurrentTarget;
        }
    }
}
}   // namespace ns_ChainExplosion_SetCurrentTarget

// @f4 0x140d21240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChainExplosion_lambda_c94c8a41_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ChainExplosion_lambda_c94c8a41_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ChainExplosion_lambda_c94c8a41_operator_call

// @f4 0x140d212c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChainExplosion_lambda_41d2a338_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ChainExplosion_lambda_41d2a338_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ChainExplosion_lambda_41d2a338_operator_call

// @f4 0x140d21350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChainExplosion_lambda_96ff5686_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ChainExplosion_lambda_96ff5686_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ChainExplosion_lambda_96ff5686_operator_call

// @f4 0x140d213a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChainExplosion_lambda_96ff5686_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ChainExplosion_lambda_96ff5686_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ChainExplosion_lambda_96ff5686_helper_func_cdecl

// @f4 0x140d21420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChainExplosion_lambda_98aadadc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ChainExplosion_lambda_98aadadc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ChainExplosion_lambda_98aadadc_operator_call

// @f4 0x140d21440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChainExplosion_lambda_98aadadc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ChainExplosion_lambda_98aadadc_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ChainExplosion_lambda_98aadadc_helper_func_cdecl

// @f4 0x140d214a0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BeamProjectileImpactEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140d214f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BeamProjectileImpactEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BeamProjectileImpactEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BeamProjectileImpactEvent

// @f4 0x140d21540  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BeamProjectileImpactEvent_ArrayEqualFunctor {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent>*, BSTEventSink<BeamProjectileImpactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBeamProjectileImpactEventEqualFunctor {
    bool operator()(const BSTEventSinkBeamProjectileImpactEvent* a, const BSTEventSinkBeamProjectileImpactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& arArray, BSTEventSinkBeamProjectileImpactEvent*& arValue, BSTEventSinkBeamProjectileImpactEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBeamProjectileImpactEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BeamProjectileImpactEvent_ArrayEqualFunctor

// @f4 0x140d215a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BeamProjectileImpactEvent {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& arArray, BSTEventSinkBeamProjectileImpactEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBeamProjectileImpactEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BeamProjectileImpactEvent

// @f4 0x140d21600  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_Projectile {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a Projectile; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_Projectile(Reader* reader, Projectile** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<Projectile*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Projectile

// @f4 0x140d21660  game/savegame/buffers/BGSLoadGameBuffer.h:136
namespace ns_BGSLoadGameBuffer_LoadFormID_Projectile_BSUntypedPointerHandle_21_5 {

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char Projectile_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_21_5_hNull_address;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_Projectile_BSUntypedPointerHandle_21_5(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    TESObjectREFR* ref = (TESObjectREFR*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, TESForm_RTTI_Type_Descriptor, Projectile_RTTI_Type_Descriptor, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_21_5_hNull_address;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Projectile_BSUntypedPointerHandle_21_5

// @f4 0x140d21700  game/savegame/buffers/BGSSaveGameBuffer.h:139
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct LocalBSHandleRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct LocalHazard {
    char pad00[0x20];
    LocalBSHandleRefObject handleRefObject; // 0x20
};

struct LocalBGSSaveGameBuffer;

__declspec(noalias) bool BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(uint32_t* handle, LocalHazard** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* buffer, const LocalHazard* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_Projectile_BSUntypedPointerHandle_21_5(LocalBGSSaveGameBuffer* buffer, uint32_t* handle, uint32_t flags)
{
    LocalHazard* hazard = 0;
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(handle, &hazard);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, hazard, flags);
    if (hazard)
    {
        LocalBSHandleRefObject* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}

// @f4 0x140d217b0  game/ai/combat/Explosion.h:111
namespace ns_ConcreteExplosionFactory_ChainExplosion_1_ctor {
void IExplosionFactory_RegisterFactory(uint8_t kind, void* object);
extern char ConcreteExplosionFactory_ChainExplosion_1_vftable[];

// src: reasoned name (a constructor body written out: stores the vtable ConcreteExplosionFactory_ChainExplosion_1_vftable, then registers the object with
// IExplosionFactory_RegisterFactory under kind 1).
void** ConcreteExplosionFactory_ChainExplosion_1_ctor(void** object)
{
    object[0] = ConcreteExplosionFactory_ChainExplosion_1_vftable;
    IExplosionFactory_RegisterFactory(1, object);
    return object;
}
}   // namespace ns_ConcreteExplosionFactory_ChainExplosion_1_ctor

// @f4 0x140d21820  game/ai/combat/Explosion.h:118
namespace ns_ConcreteExplosionFactory_ChainExplosion_1_dtor {
uint64_t IExplosionFactory_UnregisterFactory(uint8_t);
uint64_t IExplosionFactory_dtor(uint64_t);

extern unsigned char ConcreteExplosionFactory_ChainExplosion_1_vftable[];

uint64_t ConcreteExplosionFactory_ChainExplosion_1_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteExplosionFactory_ChainExplosion_1_vftable);
    IExplosionFactory_UnregisterFactory(1);
    return IExplosionFactory_dtor(self);
}
}   // namespace ns_ConcreteExplosionFactory_ChainExplosion_1_dtor

// @f4 0x140d21900
namespace ns_BSTEventSink_BeamProjectileImpactEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BeamProjectileImpactEvent;

// src: RTTI (BSTEventSink<BeamProjectileImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BeamProjectileImpactEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BeamProjectileImpactEvent>::BSTEventSink_BeamProjectileImpactEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BeamProjectileImpactEvent_scalar_deleting_dtor

// @f4 0x140d21950
namespace ns_ConcreteExplosionFactory_ChainExplosion_1_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ConcreteExplosionFactory_ChainExplosion_1_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* IExplosionFactory_dtor(void*);
void* IExplosionFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteExplosionFactory_ChainExplosion_1_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteExplosionFactory_ChainExplosion_1_vftable;
    IExplosionFactory_UnregisterFactory(1, apArg2);
    IExplosionFactory_dtor(apArg1);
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
}   // namespace ns_ConcreteExplosionFactory_ChainExplosion_1_scalar_deleting_dtor

// @f4 0x140d219c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ProcessLists_GetActorsFilter_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorTargetCheck_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = ProcessLists_GetActorsFilter_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140d21a10
namespace ns_ChainExplosion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ChainExplosion_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* ChainExplosion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ChainExplosion_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_ChainExplosion_scalar_deleting_dtor

// @f4 0x140d21a70
namespace ns_IExplosionFactory_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IExplosionFactory_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IExplosionFactory_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IExplosionFactory_dtor(apArg1, apArg2);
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
}   // namespace ns_IExplosionFactory_scalar_deleting_dtor

// @f4 0x140d21ad0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BeamProjectileImpactEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BeamProjectileImpactEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BeamProjectileImpactEvent

// @f4 0x140d21b30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BeamProjectileImpactEvent {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBeamProjectileImpactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BeamProjectileImpactEvent

// @f4 0x140d21b70  game/ai/combat/Explosion.h:126
namespace ns_ConcreteExplosionFactory_ChainExplosion_1_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void ChainExplosion_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteExplosionFactory_ChainExplosion_1_Create(void*, void* arData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 1648, 16, true);
    if (result != 0) {
        ChainExplosion_ctor(result, arData);
    }
}
}   // namespace ns_ConcreteExplosionFactory_ChainExplosion_1_Create

// @f4 0x140d21bd0  bsmain/bspointerhandlemanager.h:269
namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle {
struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Projectile {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Projectile* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140d21bd0
BSPointerHandle __fastcall CreateHandle(Projectile* apPtr) {
    BSPointerHandle outHandle;
    if (apPtr) {
        outHandle = GetHandle(apPtr);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apPtr);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apPtr->kRefObj);
                    apPtr->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle

// @f4 0x140d21dc0  bsmain/bspointerhandlemanager.h:534
namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull_address;
extern "C" void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(void* self);

struct Param {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* BSPointerHandleManagerInterface_Projectile_HandleManager_GetHandle(uint32_t* self, Param* apPtr)
{
    if (apPtr != nullptr && (apPtr->unk28 & 0x3FF) == 0) {
        *self = BSUntypedPointerHandle_21_5_hNull_address;
        return self;
    }
    BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(self);
    return self;
}
}   // namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetHandle

// @f4 0x140d22040  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BeamProjectileImpactEvent {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBeamProjectileImpactEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BeamProjectileImpactEvent

// @f4 0x140d220b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BeamProjectileImpactEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BeamProjectileImpactEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BeamProjectileImpactEvent_RegisterSink

// @f4 0x140d22260  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BeamProjectileImpactEvent {
void BSTArray_RemoveFast_BeamProjectileImpactEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BeamProjectileImpactEvent

// @f4 0x140d22300  bscore/bstevent.h:166
namespace ns_BSTEventSource_BeamProjectileImpactEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BeamProjectileImpactEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BeamProjectileImpactEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BeamProjectileImpactEvent_UnregisterSink

// @f4 0x142a9ec10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ChainExplosion {
extern float DEG_1_ChainExplosion;
extern float real_41700000;
extern float DEG_15_ChainExplosion;

void init_DEG_15_ChainExplosion()
{
	DEG_15_ChainExplosion = real_41700000 * DEG_1_ChainExplosion;
}
}   // namespace ns_init_DEG_15_ChainExplosion

// @f4 0x142a9ec30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ChainExplosion {
extern float DEG_TO_RAD_ChainExplosion;
extern float DEG_1_ChainExplosion;

void init_DEG_1_ChainExplosion()
{
    DEG_1_ChainExplosion = DEG_TO_RAD_ChainExplosion;
}
}   // namespace ns_init_DEG_1_ChainExplosion

// @f4 0x142a9ec50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ChainExplosion[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ChainExplosion()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ChainExplosion, 0);
}

// @f4 0x142a9ecc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ChainExplosion {
extern float fHk2BSScaleSC_ChainExplosion;
extern float fBS2HkScaleSC_ChainExplosion;

float init_bhkConvert_fBS2HkScaleSC_ChainExplosion()
{
    fBS2HkScaleSC_ChainExplosion = 1.0f / fHk2BSScaleSC_ChainExplosion;
    return 1.0f / fHk2BSScaleSC_ChainExplosion;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ChainExplosion

// @f4 0x142a9ece0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ChainExplosion {
extern float DEG_15_ChainExplosion;
extern float fMaxAngleToConsiderForwardC_ChainExplosion;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ChainExplosion()
{
    fMaxAngleToConsiderForwardC_ChainExplosion = DEG_15_ChainExplosion;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ChainExplosion

// @f4 0x142a9ed00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ChainExplosion {
extern float DEG_1_ChainExplosion;
extern float fSmallAngleS_ChainExplosion;

void init_Movement_Constants_fSmallAngleS_ChainExplosion()
{
    fSmallAngleS_ChainExplosion = DEG_1_ChainExplosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ChainExplosion

// @f4 0x142a9ed20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ChainExplosion {
extern float DEG_1_ChainExplosion;
extern float fSmallAngleSpeedS_ChainExplosion;

void init_Movement_Constants_fSmallAngleSpeedS_ChainExplosion()
{
    fSmallAngleSpeedS_ChainExplosion = DEG_1_ChainExplosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ChainExplosion

// @f4 0x142a9ed40  game/ai/combat/ChainExplosion.cpp:49
namespace ns_init_sDefaultChainExplosionFactory {
extern unsigned char sDefaultChainExplosionFactory[];
void IExplosionFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDefaultChainExplosionFactory();

void init_sDefaultChainExplosionFactory()
{
    IExplosionFactory_RegisterFactory(1, sDefaultChainExplosionFactory);
    atexit_atonexit(atexit_sDefaultChainExplosionFactory);
}
}   // namespace ns_init_sDefaultChainExplosionFactory

// @f4 0x142a9ed70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ChainExplosion {
struct UniformFloatVector {
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_ChainExplosion;
extern UniformFloatVector vBS2HkScaleSC_ChainExplosion;

// src: reasoned name from initializing all three global vector components from one scale.
void InitializeUniformGlobalVector()
{
    const float scale = fBS2HkScaleSC_ChainExplosion;
    vBS2HkScaleSC_ChainExplosion.x = scale;
    vBS2HkScaleSC_ChainExplosion.y = scale;
    vBS2HkScaleSC_ChainExplosion.z = scale;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ChainExplosion

// @f4 0x142a9eda0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ChainExplosion {
extern float fHk2BSScaleSC_ChainExplosion;
extern float vHk2BSScaleSC_ChainExplosion;
extern float vHk2BSScaleSC_m128_f32_1_ChainExplosion;
extern float vHk2BSScaleSC_m128_f32_2_ChainExplosion;

void init_bhkConvert_vHk2BSScaleSC_ChainExplosion()
{
	vHk2BSScaleSC_ChainExplosion = fHk2BSScaleSC_ChainExplosion;
	vHk2BSScaleSC_m128_f32_1_ChainExplosion = fHk2BSScaleSC_ChainExplosion;
	vHk2BSScaleSC_m128_f32_2_ChainExplosion = fHk2BSScaleSC_ChainExplosion;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ChainExplosion

// @f4 0x142bd9410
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

// @f4 0x142bd94e0
namespace ns_atexit_sDefaultChainExplosionFactory {
extern unsigned char ConcreteExplosionFactory_ChainExplosion_1_vftable[];
extern void* sDefaultChainExplosionFactory;
void IExplosionFactory_dtor(void*);
void IExplosionFactory_UnregisterFactory(unsigned char);

void atexit_sDefaultChainExplosionFactory()
{
    sDefaultChainExplosionFactory = ConcreteExplosionFactory_ChainExplosion_1_vftable;
    IExplosionFactory_UnregisterFactory(1);
    IExplosionFactory_dtor(&sDefaultChainExplosionFactory);
}
}   // namespace ns_atexit_sDefaultChainExplosionFactory
