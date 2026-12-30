// Functions of bspathfinding/MovementNavmeshBoundsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include "BSPathingLocation.h"

// @f4 0x142531d60  bspathfinding/MovementNavmeshBoundsManager.cpp:28
namespace ns_MovementNavmeshBoundsManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementNavmeshBoundsManager;
// The one MovementNavmeshBoundsManager.  src: reasoned (.data)
extern MovementNavmeshBoundsManager* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the bounds of loaded navmeshes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager, &BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager> {
public:
    MovementNavmeshBoundsManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray bounds;
};

// src: modding community (Buffout 4 PDB)
MovementNavmeshBoundsManager::MovementNavmeshBoundsManager()
{
}
}   // namespace ns_MovementNavmeshBoundsManager_ctor

// @f4 0x142531db0  bspathfinding/MovementNavmeshBoundsManager.cpp:34
namespace ns_MovementNavmeshBoundsManager_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;  // the current instance

void BSTArray_Clear_NavmeshBoundsBuildObstacleOperation(void* member, bool flag);
void BSTArrayBase_dtor(void* array);  // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator);  // the heap allocator's destructor

// Tears the object down: clears the part at +0x10 (BSTArray_Clear_NavmeshBoundsBuildObstacleOperation), destroys its array, and clears the instance
// pointer BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager.
void MovementNavmeshBoundsManager_dtor(char* object)
{
    char* part = object + 0x10;
    BSTArray_Clear_NavmeshBoundsBuildObstacleOperation(part, true);
    BSTArrayBase_dtor(part + 0x10);
    BSTArrayHeapAllocator_dtor(part);
    BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = 0;
}
}   // namespace ns_MovementNavmeshBoundsManager_dtor

// @f4 0x142531eb0  bspathfinding/MovementNavmeshBoundsManager.cpp:56
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Node {
    volatile long refCount;
    uint32_t unk0;
    uint8_t m_08[0x2b0];
    uint32_t m_2b8;
    uint32_t unk1;
    uint8_t m_2c0[0x20];
};

extern "C" {
    void __fastcall BSPathingLocation_dtor(void* p);
    void __fastcall BSTArray_dtor_VelocityObstacle(void* p);
    void __fastcall MemoryManager_UpdateInitState(void* a, int* b);
    void __fastcall MemoryManager_Deallocate(void* a, Node* p, int c);
    extern int MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    Node** m_data;
    uint32_t m_cap;
    uint32_t unk2;
    uint32_t m_size;

    void target();
};

void Obj::target() {
    LockGuard guard(&m_04);
    for (uint32_t i = 0; i < m_size; ++i) {
        m_data[i]->m_2b8 = 1;
    }
    Node** cur = m_data;
    if (cur) {
        uint32_t n = m_size;
        if (n) {
            uint64_t count = n;
            do {
                Node* p = *cur;
                if (p && _InterlockedDecrement(&p->refCount) == 0) {
                    BSPathingLocation_dtor(p->m_2c0);
                    BSTArray_dtor_VelocityObstacle(p->m_08);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
                }
                ++cur;
            } while (--count);
        }
        m_size = 0;
    }
}

