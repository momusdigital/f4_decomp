// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSTArray.h"
#include "types/BSNavmeshGrid.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x1424aca20  bspathfinding/BSNavmesh.cpp:97
extern __declspec(thread) unsigned etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(class BSNavmesh *self);
extern void BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData(void *table);
extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
extern void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *table);
extern void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *table);
extern void BSTScatterTableBase_dtor_BSTArray_ushort(void *table);
extern void BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor(void *array);
extern void BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator(void *table);
extern void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor(void *array);
extern void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor(void *array);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x48; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long uiRefCount;
};
class PathingCell {
public:
    virtual ~PathingCell();
    long refCount;
};

struct DoorPortal {
    BSPathingDoor *ptr;
    unsigned data[2];
    ~DoorPortal() {
        BSPathingDoor *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->uiRefCount) == 0)
                delete object;
        }
    }
};
struct CellPtr {
    PathingCell *ptr;
    ~CellPtr() {
        PathingCell *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(e->key, e->value); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator(table); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(table); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(e->key, e->key); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(table); } };
struct PrecutEntry { unsigned key; unsigned pad; PrecutEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BSTArray_ushort(table); } };

template <class E> struct ScatterBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    ~ScatterBase() { E::Destroy(this); }
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
template <class E> struct ScatterTable {
    void *pad00;
    ScatterBase<E> table;
};

struct ObstacleEntry { unsigned short key; ObstacleEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData(table); } };
struct ObstacleMap {
    void *pad00;
    ScatterBase<ObstacleEntry> table;
    static void operator delete(void *mem) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
    }
};

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavArray : ArrayData {
    ~NavArray() {
        this->Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct DoorPortalArray : ArrayData {
    __forceinline void Clear() {
        if (this->data) {
            DoorPortal *item = static_cast<DoorPortal *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~DoorPortal();
            this->Deallocate();
            this->size = 0;
        }
    }
    ~DoorPortalArray() { BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor(this); }
};
struct ClosedDoorArray : ArrayData { ~ClosedDoorArray() { BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor(this); } };
struct ObstacleArray : ArrayData { ~ObstacleArray() { BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor(this); } };

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavPOV;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    DoorPortalArray DoorPortals;
    ClosedDoorArray ClosedDoors;
    NavArray<NavCover> CoverArray;
    ScatterTable<ShortEntry> CoverMap;
    NavGrid MeshGrid;
    ObstacleArray Obstacles;
    ObstacleMap *pTriangleToObstacleMap;
    NavArray<NavPOV> ObstaclePOVs;
    ScatterTable<PrecutEntry> Precuts;
    ScatterTable<SetEntry> ActivePrecutsA;
    ScatterTable<IntEntry> PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    CellPtr spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424aca20
BSNavmesh::~BSNavmesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    DoorPortals.Clear();
    CoverArray.Clear();
    CoverMap.table.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    if (pTriangleToObstacleMap)
        delete pTriangleToObstacleMap;
    ActivePrecutsA.table.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
