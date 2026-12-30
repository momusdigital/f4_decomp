// Functions of game/ai/VATSEmotions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "MemoryManager.h"
#include "enums/BSContainer.h"

// @f4 0x1409dd170  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* VATSEmotions_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1409dd190  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool VATSEmotions_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::VATSEmotions_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1409dd1d0  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& VATSEmotions_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::VATSEmotions_lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x1409dd1e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSEmotions_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSEmotions_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_VATSEmotions_lambda_3917b636_operator_call

// @f4 0x1409dd230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSEmotions_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSEmotions_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATSEmotions_lambda_4b841932_operator_call

// @f4 0x1409dd290  game/ai/AIProcess.h:1380
namespace ns_VATSEmotions_lambda_f2983797_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t VATSEmotions_lambda_f2983797_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_VATSEmotions_lambda_f2983797_operator_call

// @f4 0x1409dd2c0  game/ai/AIProcess.h:1395
namespace ns_VATSEmotions_lambda_c41512d4_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t VATSEmotions_lambda_c41512d4_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_VATSEmotions_lambda_c41512d4_operator_call

// @f4 0x1409dd2e0  game/ai/VATSEmotions.cpp:89
namespace ns_FaceEmotionalIdles_InitVATSFaceIdles {
void VATSEvents_RegisterForCommandEvent(void* object);
void VATSEvents_RegisterForModeChange(void (*callback)());
void mgr_2();
extern uint64_t mgr_at_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FaceEmotionalIdles_InitVATSFaceIdles() {
    VATSEvents_RegisterForCommandEvent(&mgr_at_8);
    VATSEvents_RegisterForModeChange(mgr_2);
}
}   // namespace ns_FaceEmotionalIdles_InitVATSFaceIdles

// @f4 0x1409dd310  game/ai/VATSEmotions.cpp:95
namespace ns_FaceEmotionalIdles_KillVATSFaceIdles {
struct RegistryEntry;
extern RegistryEntry mgr_at_8;
extern RegistryEntry mgr_2;

void VATSEvents_UnregisterForCommandEvent(RegistryEntry* entry);
void VATSEvents_UnregisterForModeChange(RegistryEntry* entry);

void FaceEmotionalIdles_KillVATSFaceIdles()
{
    VATSEvents_UnregisterForCommandEvent(&mgr_at_8);
    return VATSEvents_UnregisterForModeChange(&mgr_2);
}
}   // namespace ns_FaceEmotionalIdles_KillVATSFaceIdles

// @f4 0x1409dd350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSEmotions_lambda_2959e1a8_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSEmotions_lambda_2959e1a8_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_VATSEmotions_lambda_2959e1a8_operator_call

// @f4 0x1409dd3d0  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSEmotions_lambda_169c4059_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409dd460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSEmotions_lambda_f5da435d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool VATSEmotions_lambda_f5da435d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSEmotions_lambda_f5da435d_operator_call

// @f4 0x1409dd480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSEmotions_lambda_f5da435d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool VATSEmotions_lambda_f5da435d_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSEmotions_lambda_f5da435d_helper_func_cdecl

// @f4 0x1409dd4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSEmotions_lambda_f4cfb301_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSEmotions_lambda_f4cfb301_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATSEmotions_lambda_f4cfb301_operator_call

// @f4 0x1409dd520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSEmotions_lambda_f4cfb301_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSEmotions_lambda_f4cfb301_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VATSEmotions_lambda_f4cfb301_helper_func_cdecl

// @f4 0x1409dd5c0  game/ai/AIProcess.h:1441
namespace ns_VATSEmotions_lambda_5d33b360_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSEmotions_lambda_5d33b360_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSEmotions_lambda_5d33b360_operator_call

// @f4 0x1409dd600  game/ai/AIProcess.h:1453
namespace ns_VATSEmotions_lambda_40d54f6f_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t VATSEmotions_lambda_40d54f6f_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_VATSEmotions_lambda_40d54f6f_operator_call

// @f4 0x1409dd640  game/ai/AIProcess.h:1441
namespace ns_VATSEmotions_lambda_1f952b89_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSEmotions_lambda_1f952b89_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSEmotions_lambda_1f952b89_operator_call

// @f4 0x1409dd700
namespace ns_BSTEventSink_VATSEvents_ModeChange_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_VATSEvents_ModeChange_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_VATSEvents_ModeChange_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_VATSEvents_ModeChange_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_VATSEvents_ModeChange_scalar_deleting_dtor

