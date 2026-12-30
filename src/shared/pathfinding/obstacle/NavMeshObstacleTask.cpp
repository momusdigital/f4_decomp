// Functions of shared/pathfinding/obstacle/NavMeshObstacleTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/CountedList.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "shared/RefCounted.h"
#include "types/ObstacleTaskNavMeshOperation.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x140766510  bsmain/BSModelDB.h:365
// Capture object for the obstacle-task navigation-mesh operation lambda.
struct ObstacleTaskCapture {
    const void* sourceHandleList;  // captured handle-list pointer (pEntry)
    const void* newEntry;          // captured resource-entry pointer
};

ObstacleTaskCapture* NavMeshObstacleTask_lambda_3763db3e_ctor(ObstacleTaskCapture* self, const void* sourceHandleList, const void* newEntry)
{
    self->sourceHandleList = sourceHandleList;
    self->newEntry = newEntry;
    return self;
}

// @f4 0x140766530  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool NavMeshObstacleTask_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::NavMeshObstacleTask_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140766570  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:50
namespace ns_ObstacleTaskNavMeshOperation_PrintDebugText {
// src: PC_PDB_2019 (enum name)
enum DEBUGTEXT_LOCATION {
    DEBUGTEXT_LOCATION_0 = 0  // src: reasoned name
};

// src: PC_PDB_2019 (enum name), values from the debug strings
enum OBSTACLE_TASK_TYPE {
    OBSTACLE_TASK_ADD_OBSTACLE = 0x10,
    OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE = 0x11,
    OBSTACLE_TASK_REMOVE_OBSTACLE = 0x20,
    OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE = 0x21,
    OBSTACLE_TASK_ADD_DOOR = 0x30,
    OBSTACLE_TASK_REMOVE_DOOR = 0x40
};

// src: PC_PDB_2019 (class name)
class IDebugText {
public:
    virtual void Unk00();
    virtual void Reset();
    virtual void SkipLine();
    virtual void Unk03();
    virtual void Unk04();
    virtual void VAPrintX();
    // src: reasoned name
    virtual void Printf(DEBUGTEXT_LOCATION location, uint32_t lineCount, const char* format, ...);
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleData {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t pColObj_m_pObject;
    uint64_t spCoverData_m_pObject;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t iLastUpdateTime;
    uint32_t id;  // 118 // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class ObstacleTaskNavMeshOperation {
public:
    // src: PC_PDB_2019 0x140766570
    void PrintDebugText(DEBUGTEXT_LOCATION location, IDebugText* text);

    BSNavmeshObstacleData* obstacle;  // 00 NiPointer<BSNavmeshObstacleData>
    OBSTACLE_TASK_TYPE type;          // 08
};

// src: PC_PDB_2019 0x140766570
void ObstacleTaskNavMeshOperation::PrintDebugText(DEBUGTEXT_LOCATION aLoc, IDebugText* apText)
{
    const char* format;
    switch (type) {
    case OBSTACLE_TASK_ADD_OBSTACLE:
        format = "\tAdd Obstacle %08x";
        break;
    case OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE:
        format = "\tAdd Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE:
        format = "\tRemove Obstacle %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE:
        format = "\tRemove Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_ADD_DOOR:
        format = "\tAdd Door %08x";
        break;
    case OBSTACLE_TASK_REMOVE_DOOR:
        format = "\tRemove Door %08x";
        break;
    default:
        return;
    }
    apText->Printf(aLoc, 1, format, obstacle->id);
}
}   // namespace ns_ObstacleTaskNavMeshOperation_PrintDebugText

// @f4 0x1407666b0  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:92
namespace ns_ObstacleTaskData_dtor {
struct BSNavmesh
{
    virtual void unk00(int flags) = 0;
    long uiRefCount;
};

struct Child
{
    uint64_t unk00;
    uint64_t unk08;
};

struct ObstacleTaskData;

extern uint8_t ObstacleTaskData_vftable[];

void BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_dtor(Child* child);
void BSTaskJobber_Task_dtor(ObstacleTaskData* obj);

static inline void ReleaseRef(BSNavmesh* obj)
{
    if (obj != 0 && _InterlockedDecrement(&obj->uiRefCount) == 0)
        obj->unk00(1);
}

struct ObstacleTaskData
{
    void* vtable;
    uint64_t pNext;
    uint64_t pOwner;
    uint64_t pInfo;
    BSNavmesh* spSrcMesh;
    BSNavmesh* spNewNavMesh;
    Child Operations;