// @f4 0x1425321d0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_NavmeshBoundsBuildObstacleOperation: construct the array allocator and base, then return it.
void* BSTArray_ctor_NavmeshBoundsBuildObstacleOperation(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142532240  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NavmeshBoundsBuildObstacleOperation {
void BSTArray_Clear_NavmeshBoundsBuildObstacleOperation(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_NavmeshBoundsBuildObstacleOperation(void* apArg1)
{
    BSTArray_Clear_NavmeshBoundsBuildObstacleOperation(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_NavmeshBoundsBuildObstacleOperation

// @f4 0x142532270  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_VelocityObstacle {
struct ResourceDescriptor;
void VelocityObstacle_ObstaclePolygon_dtor(ResourceDescriptor* entry);

struct ResourceDescriptorArray
{
    uint32_t capacityAndStorage;
    union
    {
        unsigned char inlineStorage[4 * 0xa8];
        unsigned char* heapStorage;
    };
    uint32_t count;

    unsigned char* Data()
    {
        return (capacityAndStorage >> 31) ? inlineStorage : heapStorage;
    }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ResourceDescriptorArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_VelocityObstacle(ResourceDescriptorArray* array)
{
    if (array->Data())
    {
        uint32_t count = array->count;
        unsigned char* entry = array->Data();
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                VelocityObstacle_ObstaclePolygon_dtor(reinterpret_cast<ResourceDescriptor*>(entry));
                entry += 0xa8;
            } while (--remaining != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
    return BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTArray_dtor_VelocityObstacle

// @f4 0x142532340  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_NavmeshBoundsBuildObstacleOperation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSPathingLocation_dtor(char*);
void BSTArray_dtor_VelocityObstacle(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_NavmeshBoundsBuildObstacleOperation(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSPathingLocation_dtor((value1 + 0x2c0));
            BSTArray_dtor_VelocityObstacle((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_NavmeshBoundsBuildObstacleOperation

// @f4 0x1425323b0  bspathfinding/MovementNavmeshBoundsManager.h:67
namespace ns_NavmeshBoundsBuildObstacleOperation_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};


// An object with members at +0x8 and +0x2c0.  src: reasoned name
struct NavmeshBoundsBuildObstacleOperation {
    char unknown000[0x8];
    First Polygons;
    char unknown009[0x2b7];
    BSPathingLocation Location;

    void NavmeshBoundsBuildObstacleOperation_dtor();
};

void BSPathingLocation_dtor(BSPathingLocation* second);
void BSTArray_dtor_VelocityObstacle(First* first);

// Tears the members down, last first.
void NavmeshBoundsBuildObstacleOperation::NavmeshBoundsBuildObstacleOperation_dtor()
{
    BSPathingLocation_dtor(&Location);
    BSTArray_dtor_VelocityObstacle(&Polygons);
}
}   // namespace ns_NavmeshBoundsBuildObstacleOperation_dtor

// @f4 0x142532400
namespace ns_BSTSmartPointer_scalar_deleting_dtor_NavmeshBoundsBuildObstacleOperation {
// A reference-counted engine object.  The count lives at +0; two subobjects at +0x08 and +0x2c0 are
// torn down when the count reaches zero.  src: reasoned name (layout from the call sites).
struct NavmeshBoundsBuildObstacleOperation {
    long uiRefCount;                 // +0x00
    char pad04[4];                 // +0x04
    char subObject08[0x2b8];       // +0x08 .. +0x2bf
    char subObject2c0[0x40];       // +0x2c0
};

// An owner that holds a pointer to the reference-counted object.  src: reasoned name.
struct Owner {
    NavmeshBoundsBuildObstacleOperation* object;             // +0x00
};

extern "C" void BSPathingLocation_dtor(void* subObject);
extern "C" void BSTArray_dtor_VelocityObstacle(void* subObject);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, int flags);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

// Hand an object back to the global pool, making sure the pool is primed first.  src: call site.
static void ReleaseToPool(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}

// Release the held reference; the flag requests that the owner be released as well.  src: reasoned name.
Owner* BSTSmartPointer_scalar_deleting_dtor_NavmeshBoundsBuildObstacleOperation(Owner* self, int flags)
{
    NavmeshBoundsBuildObstacleOperation* object = self->object;
    if (object)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            BSPathingLocation_dtor(&object->subObject2c0);
            BSTArray_dtor_VelocityObstacle(&object->subObject08);
            ReleaseToPool(object);
        }
    }
    if (flags & 1)
        ReleaseToPool(self);
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_NavmeshBoundsBuildObstacleOperation

// @f4 0x1425324b0
namespace ns_NavmeshBoundsBuildObstacleOperation_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x2b8];
};

struct BSPathingLocation
{
	char data[0x8];
};

struct NavmeshBoundsBuildObstacleOperation
{
	char pad00[0x8];
	Member8 Polygons;
	BSPathingLocation Location;
};
void BSPathingLocation_dtor(void* apThis);
void BSTArray_dtor_VelocityObstacle(void* apThis);

NavmeshBoundsBuildObstacleOperation* NavmeshBoundsBuildObstacleOperation_scalar_deleting_dtor(NavmeshBoundsBuildObstacleOperation* apThis, unsigned int auiFlags)
{
	BSPathingLocation_dtor(&apThis->Location);
	BSTArray_dtor_VelocityObstacle(&apThis->Polygons);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NavmeshBoundsBuildObstacleOperation_scalar_deleting_dtor

// @f4 0x142532530  bscore/BSTArray.inl:584
struct RefCounted
{
    volatile long refCount;         // 0x00
};

struct SmartPointer
{
    SmartPointer(const SmartPointer& other)
    {
        pointer = other.pointer;
        RefCounted* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    RefCounted* pointer;
};

struct PointerArray
{
    uint32_t BSTArray_Add_NavmeshBoundsBuildObstacleOperation(const SmartPointer* item);

    SmartPointer* data;   // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10
};

uint32_t PointerArray::BSTArray_Add_NavmeshBoundsBuildObstacleOperation(const SmartPointer* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer* slot = &data[index];
        if (slot)
            new (slot) SmartPointer(*item);
    }
    return index;
}

// @f4 0x1425325a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NavmeshBoundsBuildObstacleOperation {
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NavmeshBoundsBuildObstacleOperation

// @f4 0x1425325e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NavmeshBoundsBuildObstacleOperation {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x2b7];
    unsigned char m2c0; // +0x2c0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSPathingLocation_dtor(void*);
void* BSTArray_dtor_VelocityObstacle(void*);

void BSTArray_Clear_NavmeshBoundsBuildObstacleOperation(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value13 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        BSPathingLocation_dtor(&value5->m2c0);
                        BSTArray_dtor_VelocityObstacle(&value5->m8);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace ns_BSTArray_Clear_NavmeshBoundsBuildObstacleOperation

// @f4 0x1425326a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_VelocityObstacle {
// A 0xA8-byte item of the array.
struct Item {
    uint64_t unk00;
};

void VelocityObstacle_ObstaclePolygon_dtor(Item* item);

// The block of a small array: up to four items live inside it, more go to the heap.  src: modding community (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        Item* heap;
        char inlineItems[4 * 0xA8];
    };

    Item* GetData() { return local ? reinterpret_cast<Item*>(inlineItems) : heap; }
};

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);

// Destroys every item; frees the heap block too when release is set.
void BSTArray_Clear_VelocityObstacle(SmallArray* array, bool abFreeMemory) {
    if (array->allocator.GetData()) {
        uint32_t count = array->base.size;
        Item* item = array->allocator.GetData();
        for (uint32_t i = 0; i < count; ++i) {
            VelocityObstacle_ObstaclePolygon_dtor(item);
            item = reinterpret_cast<Item*>(reinterpret_cast<char*>(item) + 0xA8);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_VelocityObstacle

// @f4 0x1425327d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_VelocityObstacle {
class VelocityObstacle {
public:
    class ObstaclePolygon;
};
extern void VelocityObstacle_ObstaclePolygon_dtor(VelocityObstacle::ObstaclePolygon* polygon);

class VelocityObstacle::ObstaclePolygon {
public:
    ~ObstaclePolygon() { VelocityObstacle_ObstaclePolygon_dtor(this); }
private:
    unsigned char polygonData[168];
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1425327d0
void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    VelocityObstacle::ObstaclePolygon* elements = static_cast<VelocityObstacle::ObstaclePolygon*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ObstaclePolygon();
}
}   // namespace ns_BSTArray_DestructItems_VelocityObstacle

// @f4 0x142532820  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_NavmeshBoundsBuildObstacleOperation {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_NavmeshBoundsBuildObstacleOperation(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_NavmeshBoundsBuildObstacleOperation

// @f4 0x142532870  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_NavmeshBoundsBuildObstacleOperation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ShapeCache;
struct ShapeList;
void BSPathingLocation_dtor(ShapeCache* cache);
void BSTArray_dtor_VelocityObstacle(ShapeList* list);

struct NavmeshBoundsBuildObstacleOperation {
    volatile long refCount;
    uint32_t unk04;
    uint8_t list[0x2b8];
    uint8_t cache[8];
};

// Drops a reference, destroying and freeing the shape on the last one.
void BSTSmartPointerIntrusiveRefCount_Release_NavmeshBoundsBuildObstacleOperation(NavmeshBoundsBuildObstacleOperation* apPtr) {
    if (apPtr && _InterlockedDecrement(&apPtr->refCount) == 0) {
        BSPathingLocation_dtor(reinterpret_cast<ShapeCache*>(apPtr->cache));
        BSTArray_dtor_VelocityObstacle(reinterpret_cast<ShapeList*>(apPtr->list));
        GetMemoryManager()->Deallocate(apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_NavmeshBoundsBuildObstacleOperation

// @f4 0x142b3c250  bspathfinding/MovementNavmeshBoundsManager.cpp:22
namespace ns_init_iMaxObstacleBuildPerFrame {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMaxObstacleBuildPerFrame;   // INISetting "iMaxObstacleBuildPerFrame:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMaxObstacleBuildPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxObstacleBuildPerFrame:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxObstacleBuildPerFrame:Pathfinding" (the key of the setting at iMaxObstacleBuildPerFrame)
void InitINISetting_iMaxObstacleBuildPerFrame_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMaxObstacleBuildPerFrame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMaxObstacleBuildPerFrame);
}
}   // namespace ns_init_iMaxObstacleBuildPerFrame

// @f4 0x142c030e0
namespace ns_atexit_iMaxObstacleBuildPerFrame {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iMaxObstacleBuildPerFrame;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxObstacleBuildPerFrame:Pathfinding" (the key of the setting at iMaxObstacleBuildPerFrame)
void DestroyINISetting_iMaxObstacleBuildPerFrame_Pathfinding()
{
	iMaxObstacleBuildPerFrame = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iMaxObstacleBuildPerFrame));
	Setting_dtor(&iMaxObstacleBuildPerFrame);
}
}   // namespace ns_atexit_iMaxObstacleBuildPerFrame
