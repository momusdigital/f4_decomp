// Functions of game/magic/DispelEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5bf80  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DispelEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140c5bfa0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DispelEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DispelEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140c5bfe0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* DispelEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c5bff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DispelEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_3917b636_operator_call

// @f4 0x140c5c040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DispelEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DispelEffect_lambda_4b841932_operator_call

// @f4 0x140c5c090  game/magic/DispelEffect.cpp:50
namespace ns_DispelEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DispelEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DispelEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DispelEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = DispelEffect_vftable;
    return this;
}
}   // namespace ns_DispelEffect_ctor

// @f4 0x140c5c0c0  game/magic/DispelEffect.cpp:101
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DispelEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DispelEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c5c320  game/magic/DispelEffect.cpp:37
char* RTDynamicCast(char*, uint32_t, char*, char*, uint32_t);
extern char Actor_RTTI_Type_Descriptor[];
extern char MagicTarget_RTTI_Type_Descriptor[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CheckDispelEffectTarget(char* arArgs)
{
    char* value1 = *reinterpret_cast<char**>(arArgs);
    char* result2 = RTDynamicCast(value1, 0, MagicTarget_RTTI_Type_Descriptor, Actor_RTTI_Type_Descriptor, 0);
    bool value3 = result2 != 0;
    return value3;
}

// @f4 0x140c5c370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DispelEffect_lambda_b78d31a6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_b78d31a6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_b78d31a6_operator_call

// @f4 0x140c5c3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DispelEffect_lambda_6eb83a35_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_6eb83a35_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_6eb83a35_operator_call

// @f4 0x140c5c470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DispelEffect_lambda_c7ca2996_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_c7ca2996_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_c7ca2996_operator_call

// @f4 0x140c5c500  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DispelEffect_lambda_d985c95a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c5c520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DispelEffect_lambda_d985c95a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DispelEffect_lambda_d985c95a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DispelEffect_lambda_d985c95a_helper_func_cdecl

// @f4 0x140c5c570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DispelEffect_lambda_6d63c86e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DispelEffect_lambda_6d63c86e_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DispelEffect_lambda_6d63c86e_operator_call

// @f4 0x140c5c5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DispelEffect_lambda_6d63c86e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_6d63c86e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DispelEffect_lambda_6d63c86e_helper_func_cdecl

// @f4 0x140c5c620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DispelEffect_lambda_d8870181_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_d8870181_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DispelEffect_lambda_d8870181_operator_call

// @f4 0x140c5c670  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_d8870181_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c5c6d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DispelAppropriateEffectsVisitor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int DispelAppropriateEffectsVisitor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_DispelAppropriateEffectsVisitor(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = DispelAppropriateEffectsVisitor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_DispelAppropriateEffectsVisitor

// @f4 0x140c5c740  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor {
class TESObjectREFR;

void BSTArray_ForEach_DispelAppropriateEffectsVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor()
{
    unk18++;
    BSTArray_ForEach_DispelAppropriateEffectsVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor

// @f4 0x140c5c760  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_DispelAppropriateEffectsVisitor {
struct UpdateArgs;

// Node whose processing depth is tracked in a byte at 0x18.
struct ProcessedNode
{
    uint8_t headerData[0x18];
    uint8_t depth;  // 0x18
};

// Object exposing its node through slot 7.
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ProcessedNode* GetNode();
public:
    void ForEachActiveEffect(UpdateArgs* args);
};

void BSTArray_ForEach_DispelAppropriateEffectsVisitor(ProcessedNode* node, UpdateArgs* args);

// Updates the owner's node, marking it as in progress for the duration.
void MagicTarget::ForEachActiveEffect(UpdateArgs* arFunc)
{
    ProcessedNode* node = GetNode();
    if (node)
    {
        ++node->depth;
        BSTArray_ForEach_DispelAppropriateEffectsVisitor(node, arFunc);
        --node->depth;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_DispelAppropriateEffectsVisitor

// @f4 0x140c5c810  game/magic/DispelEffect.cpp:61
namespace ns_DispelAppropriateEffectsVisitor_operator_call {
struct MagicItem {
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v50(); virtual void v51();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType();
    virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void v78(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void v82(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void v94(); virtual void v95();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale();
    virtual int GetSpellType();
};

struct ActiveEffect {
};

struct Holder {
    ActiveEffect* obj;
};

extern float fMagicDispelMagnitudeMult_uValue_str;

float MagicItem_GetCost(MagicItem* sub, void* target);
float ActiveEffect_GetMagnitude(ActiveEffect* obj);
void ActiveEffect_Dispel(ActiveEffect* obj, int flag);

struct Ctx {
    ActiveEffect* obj;
    void* target;

    int DispelAppropriateEffectsVisitor_operator_call(Holder* holder);
};

int Ctx::DispelAppropriateEffectsVisitor_operator_call(Holder* arspEffect)
{
    ActiveEffect* obj = arspEffect->obj;
    if (obj && obj != this->obj)
    {
        MagicItem* sub = *(MagicItem**)(obj + 0x48);
        if (sub->GetSpellType() == 0 || sub->GetSpellType() == 0xd)
        {
            ActiveEffect* selfObj = this->obj;
            float scale = fMagicDispelMagnitudeMult_uValue_str;
            float dist = MagicItem_GetCost(sub, this->target);
            if (dist > ActiveEffect_GetMagnitude(selfObj) * scale)
                return BSContainer::Continue;
            ActiveEffect_Dispel(arspEffect->obj, 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_DispelAppropriateEffectsVisitor_operator_call

// @f4 0x140c5c8d0
namespace ns_DispelEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DispelEffect;

void ActiveEffect_dtor(DispelEffect* object);  // DispelEffect's destructor

// src: RTTI (slot 0 of DispelEffect's vtable, .?AVDispelEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DispelEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DispelEffect_scalar_deleting_dtor

// @f4 0x142a95a00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect

// @f4 0x142a95a30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DispelEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95a40  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect);
}

// @f4 0x142a95a50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect

// @f4 0x142a95a60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect

// @f4 0x142a95a70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DispelEffect {
extern float DEG_1_DispelEffect;
extern float real_41700000;
extern float DEG_15_DispelEffect;

void init_DEG_15_DispelEffect()
{
	DEG_15_DispelEffect = real_41700000 * DEG_1_DispelEffect;
}
}   // namespace ns_init_DEG_15_DispelEffect

// @f4 0x142a95a90  bscore/bscoremath.h:44
extern float DEG_TO_RAD_DispelEffect;
extern float DEG_1_DispelEffect;

void init_DEG_1_DispelEffect()
{
    DEG_1_DispelEffect = DEG_TO_RAD_DispelEffect;
}

// @f4 0x142a95ab0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DispelEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DispelEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DispelEffect, 0);
}

// @f4 0x142a95ac0  game/magic/DispelEffect.cpp:42
namespace ns_init_dispelRegistrar {
extern unsigned char dispelRegistrar[];

void DispelEffect_Instantiate();
void CheckDispelEffectTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_dispelRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(dispelRegistrar, EffectArchetypes::DISPEL, DispelEffect_Instantiate, 0, CheckDispelEffectTarget);
}
}   // namespace ns_init_dispelRegistrar

// @f4 0x142a95af0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DispelEffect {
extern float fHk2BSScaleSC_DispelEffect;
extern float fBS2HkScaleSC_DispelEffect;

float init_bhkConvert_fBS2HkScaleSC_DispelEffect()
{
    fBS2HkScaleSC_DispelEffect = 1.0f / fHk2BSScaleSC_DispelEffect;
    return 1.0f / fHk2BSScaleSC_DispelEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DispelEffect

// @f4 0x142a95b10  bspathfinding/MovementDefines.h:247
extern float DEG_15_DispelEffect;
extern float fMaxAngleToConsiderForwardC_DispelEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DispelEffect()
{
    fMaxAngleToConsiderForwardC_DispelEffect = DEG_15_DispelEffect;
}

// @f4 0x142a95b30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DispelEffect {
extern float DEG_1_DispelEffect;
extern float fSmallAngleS_DispelEffect;

void init_Movement_Constants_fSmallAngleS_DispelEffect()
{
    fSmallAngleS_DispelEffect = DEG_1_DispelEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DispelEffect

// @f4 0x142a95b50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DispelEffect {
extern float DEG_1_DispelEffect;
extern float fSmallAngleSpeedS_DispelEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DispelEffect()
{
    fSmallAngleSpeedS_DispelEffect = DEG_1_DispelEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DispelEffect

// @f4 0x142a95b70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DispelEffect {
extern float fBS2HkScaleSC_DispelEffect;
extern float vBS2HkScaleSC_DispelEffect;
extern float vBS2HkScaleSC_m128_f32_1_DispelEffect;
extern float vBS2HkScaleSC_m128_f32_2_DispelEffect;

void init_bhkConvert_vBS2HkScaleSC_DispelEffect()
{
	vBS2HkScaleSC_DispelEffect = fBS2HkScaleSC_DispelEffect;
	vBS2HkScaleSC_m128_f32_1_DispelEffect = fBS2HkScaleSC_DispelEffect;
	vBS2HkScaleSC_m128_f32_2_DispelEffect = fBS2HkScaleSC_DispelEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DispelEffect

// @f4 0x142a95ba0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_DispelEffect;
extern float vHk2BSScaleSC_DispelEffect;
extern float vHk2BSScaleSC_m128_f32_1_DispelEffect;
extern float vHk2BSScaleSC_m128_f32_2_DispelEffect;

void init_bhkConvert_vHk2BSScaleSC_DispelEffect()
{
	vHk2BSScaleSC_DispelEffect = fHk2BSScaleSC_DispelEffect;
	vHk2BSScaleSC_m128_f32_1_DispelEffect = fHk2BSScaleSC_DispelEffect;
	vHk2BSScaleSC_m128_f32_2_DispelEffect = fHk2BSScaleSC_DispelEffect;
}

// @f4 0x142bd4f60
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

// @f4 0x142bd4fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect

// @f4 0x142bd4fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect

// @f4 0x142bd4fe0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect()
{
}
