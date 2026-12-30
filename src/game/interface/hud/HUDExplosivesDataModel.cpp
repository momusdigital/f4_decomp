// Functions of game/interface/hud/HUDExplosivesDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/CountedList.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/RegisteredObject.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/ReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/HUDExplosiveIndicatorData.h"
#include "enums/BSContainer.h"

// @f4 0x140a30900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExplosivesDataModel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDExplosivesDataModel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_3917b636_operator_call

// @f4 0x140a30950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExplosivesDataModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDExplosivesDataModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDExplosivesDataModel_lambda_4b841932_operator_call

// @f4 0x140a309c0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int HUDExplosivesDataModel_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140a30a20  bsmain/Setting.h:728
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t HUDExplosivesDataModel_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}

// @f4 0x140a30a60  game/interface/hud/HUDExplosivesDataModel.cpp:42
namespace ns_HUDExplosivesDataModel_ctor {
extern "C" void BSTValueEventSource_ExplosiveIndicatorResultEvent_ctor(void* self);
extern "C" void* nsHUDModes_QExplosiveIndicatorsModesA();
extern "C" void HUDModes_ctor(void* self, void* arg);
extern "C" void* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(void* self, void* arg);
extern "C" void BSTEventSource_HUDModeEvent_RegisterSink(void* self, void* arg);
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;
extern "C" void* HUDExplosivesDataModel_vftable;

struct HUDExplosivesDataModel {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x8];
};

extern "C" void* HUDExplosivesDataModel_ctor(HUDExplosivesDataModel* self)
{
    self->vftable = &HUDExplosivesDataModel_vftable;
    BSTValueEventSource_ExplosiveIndicatorResultEvent_ctor(&self->unk08);
    void* r = nsHUDModes_QExplosiveIndicatorsModesA();
    HUDModes_ctor(&self->unk38, r);
    void* ev = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
    if (ev == nullptr) {
        ev = BSTGlobalEvent_EventSource_HUDModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = ev;
    }
    BSTEventSource_HUDModeEvent_RegisterSink(static_cast<uint8_t*>(ev) + 0x10, self);
    return self;
}
}   // namespace ns_HUDExplosivesDataModel_ctor

// @f4 0x140a30eb0  game/interface/hud/HUDExplosivesDataModel.cpp:52
class QueuedItem;

// src: reasoned name. A queue at +0x38 of its owner.
class ItemQueue {
public:
    void HUDModes_OnHUDModesChanged(QueuedItem* item);  // queues one item
};

// src: reasoned name. A visitor that queues each item it is given and stops after the first.
class QueueItemVisitor {
public:
    uint32_t HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item);

    char unk00[0x38];
    ItemQueue queue;  // 38
};

// Queues the item and stops the walk (0).
uint32_t QueueItemVisitor::HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item)
{
    queue.HUDModes_OnHUDModesChanged(item);
    return 0;
}

// @f4 0x140a31320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExplosivesDataModel_lambda_13c83e8b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDExplosivesDataModel_lambda_13c83e8b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_13c83e8b_operator_call

// @f4 0x140a313a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExplosivesDataModel_lambda_02ef83cd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDExplosivesDataModel_lambda_02ef83cd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_02ef83cd_operator_call

// @f4 0x140a31430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExplosivesDataModel_lambda_d1f72492_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDExplosivesDataModel_lambda_d1f72492_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDExplosivesDataModel_lambda_d1f72492_operator_call

// @f4 0x140a31480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExplosivesDataModel_lambda_d1f72492_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDExplosivesDataModel_lambda_d1f72492_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDExplosivesDataModel_lambda_d1f72492_helper_func_cdecl

// @f4 0x140a31500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExplosivesDataModel_lambda_76b3d9fe_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDExplosivesDataModel_lambda_76b3d9fe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_76b3d9fe_operator_call

