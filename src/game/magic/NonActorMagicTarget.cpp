// Functions of game/magic/NonActorMagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "TESObjectREFR.h"
#include "types/ActiveEffectList.h"

// @f4 0x140c783d0  game/magic/NonActorMagicTarget.cpp:38
namespace ns_NonActorMagicTarget_GetTargetStatsObject {
struct NonActorMagicTarget {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* unk18;
};

void* NonActorMagicTarget_GetTargetStatsObject(NonActorMagicTarget* self) {
    return self->unk18;
}
}   // namespace ns_NonActorMagicTarget_GetTargetStatsObject

// @f4 0x140c783e0  game/magic/NonActorMagicTarget.cpp:43
struct NonActorMagicTarget {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPostUpdateDispelList;
    uint64_t unk28;
    void* pTargetObject;
    void SetTargetStatsObject(TESObjectREFR* value);
};

void NonActorMagicTarget::SetTargetStatsObject(TESObjectREFR* value) {
    pTargetObject = value;
}

// @f4 0x140c783f0  game/magic/NonActorMagicTarget.cpp:48
uint8_t MagicTarget_AddTarget(void*);
void MagicTarget_UpdateTarget(void*, float);

uint32_t NonActorMagicTarget_AddTarget(void* object)
{
    uint8_t result = MagicTarget_AddTarget(object);
    if (result != 0) {
        MagicTarget_UpdateTarget(object, 1.0f);
    }
    return result;
}

// @f4 0x140c78430  game/magic/NonActorMagicTarget.cpp:66
namespace ns_NonActorMagicTarget_CanAddActiveEffect {
class NonActorMagicTarget;

bool NonActorMagicTarget_CanAddActiveEffect(const NonActorMagicTarget*)
{
    return true;
}
}   // namespace ns_NonActorMagicTarget_CanAddActiveEffect

// @f4 0x140c78440  game/magic/NonActorMagicTarget.cpp:58
namespace ns_NonActorMagicTarget_GetActiveEffectList {
struct NonActorMagicTarget {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* NonActorMagicTarget_GetActiveEffectList(NonActorMagicTarget* self) {
    return &self->unk20;
}
}   // namespace ns_NonActorMagicTarget_GetActiveEffectList

// @f4 0x140c78450  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* NonActorMagicTarget_lambda_de97b4e3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c78460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicTarget_lambda_de97b4e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicTarget_lambda_de97b4e3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicTarget_lambda_de97b4e3_operator_call

// @f4 0x140c784e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicTarget_lambda_7a0c5f31_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicTarget_lambda_7a0c5f31_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicTarget_lambda_7a0c5f31_operator_call

// @f4 0x140c78570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicTarget_lambda_76c6664b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicTarget_lambda_76c6664b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NonActorMagicTarget_lambda_76c6664b_operator_call

// @f4 0x140c785c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl

// @f4 0x140c78640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicTarget_lambda_191cc6a1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NonActorMagicTarget_lambda_191cc6a1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NonActorMagicTarget_lambda_191cc6a1_operator_call

// @f4 0x140c78660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl

// @f4 0x140c78690  game/magic/MagicTarget.h:57
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActiveEffectList_ctor(char* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((self + 0x10));
    *((self + 0x18)) = 0x0;
    return self;
}

// @f4 0x140c786e0  game/magic/MagicTarget.h:58
namespace ns_ActiveEffectList_dtor {
void ActiveEffectList_Revert(void*, int);
void BSTArray_dtor_ActiveEffect(void*);

void ActiveEffectList_dtor(void* apArg1)
{
    ActiveEffectList_Revert(apArg1, 0);
    BSTArray_dtor_ActiveEffect(apArg1);
}
}   // namespace ns_ActiveEffectList_dtor

// @f4 0x140c78700
namespace ns_NonActorMagicTarget_dtor {
struct NonActorMagicTarget;

struct Member18_Object
{
	char data[0x20];
};

struct NonActorMagicTarget
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member38_Object k38;
};

extern void* BSExtraData_vftable[];
void ActiveEffectList_Revert(void*, unsigned int);
void BSTArray_dtor_ActiveEffect(void*);
void MagicTarget_dtor(void*);

void NonActorMagicTarget_dtor(NonActorMagicTarget* apThis)
{
	ActiveEffectList_Revert(&apThis->k38, 0);
	BSTArray_dtor_ActiveEffect(&apThis->k38);
	MagicTarget_dtor(&apThis->k18);
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_NonActorMagicTarget_dtor

// @f4 0x140c78750
namespace ns_NonActorMagicTarget_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member at 0x18; its destructor is MagicTarget_dtor.
class MemberA_MagicTarget_dtor
{
public:
    ~MemberA_MagicTarget_dtor() throw();
    char data[0x20];
};

// Stand-in for the member at 0x38; its destructor is BSTArray_dtor_ActiveEffect.
class MemberB_BSTArray_dtor_ActiveEffect
{
public:
    ~MemberB_BSTArray_dtor_ActiveEffect() throw();
    char data[0x20];
};

void ActiveEffectList_Revert(void* member, int flag) throw();

struct ActiveEffectList
{
    ~ActiveEffectList() throw() { ActiveEffectList_Revert(this, 0); }
    MemberB_BSTArray_dtor_ActiveEffect DataA;
};

// src: RTTI (vtable ??_7BSExtraData@@6B@)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad08[0x10];
};

// src: RTTI (class name, virtual slot 0: deleting destructor)
class NonActorMagicTarget : public BSExtraData
{
public:

    void* NonActorMagicTarget_scalar_deleting_dtor(uint32_t flags);

    MemberA_MagicTarget_dtor a;    // 0x18
    ActiveEffectList b;    // 0x38
};

void* NonActorMagicTarget::NonActorMagicTarget_scalar_deleting_dtor(uint32_t flags)
{
    this->NonActorMagicTarget::~NonActorMagicTarget();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_NonActorMagicTarget_scalar_deleting_dtor

// @f4 0x142a97590  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget

// @f4 0x142a975c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NonActorMagicTarget()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a975d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget

// @f4 0x142a975e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget

// @f4 0x142a975f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NonActorMagicTarget[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicTarget()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NonActorMagicTarget, 0);
}

// @f4 0x142bd59f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget

// @f4 0x142bd5a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget

// @f4 0x142bd5a60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget()
{
}