    __forceinline ~ObstacleTaskData()
    {
        vtable = ObstacleTaskData_vftable;
        BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_dtor(&Operations);
        ReleaseRef(spNewNavMesh);
        ReleaseRef(spSrcMesh);
        BSTaskJobber_Task_dtor(this);
    }
};

void ObstacleTaskData_dtor(ObstacleTaskData* obj)
{
    obj->~ObstacleTaskData();
}
}   // namespace ns_ObstacleTaskData_dtor

// @f4 0x140766ca0  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:365
namespace ns_ObstacleTaskData_SortOperations {


template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& arCompare)
{
    if (arArray.size > 1)
    {
        unsigned right = arArray.size - 1;
        if (right == 0)
            return;
        unsigned pivot = ArrayPartitionRecursive<T, F, A>(arArray, arCompare, 0, right);
        if (pivot != 0)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, 0, pivot - 1);
        if (pivot < arArray.size - 1)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, pivot + 1, right);
    }
}

class ObstacleTaskData
{
public:
    char pad[0x30];
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;

    static int SortOperationsFunction(const ObstacleTaskNavMeshOperation& a, const ObstacleTaskNavMeshOperation& b);
    void SortOperations();
};

// src: PC_PDB_2019 0x140766ca0
void ObstacleTaskData::SortOperations()
{
    ArrayQuickSort<ObstacleTaskNavMeshOperation, int(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&), BSTArrayHeapAllocator>(Operations, SortOperationsFunction);
}
}   // namespace ns_ObstacleTaskData_SortOperations