// @f4 0x140a31520  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDExplosivesDataModel_lambda_76b3d9fe_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x140a31560  game/ai/combat/Projectile.h:361
namespace ns_HUDExplosivesDataModel_lambda_598f664a_operator_call {
struct Item;

bool Projectile_Manager_IsProjectileCellAttached(Item* item);
int HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(void* target, Item* item);

struct Holder
{
    void* target;   // 0x00

    int HUDExplosivesDataModel_lambda_598f664a_operator_call(Item* item);
};

int Holder::HUDExplosivesDataModel_lambda_598f664a_operator_call(Item* aspProjectile)
{
    if (Projectile_Manager_IsProjectileCellAttached(aspProjectile))
        return HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(target, aspProjectile);
    return BSContainer::Continue;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_598f664a_operator_call

// @f4 0x140a31640  bscore/BSTArray.inl:653
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	float f4;
	float f8;
};

unsigned int BSTArray_Add_HUDExplosiveIndicatorData(Object* apThis, unsigned int auiArg1, float afArg2, float afArg3)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm38(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm38, capacity2, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}

// @f4 0x140a31860  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_HUDExplosiveIndicatorData {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive_HUDExplosiveIndicatorData(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_HUDExplosiveIndicatorData(SortedArray10* arArray, SortCompare10* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_HUDExplosiveIndicatorData(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0) {
            ArrayQuickSortRecursive_HUDExplosiveIndicatorData(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_HUDExplosiveIndicatorData

// @f4 0x140a31b70  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_HUDExplosiveIndicatorData {
struct HUDExplosiveIndicatorData
{
    HUDExplosiveIndicatorData& operator=(const HUDExplosiveIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk00 = arOther.unk00;
            unk04 = arOther.unk04;
            unk08 = arOther.unk08;
        }
        return *this;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a31b70
template <>
template <>
bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDExplosiveIndicatorData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_HUDExplosiveIndicatorData

// @f4 0x140a31cf0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a31d40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a31d90  bscore/bstarrayalg.h:197
namespace ns_Find_ExplosiveIndicatorResultEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ExplosiveIndicatorResultEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ExplosiveIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a31de0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ExplosiveIndicatorResultEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ExplosiveIndicatorResultEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a31e40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_598f664a {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_598f664a(FilteredElementArray* array, FilterVisitor** functor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_598f664a

// @f4 0x140a31fd0  game/ai/combat/Projectile.h:354
namespace ns_Projectile_Manager_ForEachProjectile_lambda_e0dea8c4 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;


template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};


// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// src: PC_PDB_2019 0x140a30ef0
class ExplosiveIndicatorCollector {
public:
    ForEachResult operator()(TESObjectREFR* const& reference) const throw(); // Q14: The collector has no unwind path.
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140a31fd0
template <>
void Projectile::Manager::ForEachProjectile(
    const ExplosiveIndicatorCollector& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_e0dea8c4

// @f4 0x140a32170  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_28899d4a {
// LoadedReferenceMap_ForEachRef_lambda_28899d4a: adds a_item to the locked list under the list's lock.


void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTScatterTableBase_ForEachImpl_lambda_261214bc(void** a_item) throw();
};

struct LoadedReferenceMap
{
    void LoadedReferenceMap_ForEachRef_lambda_28899d4a(void* a_item);

    ReadWriteLock lock;
    unsigned char pad08[8];
    ItemList items;
};

void LoadedReferenceMap::LoadedReferenceMap_ForEachRef_lambda_28899d4a(void* arFunctor)
{
    ScopedLock locker(&lock);
    void* item = arFunctor;
    items.BSTScatterTableBase_ForEachImpl_lambda_261214bc(&item);
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_28899d4a

// @f4 0x140a321b0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a321e0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExplosiveIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExplosiveIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a32210  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a32240  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ExplosiveIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ExplosiveIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ExplosiveIndicatorResultEvent

// @f4 0x140a32270  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a322d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a32330  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ExplosiveIndicatorResultEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_ExplosiveIndicatorResultEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ExplosiveIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a32390  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ExplosiveIndicatorResultEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_ExplosiveIndicatorResultEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a323f0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ExplosiveIndicatorResultEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent[];
Manager* BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(void* storage, void* source);
void BSTEventSource_ExplosiveIndicatorResultEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ExplosiveIndicatorResultEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = manager;
    }
    BSTEventSource_ExplosiveIndicatorResultEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ExplosiveIndicatorResultEvent

// @f4 0x140a32440  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_HUDExplosiveIndicatorData {
uint32_t ArrayPartitionRecursive_HUDExplosiveIndicatorData(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_HUDExplosiveIndicatorData(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_HUDExplosiveIndicatorData(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_HUDExplosiveIndicatorData(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_HUDExplosiveIndicatorData(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_HUDExplosiveIndicatorData(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_HUDExplosiveIndicatorData

// @f4 0x140a32530  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a32550  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ExplosiveIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ExplosiveIndicatorResultEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a32570  bscore/BSTArray.inl:102
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A 12-byte item: three 32-bit values.
struct Unknown_Item {
    float x;
    float y;
    float z;
};

static const uint32_t kUnknown_ItemSize = 0xc;

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 12-byte items on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }

    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, kUnknown_ItemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Add(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the items of other.
Unknown::Unknown(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel

// @f4 0x140a32670  bscore/BSTArray.inl:43
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel_2

// @f4 0x140a326f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A326F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A326F0();
};

// Starts unlocked with empty lists.
LockedLists140A326F0::LockedLists140A326F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_ctor

// @f4 0x140a32760  bscore/bstevent.h:126
namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A32760 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A32760();
};

// Starts unlocked with empty lists.
LockedLists140A32760::LockedLists140A32760() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_ctor

// @f4 0x140a327d0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel

// @f4 0x140a328e0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDExplosiveIndicatorDataArray_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTValueEvent_HUDExplosiveIndicatorDataArray_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTValueEvent_HUDExplosiveIndicatorDataArray_ctor

// @f4 0x140a32910  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ctor {
extern "C" void* BSTValueEventSource_ExplosiveIndicatorResultEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_ExplosiveIndicatorResultEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_ExplosiveIndicatorResultEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VExplosiveIndicatorResultE value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_ExplosiveIndicatorResultEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent + 0x10, this);
    BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ctor

// @f4 0x140a32ae0  game/interface/hud/HUDEvents.h:523
namespace ns_ExplosiveIndicatorResultEvent_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct ExplosiveIndicatorResultEvent {
    char value[0x18];  // 00
    bool OptionalValue_hasValue;       // 18
};

void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(ExplosiveIndicatorResultEvent* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
ExplosiveIndicatorResultEvent* ExplosiveIndicatorResultEvent_ctor(ExplosiveIndicatorResultEvent* optional)
{
    optional->OptionalValue_hasValue = false;
    BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(optional);
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_ExplosiveIndicatorResultEvent_ctor

// @f4 0x140a32b30
namespace ns_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel {
void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(void* apThis);

void* HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel(void* apThis)
{
	BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(apThis);
	return apThis;
}
}   // namespace ns_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel

// @f4 0x140a32b50
namespace ns_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct HUDExplosiveIndicatorDataArray { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
HUDExplosiveIndicatorDataArray* HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel_2(HUDExplosiveIndicatorDataArray* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_HUDExplosiveIndicatorDataArray_ctor_HUDExplosivesDataModel_2

// @f4 0x140a32b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a32bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ExplosiveIndicatorResultEvent {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ExplosiveIndicatorResultEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::BSTArray_dtor_BSTEventSink_ExplosiveIndicatorResultEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a32bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_dtor {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDExplosiveIndicatorDataArray::BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_dtor

// @f4 0x140a32c90
namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor

// @f4 0x140a32d30
namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ExplosiveIndicatorResultEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ExplosiveIndicatorResultEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_dtor

// @f4 0x140a32dd0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_HUDExplosiveIndicatorDataArray_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_dtor

// @f4 0x140a32e70
namespace ns_BSTValueEvent_HUDExplosiveIndicatorDataArray_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTValueEvent_HUDExplosiveIndicatorDataArray_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEvent_HUDExplosiveIndicatorDataArray_dtor

// @f4 0x140a32f30
namespace ns_BSTGlobalEvent_EventSource_dtor_ExplosiveIndicatorResultEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_ExplosiveIndicatorResultEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_ExplosiveIndicatorResultEvent()
{
    BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ExplosiveIndicatorResultEvent

// @f4 0x140a32f60
namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_dtor {
void BSTEventSource_ExplosiveIndicatorResultEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;

void BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ExplosiveIndicatorResultEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_dtor

// @f4 0x140a32f90
namespace ns_ExplosiveIndicatorResultEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct ExplosiveIndicatorResultEvent {
    PlainHeapArray OptionalValue;  // 00
    bool OptionalValue_hasValue;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void ExplosiveIndicatorResultEvent_dtor(ExplosiveIndicatorResultEvent* optional)
{
    if (optional->OptionalValue_hasValue) {
        if (optional->OptionalValue.data) {
            optional->OptionalValue.Deallocate();
            optional->OptionalValue.size = 0;
        }
        BSTArrayBase_dtor(&optional->OptionalValue);
        BSTArrayHeapAllocator_dtor(&optional->OptionalValue);
        optional->OptionalValue_hasValue = false;
    }
}
}   // namespace ns_ExplosiveIndicatorResultEvent_dtor

// @f4 0x140a32fd0
namespace ns_HUDExplosiveIndicatorDataArray_dtor {
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(HUDExplosiveIndicatorDataArray* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void HUDExplosiveIndicatorDataArray_dtor(HUDExplosiveIndicatorDataArray* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_HUDExplosiveIndicatorDataArray_dtor

// @f4 0x140a331c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ExplosiveIndicatorResultEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140a33210
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ExplosiveIndicatorResultEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ExplosiveIndicatorResultEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ExplosiveIndicatorResultEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_scalar_deleting_dtor

// @f4 0x140a33270
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
};

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};


void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor(BSSpinLock* data);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: a global singleton that is
// torn down when the singleton manager is killed.
class ExplosiveIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    ExplosiveIndicatorEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExplosiveIndicatorResultEvent(uint32_t flags);

    uint64_t unk08;
    BSSpinLock source;  // 0x10
};

extern ExplosiveIndicatorEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;

// Deleting destructor: destroys the source, then the sink base, clears the singleton, and frees the object when asked to.
ExplosiveIndicatorEventSource* ExplosiveIndicatorEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExplosiveIndicatorResultEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_dtor(&source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a332e0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExplosiveIndicatorResultEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ExplosiveIndicatorResultEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfExplosiveIndicatorResultEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfExplosiveIndicatorResultEvent(void* object, uint32_t flags) {
    BSTEventSource_ExplosiveIndicatorResultEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExplosiveIndicatorResultEvent

// @f4 0x140a33350
namespace ns_HUDExplosiveIndicatorDataArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct HUDExplosiveIndicatorDataArray {
    BSTArrayHeapAllocator allocator;
    uint32_t ActiveExplosivesA_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* HUDExplosiveIndicatorDataArray_scalar_deleting_dtor(HUDExplosiveIndicatorDataArray* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->ActiveExplosivesA_iSize = 0;
    }
    BSTArrayBase_dtor(&object->ActiveExplosivesA_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_HUDExplosiveIndicatorDataArray_scalar_deleting_dtor

// @f4 0x140a333d0
namespace ns_HUDExplosivesDataModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDExplosivesDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDExplosivesDataModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDExplosivesDataModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDExplosivesDataModel_scalar_deleting_dtor

// @f4 0x140a33430  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33490  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_ExplosiveIndicatorResultEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_ExplosiveIndicatorResultEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a334f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Add {

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDExplosiveIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDExplosiveIndicatorDataArray::Add(const HUDExplosiveIndicatorData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDExplosiveIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDExplosiveIndicatorData*>(data)[index]) HUDExplosiveIndicatorData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Add

// @f4 0x140a33570  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a335b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ExplosiveIndicatorResultEvent {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a335f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDExplosiveIndicatorData {
// A BSTArray of 0xc-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArrayC : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xc-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDExplosiveIndicatorData(HeapArrayC* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0xc);
}
}   // namespace ns_BSTArray_AddUninitialized_HUDExplosiveIndicatorData

// @f4 0x140a33630  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent {
extern __int64 BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern __int64 BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(__int64, __int64);
__int64 BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(__int64, __int64);
void BSTEventSource_ExplosiveIndicatorResultEvent_Notify(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);

void BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    BSSpinLock_Lock(ptr, 0);
    if (*(unsigned char*)(obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(value2, value);
        value3 = BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
            BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = value3;
        }
        BSTEventSource_ExplosiveIndicatorResultEvent_Notify(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
            BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = value5;
        }
        BSTEventSource_ExplosiveIndicatorResultEvent_Notify(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    BSTArrayHeapAllocator_dtor(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)(ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)(ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)(ptr + 4));
    }
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent

// @f4 0x140a33790  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a337c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ExplosiveIndicatorResultEvent {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a337f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Clear {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HUDExplosiveIndicatorDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Clear

// @f4 0x140a33820  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ClearValue {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_HUDExplosiveIndicatorDataArray_ClearValue(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ClearValue

// @f4 0x140a33930  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalPlacedF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(OptionalPlacedF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_HUDExplosiveIndicatorDataArray_Create(OptionalPlacedF18* optional)
{
    if (optional) {
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_Create

// @f4 0x140a339b0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_DestructValue {
// A BSTArray on the engine heap (items need no destructor).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one (+0x18).
struct OptionalPlainHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Frees the
// array's block, runs its base destructors and marks the optional empty.
void BSTOptional_HUDExplosiveIndicatorDataArray_DestructValue(OptionalPlainHeapArray* optional)
{
    PlainHeapArray* array = &optional->array;
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
    optional->present = false;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_DestructValue

// @f4 0x140a339f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0xc bytes
// through a temporary heap-allocator functor.
void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0xc);
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140a33a30  bscore/BSTOptional.h:306
// src: reasoned name. What the check fills in (unused here).
struct CheckScratch {
    void* value;  // 00
};

// src: reasoned name. A checker enabled by the flag at +0x18.
struct EnabledChecker {
    char unk00[0x18];
    bool enabled;  // 18
};

bool CompareArrays_HUDExplosiveIndicatorData(void* subject, EnabledChecker* checker, CheckScratch* scratch);  // the check

// src: reasoned name (one instance of a template). Whether the checker is enabled and the subject passes its check.
bool BSTOptional_HUDExplosiveIndicatorDataArray_IsEqualValue(EnabledChecker* checker, void* subject)
{
    if (checker->enabled) {
        CheckScratch scratch;
        if (CompareArrays_HUDExplosiveIndicatorData(subject, checker, &scratch)) {
            return true;
        }
    }
    return false;
}

// @f4 0x140a33a60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSTValueRequestEvent() {
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33a90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ExplosiveIndicatorResultEvent {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33ac0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33af0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ExplosiveIndicatorResultEvent {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ExplosiveIndicatorResultEvent

// @f4 0x140a33b20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33b50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ExplosiveIndicatorResultEvent {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ExplosiveIndicatorResultEvent

// @f4 0x140a33b80  bscore/bstevent.h:207
namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ExplosiveIndicatorResultEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ExplosiveIndicatorResultEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_Notify

// @f4 0x140a33fb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ExplosiveIndicatorResultEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ExplosiveIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a33ff0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ExplosiveIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ProcessEvent

// @f4 0x140a34090  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner
{
    bool BSTValueEventSource_ExplosiveIndicatorResultEvent_QHasValue();

    uint8_t    unk00[0x20];
    bool       flag; // 0x20
    uint8_t    pad21[7];
    BSSpinLock lock; // 0x28
};

// Reads the flag under the lock.
bool Owner::BSTValueEventSource_ExplosiveIndicatorResultEvent_QHasValue()
{
    Locker locker(&lock);
    bool result = flag;
    locker.Release();
    return result;
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_QHasValue

// @f4 0x140a34190  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_ExplosiveIndicatorResultEvent {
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
void BSTEventSource_RegisterSink_ExplosiveIndicatorResultEvent(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RegisterSink_ExplosiveIndicatorResultEvent

// @f4 0x140a34340  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x140a343a0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_ExplosiveIndicatorResultEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a34400  bscore/BSTArray.inl:451
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140a34440  bscore/BSTArray.inl:380
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem() : a(0), b(0), c(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x140a34440
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            ConstructRange(uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_SetSize

// @f4 0x140a34530  bscore/BSTOptional.h:242
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_SetValue {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct ExchangedOptional {
    char value[0x18];  // 00
    bool present;      // 18
};

void BSTArray_CopyTo_HUDExplosiveIndicatorData(void* target, ExchangedOptional* optional);  // copies the held value out
void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(ExchangedOptional* optional, void* source);  // constructs the value from the source

// src: reasoned name (one instance of a template). When a value is held, copies it out to the target; otherwise
// constructs it from the target and marks it held.
void BSTOptional_HUDExplosiveIndicatorDataArray_SetValue(ExchangedOptional* optional, void* arValue)
{
    if (optional->present) {
        BSTArray_CopyTo_HUDExplosiveIndicatorData(arValue, optional);
    } else {
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_SetValue

// @f4 0x140a34600  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_SetValueIfDifferent {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x28.
struct LockedValueOwner28 {
    void* vtable;          // 00
    char value[0x20];      // 08
    BSSpinLock lock;       // 28
};

bool BSTOptional_HUDExplosiveIndicatorDataArray_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent(LockedValueOwner28* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_ExplosiveIndicatorResultEvent_SetValueIfDifferent(LockedValueOwner28* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_HUDExplosiveIndicatorDataArray_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_SetValueIfDifferent

// @f4 0x140a34690  bscore/BSTArray.inl:1300
namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Swap {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Swap(SwappedItemArrayC* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    SwappedItemC scratch;
    BSTArrayInternal_SwapElements(&array->items[aiIndex1], &array->items[aiIndex2], &scratch, sizeof(SwappedItemC));
}
}   // namespace ns_BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_Swap

// @f4 0x140a346d0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_HUDExplosiveIndicatorData_12_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_HUDExplosiveIndicatorData_12_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 12);
}
}   // namespace ns_BSTArrayInternal_SwapItems_HUDExplosiveIndicatorData_12_Swap

// @f4 0x140a346f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_ExplosiveIndicatorResultEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_ExplosiveIndicatorResultEvent

// @f4 0x142a79f70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExplosivesDataModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExplosivesDataModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExplosivesDataModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExplosivesDataModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExplosivesDataModel

// @f4 0x142a79fa0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDExplosivesDataModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a79fb0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a7a000  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel

// @f4 0x142a7a010  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel

// @f4 0x142a7a020  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel {
typedef void (*ExitCallback)();

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel();
int atexit_atonexit(ExitCallback callback);

int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel

// @f4 0x142a7a030  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDExplosivesDataModel {
extern float DEG_1_HUDExplosivesDataModel;
extern float real_41700000;
extern float DEG_15_HUDExplosivesDataModel;

void init_DEG_15_HUDExplosivesDataModel()
{
	DEG_15_HUDExplosivesDataModel = real_41700000 * DEG_1_HUDExplosivesDataModel;
}
}   // namespace ns_init_DEG_15_HUDExplosivesDataModel

// @f4 0x142a7a050  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDExplosivesDataModel {
extern float DEG_TO_RAD_HUDExplosivesDataModel;
extern float DEG_1_HUDExplosivesDataModel;

void init_DEG_1_HUDExplosivesDataModel()
{
    DEG_1_HUDExplosivesDataModel = DEG_TO_RAD_HUDExplosivesDataModel;
}
}   // namespace ns_init_DEG_1_HUDExplosivesDataModel

// @f4 0x142a7a070  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDExplosivesDataModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDExplosivesDataModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDExplosivesDataModel, 0);
}

// @f4 0x142a7a080  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDExplosivesDataModel {
extern float fHk2BSScaleSC_HUDExplosivesDataModel;
extern float fBS2HkScaleSC_HUDExplosivesDataModel;

float init_bhkConvert_fBS2HkScaleSC_HUDExplosivesDataModel()
{
    fBS2HkScaleSC_HUDExplosivesDataModel = 1.0f / fHk2BSScaleSC_HUDExplosivesDataModel;
    return 1.0f / fHk2BSScaleSC_HUDExplosivesDataModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDExplosivesDataModel

// @f4 0x142a7a260  bspathfinding/MovementDefines.h:247
extern float DEG_15_HUDExplosivesDataModel;
extern float fMaxAngleToConsiderForwardC_HUDExplosivesDataModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDExplosivesDataModel()
{
    fMaxAngleToConsiderForwardC_HUDExplosivesDataModel = DEG_15_HUDExplosivesDataModel;
}

// @f4 0x142a7a280  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDExplosivesDataModel {
extern float DEG_1_HUDExplosivesDataModel;
extern float fSmallAngleS_HUDExplosivesDataModel;

void init_Movement_Constants_fSmallAngleS_HUDExplosivesDataModel()
{
    fSmallAngleS_HUDExplosivesDataModel = DEG_1_HUDExplosivesDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDExplosivesDataModel

// @f4 0x142a7a2a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDExplosivesDataModel {
extern float DEG_1_HUDExplosivesDataModel;
extern float fSmallAngleSpeedS_HUDExplosivesDataModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDExplosivesDataModel()
{
    fSmallAngleSpeedS_HUDExplosivesDataModel = DEG_1_HUDExplosivesDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDExplosivesDataModel

// @f4 0x142a7a2c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDExplosivesDataModel {
extern float fBS2HkScaleSC_HUDExplosivesDataModel;
extern float vBS2HkScaleSC_HUDExplosivesDataModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDExplosivesDataModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDExplosivesDataModel;

void init_bhkConvert_vBS2HkScaleSC_HUDExplosivesDataModel()
{
	vBS2HkScaleSC_HUDExplosivesDataModel = fBS2HkScaleSC_HUDExplosivesDataModel;
	vBS2HkScaleSC_m128_f32_1_HUDExplosivesDataModel = fBS2HkScaleSC_HUDExplosivesDataModel;
	vBS2HkScaleSC_m128_f32_2_HUDExplosivesDataModel = fBS2HkScaleSC_HUDExplosivesDataModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDExplosivesDataModel

// @f4 0x142a7a2f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDExplosivesDataModel {
extern float fHk2BSScaleSC_HUDExplosivesDataModel;
extern float vHk2BSScaleSC_HUDExplosivesDataModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDExplosivesDataModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDExplosivesDataModel;

void init_bhkConvert_vHk2BSScaleSC_HUDExplosivesDataModel()
{
	vHk2BSScaleSC_HUDExplosivesDataModel = fHk2BSScaleSC_HUDExplosivesDataModel;
	vHk2BSScaleSC_m128_f32_1_HUDExplosivesDataModel = fHk2BSScaleSC_HUDExplosivesDataModel;
	vHk2BSScaleSC_m128_f32_2_HUDExplosivesDataModel = fHk2BSScaleSC_HUDExplosivesDataModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDExplosivesDataModel

// @f4 0x142bc8ac0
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

// @f4 0x142bc8b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDExplosivesDataModel

// @f4 0x142bc8b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDExplosivesDataModel

// @f4 0x142bc8b40
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDExplosivesDataModel()
{
}
