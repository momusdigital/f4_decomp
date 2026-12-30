// Functions of shared/pathfinding/navmeshinfo/NavMeshInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/RefObject.h"
#include "types/ScrapHeap.h"

// @f4 0x14074c1b0  shared/pathfinding/navmeshinfo/NavMeshInfo.cpp:33
void BSNavmeshInfo_ctor(void* apThis);

void* NavMeshInfo_ctor(void* apThis)
{
	BSNavmeshInfo_ctor(apThis);
	return apThis;
}

// @f4 0x14074c1d0  shared/pathfinding/navmeshinfo/NavMeshInfo.cpp:42
struct NavMeshInfo_dtor_Object
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct NavMeshInfo_dtor_Target
{
    uint8_t unk00[0x1e8];
    uint64_t unk1e8;
};

extern "C" void BSNavmeshInfo_dtor();

extern "C" void NavMeshInfo_dtor(NavMeshInfo_dtor_Object* rcx)
{
    void* target = rcx->unk40;

    if (target != nullptr)
    {
        NavMeshInfo_dtor_Target* obj = (NavMeshInfo_dtor_Target*)target;
        obj->unk1e8 = 0;
        return BSNavmeshInfo_dtor();
    }
    else
    {
        return BSNavmeshInfo_dtor();
    }
}

// @f4 0x14074cd50  shared/pathfinding/navmeshinfo/NavMeshInfo.cpp:295
struct TargetStruct
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct DataStruct
{
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void NavMeshInfo_SetNavMesh(TargetStruct* self, DataStruct* data)
{
    if (data != nullptr)
    {
        self->unk40 = (void*)((uintptr_t)data + 0x28);
        return;
    }

    self->unk40 = nullptr;
}

// @f4 0x14074cd70  shared/pathfinding/navmeshinfo/NavMeshInfo.cpp:304
// Does nothing (an empty override or callback).
void NavMeshInfo_SetAltered()
{
}

// @f4 0x14074d070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshInfo_lambda_019986e9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfo_lambda_019986e9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshInfo_lambda_019986e9_operator_call

// @f4 0x14074d0f0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfo_lambda_050480f9_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14074d180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfo_lambda_862a1e8d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshInfo_lambda_862a1e8d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshInfo_lambda_862a1e8d_operator_call

// @f4 0x14074d1a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMeshInfo_lambda_862a1e8d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14074d230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfo_lambda_af45bc5b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool NavMeshInfo_lambda_af45bc5b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_NavMeshInfo_lambda_af45bc5b_operator_call

// @f4 0x14074d280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfo_lambda_af45bc5b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshInfo_lambda_af45bc5b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshInfo_lambda_af45bc5b_helper_func_cdecl

// @f4 0x14074d350  bscore/bstarrayalg.h:351
struct Array
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add_NavMeshInfo(void** item) throw();   // push back
    int AddUnique_BSPathingDoor(void** item);
};

int Array::AddUnique_BSPathingDoor(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add_NavMeshInfo(item);
    return result;
}

// @f4 0x14074d3f0  bscore/bstarrayalg.h:197
int32_t Find_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14074d440  bscore/bstarrayalg.h:220
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}

// @f4 0x14074d490  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_BSPathingDoor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_BSPathingDoor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_BSPathingDoor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BSPathingDoor

// @f4 0x14074d4c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NavMeshInfo {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_NavMeshInfo

// @f4 0x14074d520  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_NavMeshInfo(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_NavMeshInfo(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x14074d710
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCompressedNavmeshBounds_dtor(void*, int);

void* BSCompressedNavmeshBounds_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCompressedNavmeshBounds_dtor(apArg1, apArg2);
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

// @f4 0x14074d770  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_NavMeshInfo {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct BSPathingDoor {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    BSPathingDoor* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_NavMeshInfo(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray::BSTArray_Add_NavMeshInfo(const EntryPointer8& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_NavMeshInfo

// @f4 0x14074d7e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSPathingDoor {
struct BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSPathingDoorBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BSPathingDoor

// @f4 0x14074d860  bscore/BSTArray.inl:745
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Insert_NavMeshInfo {
// src: RTTI (class name)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    uint32_t* data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_unsigned_int_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, const uint32_t* aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, aiIndex, sizeof(uint32_t));
    if (ok)
    {
        uint32_t* slot = &array->data[aiIndex];
        if (slot)
            *slot = *aValue;
    }
    return ok;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Insert_NavMeshInfo

// @f4 0x14074d8d0  bscore/BSTArray.inl:1024
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_unsigned_int_BSScrapArrayAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 4);
    return callResult1;
}

// @f4 0x142a64af0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfo {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfo();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfo() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfo);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfo

// @f4 0x142a64b20  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshInfo()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a64b30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo

// @f4 0x142a64b40  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo);
}

// @f4 0x142a64b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo

// @f4 0x142a64b60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo);
}

// @f4 0x142a64b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo

// @f4 0x142a64b80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshInfo[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshInfo()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshInfo, 0);
}

// @f4 0x142bbdab0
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

// @f4 0x142bbdb10
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfo()
{
}

// @f4 0x142bbdb20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfo

// @f4 0x142bbdb30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfo()
{
}

// @f4 0x142bbdb40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfo

// @f4 0x142bbdb50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfo()
{
}