// @f4 0x1407671b0  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:98
struct RefCountedObject {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct RefHolderSource {
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedObject* object;
};

bool ObstacleTaskData_GetSrcNavMesh(RefHolderSource* source, RefCountedObject** target)
{
    RefCountedObject* incoming = source->object;
    if (incoming != 0) {
        RefCountedObject* previous = *target;
        if (incoming != previous) {
            _InterlockedIncrement(&incoming->refCount);
            *target = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
        return true;
    }
    return false;
}

// @f4 0x140767200  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:113
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct Slot
{
    RefObject* pointer;
};

struct Holder
{
    uint8_t unknown000[0x28];
    RefObject* pointer;
};

bool ObstacleTaskData_GetNewNavMesh(Holder* object, Slot* slot)
{
    RefObject* next = object->pointer;
    if (next != NULL)
    {
        RefObject* previous = slot->pointer;
        if (next != previous)
        {
            _InterlockedIncrement(&next->refCount);
            slot->pointer = next;
            if (previous != NULL)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->unknown000(1);
            }
        }
        return true;
    }
    return false;
}

// @f4 0x140767250  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:551
namespace ns_ObstacleTaskData_PrintDebugText {
struct ObstacleTaskData;
struct IDebugText;

struct ObstacleTaskData
{
    uint8_t pad0[0x18];
    BSNavmeshInfo* pInfo;
    uint8_t pad20[0x10];
    void* Operations_pBuffer;
    uint8_t pad38[0x8];
    unsigned int Operations_iSize;
    void PrintDebugText(int apArg2, IDebugText* apText);
};

struct IDebugText
{
    virtual void vf0();
    virtual void Reset();
    virtual void SkipLine();
    virtual void vf3();
    virtual void vf4();
    virtual void VAPrintX();
    virtual void PrintLine(int, int, const char*, int);
};


extern char str_Navmesh_08x[];

void ObstacleTaskNavMeshOperation_PrintDebugText(void*, int, IDebugText*);

void ObstacleTaskData::PrintDebugText(int aLoc, IDebugText* apText)
{
    apText->PrintLine(aLoc, 1, str_Navmesh_08x, pInfo->NavMeshID);
    unsigned int i = 0;
    if (i < Operations_iSize)
    {
        do
        {
            ObstacleTaskNavMeshOperation_PrintDebugText((uint8_t*)Operations_pBuffer + (((unsigned __int64)i * 3) * 8), aLoc, apText);
            i++;
        } while (i < Operations_iSize);
    }
}
}   // namespace ns_ObstacleTaskData_PrintDebugText

// @f4 0x1407672f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleTask_lambda_7acd94d2_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshObstacleTask_lambda_7acd94d2_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleTask_lambda_7acd94d2_operator_call

// @f4 0x140767370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleTask_lambda_eca1eacd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshObstacleTask_lambda_eca1eacd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleTask_lambda_eca1eacd_operator_call

// @f4 0x140767460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleTask_lambda_3e3cb610_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleTask_lambda_3e3cb610_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshObstacleTask_lambda_3e3cb610_operator_call

// @f4 0x1407674b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleTask_lambda_3e3cb610_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140767530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleTask_lambda_fb4f5246_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshObstacleTask_lambda_fb4f5246_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleTask_lambda_fb4f5246_operator_call

// @f4 0x140767550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleTask_lambda_fb4f5246_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMeshObstacleTask_lambda_fb4f5246_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleTask_lambda_fb4f5246_helper_func_cdecl

// @f4 0x1407675c0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_ObstacleTaskNavMeshOperation {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* pPtr; };
enum OBSTACLE_TASK_TYPE : int;
enum OBSTACLE_TASK_RESULT : int;
class ObstacleTaskNavMeshOperation {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    OBSTACLE_TASK_TYPE eType;
    OBSTACLE_TASK_RESULT eResult;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMesh;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int OperationOrder(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&);

template <>
// src: PC_PDB_2019 0x1407675c0
unsigned ArrayPartitionRecursive(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>& arArray,
                                 OperationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObstacleTaskNavMeshOperation& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObstacleTaskNavMeshOperation)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_ObstacleTaskNavMeshOperation

// @f4 0x1407676b0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation {
struct SortContext;

// Array sorted in place by a quicksort (BSTArray layout).
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(SortContext* context, uint32_t low, uint32_t high);
};

uint32_t ArrayPartitionRecursive_ObstacleTaskNavMeshOperation(SortableArray* array, SortContext* context, uint32_t low, uint32_t high);

// Quicksorts the elements in [low, high]: partitions, then sorts each side.
void SortableArray::ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(SortContext* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        uint32_t pivot = ArrayPartitionRecursive_ObstacleTaskNavMeshOperation(this, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(arFunctor, aiLowIndex, pivot - 1);
        if (pivot < size - 1)
            ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(arFunctor, pivot + 1, aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation

// @f4 0x140767740  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ObstacleTaskNavMeshOperation {
uint32_t ArrayPartitionRecursive_ObstacleTaskNavMeshOperation(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ObstacleTaskNavMeshOperation(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_ObstacleTaskNavMeshOperation(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_ObstacleTaskNavMeshOperation(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_ObstacleTaskNavMeshOperation

// @f4 0x1407677d0  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x140767850  shared/pathfinding/obstacle/NavMeshObstacleTask.h:80
namespace ns_ObstacleTaskNavMeshOperation_ctor {
// src: PC_PDB_2019 0x140767850

class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};


// Pointer member volatile so assign keeps DecRef of a prior null (L0345-style counted assign).
template <class T>
class NiPointer {
public:
	T* volatile m_pObject;
};

template <class T>
class BSTSmartPointer {
public:
	T* volatile pPtr;
};

enum OBSTACLE_TASK_TYPE {};
enum OBSTACLE_TASK_RESULT {};

// Layout from pack PDB / matched Clear 0x140767c00.  src: PC_PDB_2019 0x140767850
class ObstacleTaskNavMeshOperation {
public:
	ObstacleTaskNavMeshOperation(
		const NiPointer<BSNavmeshObstacleData>& apObstacle,
		OBSTACLE_TASK_TYPE aeType,
		BSTSmartPointer<BSNavmesh>& aspNavMesh);

	NiPointer<BSNavmeshObstacleData> spObstacle;  // 00
	OBSTACLE_TASK_TYPE eType;                     // 08
	OBSTACLE_TASK_RESULT eResult;                 // 0C
	BSTSmartPointer<BSNavmesh> spNavMesh;         // 10
};

ObstacleTaskNavMeshOperation::ObstacleTaskNavMeshOperation(
	const NiPointer<BSNavmeshObstacleData>& apObstacle,
	OBSTACLE_TASK_TYPE aeType,
	BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
	spObstacle.m_pObject = nullptr;
	spNavMesh.pPtr = nullptr;

	{
		BSNavmeshObstacleData* pOld = spObstacle.m_pObject;
		BSNavmeshObstacleData* pNew = apObstacle.m_pObject;
		if (pOld != pNew) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->m_uiRefCount));
			}
			spObstacle.m_pObject = pNew;
			if (pOld) {
				uint32_t uiNew = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->m_uiRefCount));
				if (uiNew == 0) {
					pOld->DeleteThis();
				}
			}
		}
	}

	eType = aeType;

	{
		BSNavmesh* pNew = aspNavMesh.pPtr;
		BSNavmesh* pOld = spNavMesh.pPtr;
		if (pNew != pOld) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
			}
			spNavMesh.pPtr = pNew;
			if (pOld) {
				uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount));
				if (uiNewRefCount == 0) {
					delete pOld;
				}
			}
		}
	}
}
}   // namespace ns_ObstacleTaskNavMeshOperation_ctor

