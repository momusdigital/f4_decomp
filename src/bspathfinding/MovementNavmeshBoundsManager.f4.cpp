// Functions of bspathfinding/MovementNavmeshBoundsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "BSPathingLocation.h"

// @f4 0x142531df0  bspathfinding/MovementNavmeshBoundsManager.cpp:42
namespace ns_MovementNavmeshBoundsManager_AddOperation {
class NavmeshBoundsBuildObstacleOperation {
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (a_other.ptr) {
            _InterlockedIncrement(&a_other.ptr->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    T* ptr;
};

typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> OperationPtr;

struct PtrArray {
    void Push(const OperationPtr& a_ptr)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<OperationPtr*>(allocator.data) + index) OperationPtr(a_ptr);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

class MovementNavmeshBoundsManager {
public:
    bool AddOperation(OperationPtr& aspObstacleQuery);


    uint32_t unk00;
    BSSpinLock lock;            // +0x04
    uint32_t unk0c;
    PtrArray items;   // +0x10
};

// src: PC_PDB_2019 0x142531df0
// Appends a new reference to the obstacle operation, under the lock; always true.
bool MovementNavmeshBoundsManager::AddOperation(OperationPtr& aspObstacleQuery)
{
    BSAutoLock<BSSpinLock> guard(lock);
    items.Push(aspObstacleQuery);
    return true;
}
}   // namespace ns_MovementNavmeshBoundsManager_AddOperation

// @f4 0x142531fc0  bspathfinding/MovementNavmeshBoundsManager.cpp:72
struct TriggerEnterEventSink;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint32_t iMaxObstacleBuildPerFrame_uValue_str;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

struct ObstacleArray {
    uint8_t unk00[0x2b0];
};


struct BuildOperation {
    long refCount;
    uint8_t unk04[4];
    ObstacleArray obstacles;
    uint32_t unk2b8;
    uint8_t unk2bc[4];
    BSPathingLocation location;
    float unk2f0;
    float unk2f4;
};

void BSPathingLocation_dtor(BSPathingLocation* location);
void BSTArray_dtor_VelocityObstacle(ObstacleArray* array);
bool VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(BSPathingLocation& location, float first, float second,
                   ObstacleArray& array);
void BSTArray_Remove_NavmeshBoundsBuildObstacleOperation(void* array, uint32_t index, uint32_t count);

struct MovementNavmeshBoundsManager {
    uint32_t unk00;
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    void Update();
};

struct AllocationContextScope {
    int32_t previous;

    AllocationContextScope() : previous(etMemContextS)
    {
    }
    ~AllocationContextScope()
    {
        etMemContextS = previous;
    }
};

static inline void EnsureMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

void MovementNavmeshBoundsManager::Update()
{
    AllocationContextScope context;
    (&etMemContextS)[0] = 0x47;
    uint32_t index = 0u;
    BSAutoLock<BSSpinLock> autoLock(lock);

    while (base.size != 0u)
    {
        if (index >= iMaxObstacleBuildPerFrame_uValue_str)
            break;

        BuildOperation* operation = *static_cast<BuildOperation**>(allocator.data);
        if (operation)
            _InterlockedIncrement(&operation->refCount);

        ++index;
        VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(operation->location, operation->unk2f0, operation->unk2f4,
                      operation->obstacles);
        operation->unk2b8 = 0u;
        BSTArray_Remove_NavmeshBoundsBuildObstacleOperation(&allocator, 0, 1);

        if (_InterlockedDecrement(&operation->refCount) == 0)
        {
            BSPathingLocation_dtor(&operation->location);
            BSTArray_dtor_VelocityObstacle(&operation->obstacles);
            EnsureMemoryManager();
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)operation, false);
        }
    }
}

// @f4 0x142532740  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NavmeshBoundsBuildObstacleOperation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void BSTArray_dtor_VelocityObstacle(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { BSTArray_dtor_VelocityObstacle(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;
template<>
// src: PC_PDB_2019 0x142532740
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObstaclePointer* items = static_cast<ObstaclePointer*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObstaclePointer();
}
}   // namespace ns_BSTArray_DestructItems_NavmeshBoundsBuildObstacleOperation

// @f4 0x1425328d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_NavmeshBoundsBuildObstacleOperation {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void BSTArray_dtor_VelocityObstacle(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { BSTArray_dtor_VelocityObstacle(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;

extern void BSTArray_DestructItems_NavmeshBoundsBuildObstacleOperation(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x1425328d0
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstaclePointer* items = static_cast<ObstaclePointer*>(data);
        if (items) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~ObstaclePointer();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_NavmeshBoundsBuildObstacleOperation(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstaclePointer));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_NavmeshBoundsBuildObstacleOperation