// @f4 0x1409dd750
namespace ns_BSTEventSink_VATSCommand_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class VATSCommand;

// src: RTTI (BSTEventSink<VATSCommand>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_VATSCommand_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<VATSCommand>::BSTEventSink_VATSCommand_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_VATSCommand_scalar_deleting_dtor

// @f4 0x1409dd7a0
namespace ns_VATSFaceEmotionManager_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_VATSEvents_ModeChange_vftable[];
extern uint8_t BSTEventSink_VATSCommand_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* VATSFaceEmotionManager_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[1] = BSTEventSink_VATSCommand_vftable;
    self[0] = BSTEventSink_VATSEvents_ModeChange_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_VATSFaceEmotionManager_scalar_deleting_dtor

// @f4 0x1409dd800  game/ai/VATSEmotions.cpp:24
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* pPlayer_2;
void* Actor_SetFaceToArchetypeExpression(void*);

int VATSFaceEmotionManager_ProcessEvent(void* apArg1, Object* apArg2)
{
    if (apArg2->m4 == 0)
    {
        Object3* value3 = BSTSingletonSDMBase_pinstanceS_VATS->m98;
        if (BSTSingletonSDMBase_pinstanceS_VATS->m98 != 0)
        {
            void* value = BSTSingletonSDMBase_pinstanceS_VATS->m98;
            _InterlockedIncrement((long*)&BSTSingletonSDMBase_pinstanceS_VATS->m98->m28);
            Actor_SetFaceToArchetypeExpression(value);
            value3 = (Object3*)value;
        }
        if (value3 != pPlayer_2)
        {
            Actor_SetFaceToArchetypeExpression(pPlayer_2);
        }
        if (value3 != 0)
        {
            Object4* sub = (Object4*)&value3->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
    return 0;
}

// @f4 0x142a748a0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSEmotions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSEmotions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSEmotions);
}

// @f4 0x142a748d0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSEmotions()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a748e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions

// @f4 0x142a748f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions

// @f4 0x142a74900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions

// @f4 0x142a74910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions

// @f4 0x142a74920  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VATSEmotions {
extern float DEG_1_VATSEmotions;
extern float real_41700000;
extern float DEG_15_VATSEmotions;

void init_DEG_15_VATSEmotions()
{
	DEG_15_VATSEmotions = real_41700000 * DEG_1_VATSEmotions;
}
}   // namespace ns_init_DEG_15_VATSEmotions

// @f4 0x142a74940  bscore/bscoremath.h:44
namespace ns_init_DEG_1_VATSEmotions {
extern float DEG_TO_RAD_VATSEmotions;
extern float DEG_1_VATSEmotions;

void init_DEG_1_VATSEmotions()
{
    DEG_1_VATSEmotions = DEG_TO_RAD_VATSEmotions;
}
}   // namespace ns_init_DEG_1_VATSEmotions

// @f4 0x142a74960  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VATSEmotions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSEmotions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VATSEmotions, 0);
}

// @f4 0x142a74970  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSEmotions {
extern float fHk2BSScaleSC_VATSEmotions;
extern float fBS2HkScaleSC_VATSEmotions;