// @f4 0x1407678f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_dtor {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};


class BSNavmeshObstacleData : public NiRefObject {
};

// Element layout from the PDB (via ctor 0x140767850) / matched Clear 0x140767c00.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// Base destructors are not in the shared header yet; call by pack placeholder.
void BSTArrayBase_dtor(BSTArrayBase* apSelf);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apSelf);

// src: PC_PDB_2019 0x1407678f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	~BSTArray();
};

// Destroys every element, frees the heap block, clears the count, then runs the two base destructors.
// Release order matches the verified Clear at 0x140767c00.
// src: PC_PDB_2019 0x1407678f0
template <>
BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::~BSTArray()
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		Deallocate();
		size = 0;
	}
	BSTArrayBase_dtor(this);
	BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_dtor

// @f4 0x140767980
namespace ns_ObstacleTaskNavMeshOperation_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class BSNavmesh
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x10 (deleted through its first virtual, the deleting destructor).
struct ObstacleTaskNavMeshOperation
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	NiPointer<BSNavmesh> m_second;  // 10

	void ObstacleTaskNavMeshOperation_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void ObstacleTaskNavMeshOperation::ObstacleTaskNavMeshOperation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_ObstacleTaskNavMeshOperation_dtor

// @f4 0x1407679d0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_NavMeshObstacleTask {
// A reference-counted object; slot 0 is its deleting destructor.
struct BSNavmesh {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    BSNavmesh* object;

