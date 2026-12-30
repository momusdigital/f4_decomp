// Functions of game/magic/GuideEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/EntryManager.h"
#include "shared/HandleManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ReferenceEffectController.h"
#include "shared/Hazard.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "BSSimpleList.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"
#include "types/ReferenceEffect.h"
#include "types/TESQuestTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5d950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GuideEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool GuideEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GuideEffect_lambda_3917b636_operator_call

// @f4 0x140c5d9a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GuideEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_GuideEffect_lambda_4b841932_operator_call

// @f4 0x140c5d9f0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// GuideEffect_lambda_3b7089d2_operator_call: notify the optional object, then report success.
int GuideEffect_lambda_3b7089d2_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140c5da20  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int GuideEffect_lambda_3b7089d2_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140c5dc50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GuideEffect_lambda_73202aea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool GuideEffect_lambda_73202aea_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GuideEffect_lambda_73202aea_operator_call

// @f4 0x140c5dcd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GuideEffect_lambda_a96e544e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool GuideEffect_lambda_a96e544e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GuideEffect_lambda_a96e544e_operator_call

// @f4 0x140c5dd50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GuideEffect_lambda_582031e8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool GuideEffect_lambda_582031e8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GuideEffect_lambda_582031e8_operator_call

// @f4 0x140c5dde0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_ebf47faa_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GuideEffect_lambda_ebf47faa_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GuideEffect_lambda_ebf47faa_operator_call

// @f4 0x140c5de00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_ebf47faa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool GuideEffect_lambda_ebf47faa_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_GuideEffect_lambda_ebf47faa_helper_func_cdecl

// @f4 0x140c5de50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_c81bac20_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry* registry, Asset* asset);

bool GuideEffect_lambda_c81bac20_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // Apply the registry operation to the first two asset kinds.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_GuideEffect_lambda_c81bac20_operator_call

// @f4 0x140c5dea0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GuideEffect_lambda_c81bac20_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c5df00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_b27ff77c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool GuideEffect_lambda_b27ff77c_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_GuideEffect_lambda_b27ff77c_operator_call

// @f4 0x140c5df50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GuideEffect_lambda_b27ff77c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GuideEffect_lambda_b27ff77c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_GuideEffect_lambda_b27ff77c_helper_func_cdecl

// @f4 0x140c5e080  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_FindNearestObjectiveFunctor {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FindNearestObjectiveFunctor_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_FindNearestObjectiveFunctor(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FindNearestObjectiveFunctor_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_FindNearestObjectiveFunctor

// @f4 0x140c5e120  game/ai/PlayerCharacter.h:772
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class TableVisitor;

// src: reasoned name. A table walked under the manager's spin lock.
class GuardedTable {
public:
    // Visits each entry. The game keeps no unwind state across this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_FindNearestObjectiveFunctor(TableVisitor& visitor) throw();
};

// src: reasoned name. A manager with a spin lock at +0x630 that guards the table at +0x7f8.
class GuardedTableOwner {
public:
    void PlayerCharacter_ForEachQuestTarget_FindNearestObjectiveFunctor(TableVisitor& visitor);

    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x7f8 - 0x638];
    GuardedTable table;  // 7f8
};

// Visits the table while holding the spin lock.
void GuardedTableOwner::PlayerCharacter_ForEachQuestTarget_FindNearestObjectiveFunctor(TableVisitor& visitor)
{
    BSAutoSpinLock locker(&lock);
    table.BSTScatterTableBase_ForEachImpl_FindNearestObjectiveFunctor(visitor);
}

// @f4 0x140c5e1b0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_Hazard {

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_Hazard(void* a_stream, Hazard** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<Hazard*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Hazard

// @f4 0x140c5e210  game/savegame/buffers/BGSLoadGameBuffer.h:136
namespace ns_BGSLoadGameBuffer_LoadFormID_Hazard_BSUntypedPointerHandle_21_5 {

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char Hazard_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_21_5_hNull_address;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_Hazard_BSUntypedPointerHandle_21_5(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    TESObjectREFR* ref = (TESObjectREFR*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, TESForm_RTTI_Type_Descriptor, Hazard_RTTI_Type_Descriptor, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_21_5_hNull_address;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Hazard_BSUntypedPointerHandle_21_5

// @f4 0x140c5e2b0  game/savegame/buffers/BGSSaveGameBuffer.h:139
namespace ns_BGSSaveGameBuffer_SaveFormID_Hazard_BSUntypedPointerHandle_21_5 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct NiRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct LocalHazard {
    char pad00[0x20];
    NiRefObject handleRefObject; // 0x20
};

struct LocalBGSSaveGameBuffer;

__declspec(noalias) bool BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(uint32_t* handle, LocalHazard** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* buffer, const LocalHazard* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_Hazard_BSUntypedPointerHandle_21_5(LocalBGSSaveGameBuffer* buffer, uint32_t* ahHandle, uint32_t aiUnusuedMetaDataArg)
{
    LocalHazard* spForm = 0;
    BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(ahHandle, &spForm);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, spForm, aiUnusuedMetaDataArg);
    if (spForm)
    {
        NiRefObject* ref = &spForm->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_Hazard_BSUntypedPointerHandle_21_5

// @f4 0x140c5e360  bsmain/bspointerhandlesmartpointer.h:69
namespace ns_BSPointerHandleSmartPointer_ctor_Hazard {
void BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSPointerHandleSmartPointer_ctor_Hazard(char* self, void* ahHandle)
{
    *reinterpret_cast<char**>(self) = 0;
    BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Hazard

// @f4 0x140c5e390  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Hazard {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Hazard(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Hazard

// @f4 0x140c5e3f0  game/magic/GuideEffect.cpp:146
namespace ns_GuideEffect_ctor {
struct ArrayHeap;
struct ArrayCount;
struct ActiveEffect;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();
void ActiveEffect_ctor(ActiveEffect* effect) throw();

// src: RTTI GuideEffect
extern void* GuideEffect_vftable[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct ActiveEffect {
    void** vtable;
    char unknown008[0x90];
    ActiveEffect() { ActiveEffect_ctor(this); }
};

// src: RTTI GuideEffect
struct GuideEffectHead : ActiveEffect {
    GuideEffectHead() { vtable = GuideEffect_vftable; }
};

// src: RTTI GuideEffect
class TESQuest;
class TESQuestTarget;
struct GuideEffect : GuideEffectHead {
    TESQuest* target;
    TESQuestTarget* path;
    uint32_t step;
    Array points;

    GuideEffect();
};

GuideEffect::GuideEffect()
    : target(0), path(0), step(0)
{
}
}   // namespace ns_GuideEffect_ctor

// @f4 0x140c5e480  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_Hazard {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Hazard();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::BSTArray_dtor_Hazard()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Hazard

// @f4 0x140c5e4f0
namespace ns_GuideEffect_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0xb0.  src: reasoned name
struct GuideEffect {
    char unknown000[0xb0];
    HeapArray array;

    void GuideEffect_dtor();
};

void ActiveEffect_dtor(GuideEffect* owner);

// Tears the array down, then runs the base teardown.
void GuideEffect::GuideEffect_dtor()
{
    array.Destroy();
    ActiveEffect_dtor(this);
}
}   // namespace ns_GuideEffect_dtor

// @f4 0x140c5e560  gamebryo/corelibs/nimain/nismartpointer.h:155
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_Hazard_operator_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_Hazard_operator_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}

// @f4 0x140c5e730
namespace ns_GuideEffect_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw(); // BSTArrayHeapAllocator destructor

// src: modding community (BSTArray)
struct LocalBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI
class GuideEffect
{
public:
    GuideEffect* GuideEffect_scalar_deleting_dtor(uint32_t flags);

    uint8_t            base[0xB0]; // the ActiveEffect part
    LocalBSTArray targets;    // 0xB0
};

void ActiveEffect_dtor(GuideEffect* effect) throw(); // ActiveEffect destructor

// Virtual slot 0, the scalar deleting destructor: destroys the target array and the base part, then frees the block
// when asked.
GuideEffect* GuideEffect::GuideEffect_scalar_deleting_dtor(uint32_t flags)
{
    targets.Destroy();
    ActiveEffect_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_GuideEffect_scalar_deleting_dtor

// @f4 0x140c5e7e0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_GuideEffect {
// BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleHazardBSUntypedPointerHandle215 {
    BSPointerHandleHazardBSUntypedPointerHandle215(const BSPointerHandleHazardBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleHazardBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::Add(BSPointerHandleHazardBSUntypedPointerHandle215&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleHazardBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleHazardBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleHazardBSUntypedPointerHandle215(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_GuideEffect

// @f4 0x140c5e840  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Hazard {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Hazard

// @f4 0x140c5e880  game/magic/GuideEffect.cpp:152
namespace ns_GuideEffect_CheckTarget {
struct CheckTargetArgs;

struct CheckTargetArgs
{
	unsigned __int64 pTarget;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char GuideEffect_CheckTarget(CheckTargetArgs* arArgs)
{
	unsigned __int64 v0 = arArgs->pTarget;
	if (v0)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(v0);
	unsigned __int64 v1 = targetAsActor;
	if (v1)
	{
	if (v1 == TESObjectREFR_pPlayerRefr)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_GuideEffect_CheckTarget

// @f4 0x140c5e8b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_Hazard {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Hazard

// @f4 0x140c5ee30  bsmain/bspointerhandlemanager.h:269
namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle {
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

struct Hazard {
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

__forceinline BSPointerHandle GetHandle(Hazard* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140c5ee30
BSPointerHandle __fastcall CreateHandle(Hazard* apPtr) {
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
}   // namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle

// @f4 0x140c5f0a0  bsmain/bspointerhandlemanager.h:534
namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_GetHandle {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

Object* BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Object* object, const Source* source);

Object* BSPointerHandleManagerInterface_Hazard_HandleManager_GetHandle(Object* object, const Source* apPtr)
{
    if (apPtr && (apPtr->unknown028 & 0x3ff) == 0) {
        object->unknown000 = BSUntypedPointerHandle_21_5_hNull;
        return object;
    }
    BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(object, apPtr);
    return object;
}
}   // namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_GetHandle

// @f4 0x140c5f0e0  bsmain/bspointerhandlemanager.h:460
namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer {
// src: PC_PDB_2019 0x140c5f0e0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};


// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};


struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer

// @f4 0x140c5f300  game/magic/GuideEffect.cpp:183
namespace ns_GuideEffect_LoadGame {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};



// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x140c5f300 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};


class ActiveEffect;

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};


class MagicItem;
class TESBoundObject;


// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
    // src: PC_PDB_2019 MagicSystem::CastingSource
    enum CastingSource {
    };
}

// A magic effect active on a target.  src: PC_PDB_2019 ActiveEffect
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 ActiveEffect::ConditionStatus
    enum ConditionStatus {
    };

    virtual ~ActiveEffect();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    ConditionStatus eConditionStatus;
    uint16_t usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

class TESQuest;

// The quest target closest to the player.  src: PC_PDB_2019 ClosestQuestTarget
class ClosestQuestTarget {
public:
    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;
};

// A BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown_HazardArray {
public:
    // BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
    bool BSTArray_SetSize_Hazard(uint32_t auiSize);

    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >*>(allocator.data)[auiIndex];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An effect that guides the player toward a quest target past hazards.  src: PC_PDB_2019 GuideEffect
class GuideEffect : public ActiveEffect {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ClosestQuestTarget closestTarget;
    Unknown_HazardArray hazardsA;
};

// Reads the hazards to avoid (saves from version 52 on), then the active effect.  src: PC_PDB_2019 0x140c5f300
void GuideEffect::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 52) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        hazardsA.BSTArray_SetSize_Hazard(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(hazardsA[i]);
        }
    }
    ActiveEffect::LoadGame(apLoadGameBuffer);
}
}   // namespace ns_GuideEffect_LoadGame

// @f4 0x140c5f4c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_Hazard {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        clear();
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_Hazard

// @f4 0x140c5f780  game/magic/GuideEffect.cpp:251
namespace ns_GuideEffect_Update {
class GuideEffect;

// src: RTTI (slot 5 of GuideEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void GuideEffect_Update(GuideEffect* object)
{
}
}   // namespace ns_GuideEffect_Update

// @f4 0x142a95f70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuideEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuideEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuideEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuideEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GuideEffect

// @f4 0x142a95fa0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuideEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuideEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GuideEffect

// @f4 0x142a95fb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect

// @f4 0x142a95fc0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect);
}

// @f4 0x142a95fd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect

// @f4 0x142a95fe0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_GuideEffect {
extern float DEG_1_GuideEffect;
extern float real_41700000;
extern float DEG_15_GuideEffect;

void init_DEG_15_GuideEffect()
{
	DEG_15_GuideEffect = real_41700000 * DEG_1_GuideEffect;
}
}   // namespace ns_init_DEG_15_GuideEffect

// @f4 0x142a96000  bscore/bscoremath.h:44
namespace ns_init_DEG_1_GuideEffect {
extern float DEG_TO_RAD_GuideEffect;
extern float DEG_1_GuideEffect;

void init_DEG_1_GuideEffect()
{
    DEG_1_GuideEffect = DEG_TO_RAD_GuideEffect;
}
}   // namespace ns_init_DEG_1_GuideEffect

// @f4 0x142a96020  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_GuideEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GuideEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GuideEffect, 0);
}

// @f4 0x142a96030  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_GuideEffect {
extern float fHk2BSScaleSC_GuideEffect;
extern float fBS2HkScaleSC_GuideEffect;

float init_bhkConvert_fBS2HkScaleSC_GuideEffect()
{
    fBS2HkScaleSC_GuideEffect = 1.0f / fHk2BSScaleSC_GuideEffect;
    return 1.0f / fHk2BSScaleSC_GuideEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GuideEffect

// @f4 0x142a96050  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GuideEffect {
extern float DEG_15_GuideEffect;
extern float fMaxAngleToConsiderForwardC_GuideEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GuideEffect()
{
    fMaxAngleToConsiderForwardC_GuideEffect = DEG_15_GuideEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GuideEffect

// @f4 0x142a96070  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_GuideEffect {
extern float DEG_1_GuideEffect;
extern float fSmallAngleS_GuideEffect;

void init_Movement_Constants_fSmallAngleS_GuideEffect()
{
    fSmallAngleS_GuideEffect = DEG_1_GuideEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GuideEffect

// @f4 0x142a96090  bspathfinding/MovementDefines.h:208
extern float DEG_1_GuideEffect;
extern float fSmallAngleSpeedS_GuideEffect;

void init_Movement_Constants_fSmallAngleSpeedS_GuideEffect()
{
    fSmallAngleSpeedS_GuideEffect = DEG_1_GuideEffect;
}

// @f4 0x142a960b0  game/magic/GuideEffect.cpp:345
namespace ns_init_guideRegistrar {
extern unsigned char guideRegistrar[];

void GuideEffect_CheckTarget();
void GuideEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_guideRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(guideRegistrar, EffectArchetypes::GUIDE, GuideEffect_Instantiate, 0, GuideEffect_CheckTarget);
}
}   // namespace ns_init_guideRegistrar

// @f4 0x142a960e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GuideEffect {
extern float fBS2HkScaleSC_GuideEffect;
extern float vBS2HkScaleSC_GuideEffect;
extern float vBS2HkScaleSC_m128_f32_1_GuideEffect;
extern float vBS2HkScaleSC_m128_f32_2_GuideEffect;

void init_bhkConvert_vBS2HkScaleSC_GuideEffect()
{
	vBS2HkScaleSC_GuideEffect = fBS2HkScaleSC_GuideEffect;
	vBS2HkScaleSC_m128_f32_1_GuideEffect = fBS2HkScaleSC_GuideEffect;
	vBS2HkScaleSC_m128_f32_2_GuideEffect = fBS2HkScaleSC_GuideEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GuideEffect

// @f4 0x142a96110  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_GuideEffect {
extern float fHk2BSScaleSC_GuideEffect;
extern float vHk2BSScaleSC_GuideEffect;
extern float vHk2BSScaleSC_m128_f32_1_GuideEffect;
extern float vHk2BSScaleSC_m128_f32_2_GuideEffect;

void init_bhkConvert_vHk2BSScaleSC_GuideEffect()
{
	vHk2BSScaleSC_GuideEffect = fHk2BSScaleSC_GuideEffect;
	vHk2BSScaleSC_m128_f32_1_GuideEffect = fHk2BSScaleSC_GuideEffect;
	vHk2BSScaleSC_m128_f32_2_GuideEffect = fHk2BSScaleSC_GuideEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GuideEffect

// @f4 0x142bd5110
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

// @f4 0x142bd5170
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GuideEffect

// @f4 0x142bd5180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GuideEffect

// @f4 0x142bd5190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GuideEffect