float init_bhkConvert_fBS2HkScaleSC_VATSEmotions()
{
    fBS2HkScaleSC_VATSEmotions = 1.0f / fHk2BSScaleSC_VATSEmotions;
    return 1.0f / fHk2BSScaleSC_VATSEmotions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSEmotions

// @f4 0x142a74990  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSEmotions {
extern float DEG_15_VATSEmotions;
extern float fMaxAngleToConsiderForwardC_VATSEmotions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSEmotions()
{
    fMaxAngleToConsiderForwardC_VATSEmotions = DEG_15_VATSEmotions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSEmotions

// @f4 0x142a749b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSEmotions {
extern float DEG_15_VATSEmotions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSEmotions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSEmotions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSEmotions = DEG_15_VATSEmotions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSEmotions

// @f4 0x142a749d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VATSEmotions {
extern float DEG_1_VATSEmotions;
extern float fSmallAngleS_VATSEmotions;

void init_Movement_Constants_fSmallAngleS_VATSEmotions()
{
    fSmallAngleS_VATSEmotions = DEG_1_VATSEmotions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSEmotions

// @f4 0x142a749f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSEmotions {
extern float DEG_1_VATSEmotions;
extern float fSmallAngleSpeedS_VATSEmotions;

void init_Movement_Constants_fSmallAngleSpeedS_VATSEmotions()
{
    fSmallAngleSpeedS_VATSEmotions = DEG_1_VATSEmotions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSEmotions

// @f4 0x142a74a10  game/ai/VATSEmotions.cpp:84
namespace ns_init_mgr {
void atexit_mgr();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object mgr_2 is statically initialised with the `anonymous namespace'::VATSFaceEmotionManager vtable)
// Registers the exit-time destructor of that `anonymous namespace'::VATSFaceEmotionManager object.
int RegisterExitDestructor_VATSFaceEmotionManager()
{
    return atexit_atonexit(atexit_mgr);
}
}   // namespace ns_init_mgr

// @f4 0x142a74a20  game/ai/VATSEmotions.cpp:19
namespace ns_init_sShooting {
class BSFixedString;

extern BSFixedString sShooting;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sShooting();
extern int atexit_atonexit(void (*cleanup)());

void init_sShooting()
{
    BSFixedString_ctor_char(&sShooting, "CombatShooting");
    atexit_atonexit(atexit_sShooting);
}
}   // namespace ns_init_sShooting

// @f4 0x142a74a50  game/ai/VATSEmotions.cpp:18
class BSFixedString;

extern BSFixedString sSighting;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sSighting();
extern int atexit_atonexit(void (*cleanup)());

void init_sSighting()
{
    BSFixedString_ctor_char(&sSighting, "CombatSighting");
    atexit_atonexit(atexit_sSighting);
}

// @f4 0x142a74a80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSEmotions {
extern float fBS2HkScaleSC_VATSEmotions;
extern float vBS2HkScaleSC_VATSEmotions;
extern float vBS2HkScaleSC_m128_f32_1_VATSEmotions;
extern float vBS2HkScaleSC_m128_f32_2_VATSEmotions;

void init_bhkConvert_vBS2HkScaleSC_VATSEmotions()
{
	vBS2HkScaleSC_VATSEmotions = fBS2HkScaleSC_VATSEmotions;
	vBS2HkScaleSC_m128_f32_1_VATSEmotions = fBS2HkScaleSC_VATSEmotions;
	vBS2HkScaleSC_m128_f32_2_VATSEmotions = fBS2HkScaleSC_VATSEmotions;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSEmotions

// @f4 0x142a74ab0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSEmotions {
extern float fHk2BSScaleSC_VATSEmotions;
extern float vHk2BSScaleSC_VATSEmotions;
extern float vHk2BSScaleSC_m128_f32_1_VATSEmotions;
extern float vHk2BSScaleSC_m128_f32_2_VATSEmotions;

void init_bhkConvert_vHk2BSScaleSC_VATSEmotions()
{
	vHk2BSScaleSC_VATSEmotions = fHk2BSScaleSC_VATSEmotions;
	vHk2BSScaleSC_m128_f32_1_VATSEmotions = fHk2BSScaleSC_VATSEmotions;
	vHk2BSScaleSC_m128_f32_2_VATSEmotions = fHk2BSScaleSC_VATSEmotions;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSEmotions

// @f4 0x142bc6750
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

// @f4 0x142bc67b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSEmotions

// @f4 0x142bc67c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSEmotions

// @f4 0x142bc67d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSEmotions

// @f4 0x142bc67e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSEmotions

// @f4 0x142bc67f0
namespace ns_atexit_mgr {
namespace VATSEvents { struct ModeChange; }
class VATSCommand;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class VATSFaceEmotionManager :
    public BSTEventSink<VATSEvents::ModeChange>,
    public BSTEventSink<VATSCommand>
{
};
extern VATSFaceEmotionManager mgr_2;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_mgr()
{
    mgr_2.VATSFaceEmotionManager::~VATSFaceEmotionManager();
}
}   // namespace ns_atexit_mgr

// @f4 0x142bc6810
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sShooting;
void BSFixedString_dtor(void *object);

void atexit_sShooting() { BSFixedString_dtor(&sShooting); }

// @f4 0x142bc6820
namespace ns_atexit_sSighting {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSighting;
void BSFixedString_dtor(void *object);

void atexit_sSighting() { BSFixedString_dtor(&sSighting); }
}   // namespace ns_atexit_sSighting