    SmartPointer* BSTSmartPointer_operator_assign_NavMeshObstacleTask(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_NavMeshObstacleTask(const SmartPointer& aRhs)
{
    BSNavmesh* newObject = aRhs.object;
    BSNavmesh* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NavMeshObstacleTask

// @f4 0x140767a40
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ObstacleTaskData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObstacleTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ObstacleTaskData_dtor(apArg1, apArg2);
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

// @f4 0x140767aa0
namespace ns_ObstacleTaskNavMeshOperation_scalar_deleting_dtor {
struct ObstacleTaskNavMeshOperation;
struct BSNavmesh;
struct BSNavmeshObstacleData;

struct ObstacleTaskNavMeshOperation
{
    BSNavmeshObstacleData* spObstacle; // +0x0
    uint8_t pad8[0x8];
    BSNavmesh* spNavMesh; // +0x10
};

struct BSNavmesh
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct BSNavmeshObstacleData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObstacleTaskNavMeshOperation_scalar_deleting_dtor(ObstacleTaskNavMeshOperation* apArg1, int apArg2)
{
    if (apArg1->spNavMesh != 0)
    {
        BSNavmesh* value = apArg1->spNavMesh;
        long count0 = _InterlockedDecrement((long*)&apArg1->spNavMesh->uiRefCount);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->spObstacle != 0)
    {
        BSNavmeshObstacleData* value2 = apArg1->spObstacle;
        if (_InterlockedDecrement((long*)&apArg1->spObstacle->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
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
}   // namespace ns_ObstacleTaskNavMeshOperation_scalar_deleting_dtor

// @f4 0x140767b30  bscore/BSTArray.inl:602
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Add {

struct ObstacleTaskNavMeshOperation {
    RefCounted* spObstacle;
    uint32_t eType;
    uint32_t eResult;
    RefCounted* spNavMesh;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const ObstacleTaskNavMeshOperation* src);
};

uint32_t EntryArray::Add(const ObstacleTaskNavMeshOperation* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x18);
    ObstacleTaskNavMeshOperation* dest = (ObstacleTaskNavMeshOperation*)((uint8_t*)data + (uint64_t)index * 0x18);
    if (dest) {
        dest->spObstacle = amValue->spObstacle;
        RefCounted* p = amValue->spObstacle;
        if (p) {
            _InterlockedIncrement((long*)&p->refCount);
        }
        dest->spObstacle = p;
        dest->eType = amValue->eType;
        dest->eResult = amValue->eResult;
        dest->spNavMesh = amValue->spNavMesh;
        RefCounted* q = amValue->spNavMesh;
        if (q) {
            _InterlockedIncrement((long*)&q->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Add

// @f4 0x140767bc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ObstacleTaskNavMeshOperation {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_ObstacleTaskNavMeshOperation();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_ObstacleTaskNavMeshOperation()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_ObstacleTaskNavMeshOperation

// @f4 0x140767c00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Clear {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};


class BSNavmeshObstacleData : public NiRefObject {
};

// Element as plain fields so Clear can release them in the game's order.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// src: PC_PDB_2019 0x140767c00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140767c00
template <>
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Clear

// @f4 0x140767c90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ObstacleTaskNavMeshOperation {
struct Object
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct RefPairEntry
{
    Object* second;
    uint64_t unk08;
    Object* first;
};

struct RefPairArray
{
    RefPairEntry* entries;
};

void BSTArray_DestructItems_ObstacleTaskNavMeshOperation(RefPairArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    RefPairEntry* entry = &array->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        Object* first = entry->first;
        if (first != 0 && _InterlockedDecrement(&first->refCount) == 0)
            first->unk00(1);

        Object* second = entry->second;
        if (second != 0 && _InterlockedDecrement(&second->refCount) == 0)
            second->unk08();

        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_ObstacleTaskNavMeshOperation

// @f4 0x140767d10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_MoveItems {
struct ObstacleTaskNavMeshOperation;  // ObstacleTaskNavMeshOperation

// BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>
struct ObstacleTaskNavMeshOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObstacleTaskNavMeshOperationArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(ObstacleTaskNavMeshOperation) */);
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_MoveItems

// @f4 0x140767d40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Remove {

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refCount;
};

class ObstacleTaskNavMeshOperation {
public:
    BSNavmeshObstacleData* spObstacle;
    unsigned eType;
    unsigned eResult;
    BSNavmesh* spNavMesh;

    ~ObstacleTaskNavMeshOperation() throw() {
        BSNavmesh* mesh = spNavMesh;
        if (mesh && _InterlockedDecrement(&mesh->refCount) == 0)
            delete mesh;
        BSNavmeshObstacleData* obstacle = spObstacle;
        if (obstacle)
            obstacle->DecRefCount();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void BSTArray_DestructItems_ObstacleTaskNavMeshOperation(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140767d40
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
        if (item) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~ObstacleTaskNavMeshOperation();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_ObstacleTaskNavMeshOperation(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstacleTaskNavMeshOperation));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Remove

// @f4 0x140767e00  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[aiIndex1], &object->entries[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_ObstacleTaskNavMeshOperation_BSTArrayHeapAllocator_Swap

// @f4 0x140767e40  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ObstacleTaskNavMeshOperation_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ObstacleTaskNavMeshOperation_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ObstacleTaskNavMeshOperation_24_Swap

// @f4 0x142a651a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshObstacleTask {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshObstacleTask();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshObstacleTask() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshObstacleTask);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshObstacleTask

// @f4 0x142a651d0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshObstacleTask()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a651e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask);
}

// @f4 0x142a651f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask

// @f4 0x142a65200  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask

// @f4 0x142a65210  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask

// @f4 0x142a65220  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask);
}

// @f4 0x142a65230  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshObstacleTask[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshObstacleTask()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshObstacleTask, 0);
}

// @f4 0x142a65240  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleTask {
extern float fHk2BSScaleSC_NavMeshObstacleTask;
extern float fBS2HkScaleSC_NavMeshObstacleTask;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleTask()
{
    fBS2HkScaleSC_NavMeshObstacleTask = 1.0f / fHk2BSScaleSC_NavMeshObstacleTask;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleTask

// @f4 0x142a65260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleTask {
extern float fBS2HkScaleSC_NavMeshObstacleTask;
extern float vBS2HkScaleSC_NavMeshObstacleTask;
extern float vBS2HkScaleSC_m128_f32_1_NavMeshObstacleTask;
extern float vBS2HkScaleSC_m128_f32_2_NavMeshObstacleTask;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleTask()
{
    vBS2HkScaleSC_NavMeshObstacleTask = fBS2HkScaleSC_NavMeshObstacleTask;
    vBS2HkScaleSC_m128_f32_1_NavMeshObstacleTask = fBS2HkScaleSC_NavMeshObstacleTask;
    vBS2HkScaleSC_m128_f32_2_NavMeshObstacleTask = fBS2HkScaleSC_NavMeshObstacleTask;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleTask

// @f4 0x142a65290  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_NavMeshObstacleTask;
extern float vHk2BSScaleSC_NavMeshObstacleTask;
extern float vHk2BSScaleSC_m128_f32_1_NavMeshObstacleTask;
extern float vHk2BSScaleSC_m128_f32_2_NavMeshObstacleTask;

void init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleTask()
{
    const float initialValue = fHk2BSScaleSC_NavMeshObstacleTask;
    vHk2BSScaleSC_NavMeshObstacleTask = initialValue;
    vHk2BSScaleSC_m128_f32_1_NavMeshObstacleTask = initialValue;
    vHk2BSScaleSC_m128_f32_2_NavMeshObstacleTask = initialValue;
}

// @f4 0x142bbdeb0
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

// @f4 0x142bbdf10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleTask

// @f4 0x142bbdf20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshObstacleTask

// @f4 0x142bbdf30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleTask()
{
}

// @f4 0x142bbdf40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshObstacleTask

// @f4 0x142bbdf50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshObstacleTask
