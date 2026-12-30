// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <atomic>
#include <string.h>
#include "shared/BSIntToType.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "shared/BSNavmeshTriangleEdgePortal.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSNavmeshGrid.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshTriangle.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSNavmeshObstacleUndoData.h"

// @f4 0x1424ace00  bspathfinding/BSNavmesh.cpp:629
namespace ns_BSNavmesh_DoClearNavMesh {
extern __declspec(thread) unsigned etMemContextS;

class BSNavmesh;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(unsigned int const &arg0, unsigned int const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(BSNavmesh *self);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x48; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};

struct ObstaclePtr {
    NiRefObject *ptr;
    ~ObstaclePtr() {
        NiRefObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
};
struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(e->key, e->value); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static __forceinline void Visit(IntEntry *e) { BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(e->key, e->value); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(e->key, e->key); } };

template <class E> struct ScatterTable {
    void *pad00;
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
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
typedef ScatterTable<ShortEntry> ShortMap;
typedef ScatterTable<IntEntry> IntMap;
typedef ScatterTable<SetEntry> IntSet;

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavRefArray : NavArray<T> {
    __forceinline void Clear() {
        if (this->data) {
            T *item = static_cast<T *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    void DoClearNavMesh();
    void *vtable;
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    NavRefArray<DoorPortal> DoorPortals;
    char ClosedDoors[24];
    NavArray<NavCover> CoverArray;
    ShortMap CoverMap;
    NavGrid MeshGrid;
    NavRefArray<ObstaclePtr> Obstacles;
    void *pTriangleToObstacleMap;
    char ObstaclePOVs[24];
    char Precuts[48];
    IntSet ActivePrecutsA;
    IntMap PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    BSPathingCell* spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424ace00
void BSNavmesh::DoClearNavMesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    CoverArray.Clear();
    CoverMap.Clear();
    Obstacles.Clear();
    DoorPortals.Clear();
    PortalSwapsA.Clear();
    WaypointsA.Clear();
    ActivePrecutsA.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
}   // namespace ns_BSNavmesh_DoClearNavMesh

// @f4 0x1424ad110  bspathfinding/BSNavmesh.cpp:650
struct Vertex {
    float x;
    float y;
    float z;
};

struct Triangle {
    uint16_t vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

template <class T>
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    T* Data() const { return static_cast<T*>(allocator.data); }

    // Fills the slot with the last element and drops the last element.
    void RemoveFast(uint32_t index)
    {
        const uint32_t size = base.size;
        const uint32_t following = size - index - 1;
        const uint32_t count = following < 1 ? following : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(T));
        --base.size;
    }
    BSTArrayBase base;
};

struct Mesh {
    void* vtable;
    uint64_t unk08;
    HeapArray<Vertex> vertices;
    HeapArray<Triangle> triangles;

    void RemoveVertex(uint16_t index);
};

// Sets the thread's memory context for the life of the object.
struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// Removes a vertex by moving the last vertex into its slot, then points the triangles that used the last vertex at
// the slot.
void Mesh::RemoveVertex(uint16_t index)
{
    ContextScope context(72);
    vertices.RemoveFast(index);
    const uint32_t last = vertices.base.size;
    const uint32_t triangleCount = triangles.base.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        if (triangles.Data()[i].vertices[0] == last) {
            triangles.Data()[i].vertices[0] = index;
        }
        if (triangles.Data()[i].vertices[1] == last) {
            triangles.Data()[i].vertices[1] = index;
        }
        if (triangles.Data()[i].vertices[2] == last) {
            triangles.Data()[i].vertices[2] = index;
        }
    }
}

// @f4 0x1424ad210  bspathfinding/BSNavmesh.cpp:673
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_DeleteExtraEdgeInfo {
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, edge flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (on an edge with extra info: the index of that info)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge has extra info)
    char cData14[4];

    bool HasEdgeExtraInfo(int aiEdge) const { return (uiEdgeFlags & (1 << aiEdge)) != 0; }
    void SetEdgeExtraInfo(int aiEdge) { uiEdgeFlags |= 1 << aiEdge; }
    void ClearEdgeExtraInfo(int aiEdge) { uiEdgeFlags &= ~(1 << aiEdge); }
};


struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSNavmesh: Vertices 0x10, Triangles 0x28, ExtraEdgeInfo 0x40)
class BSNavmesh
{
public:
    void DeleteExtraEdgeInfo(unsigned short aiExtraInfo);

    char cData00[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;                 // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;              // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;     // 0x40
};

// Removes one extra edge info: the last one moves into its place, and the triangle edges are relinked.
// src: PC_PDB_2019 0x1424ad210
void BSNavmesh::DeleteExtraEdgeInfo(unsigned short aiExtraInfo)
{
    ScopedMemoryContext kContext(0x48);
    ExtraEdgeInfo.RemoveFast(aiExtraInfo, 1);
    const unsigned int uiCount = Triangles.size;
    for (unsigned int uiTriangle = 0; uiTriangle < uiCount; ++uiTriangle)
    {
        if (Triangles[uiTriangle].uiEdgeFlags & 7)
        {
            for (int iEdge = 0; iEdge < 3; ++iEdge)
            {
                if (Triangles[uiTriangle].HasEdgeExtraInfo(iEdge))
                {
                    const unsigned short usInfo = Triangles[uiTriangle].usTriangles[iEdge];
                    if (usInfo == aiExtraInfo)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.ClearEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = 0xffff;
                    }
                    else if (usInfo == ExtraEdgeInfo.size)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.SetEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = aiExtraInfo;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_DeleteExtraEdgeInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ad350  bspathfinding/BSNavmesh.cpp:3834
namespace ns_BSNavmesh_CreatePortal {


class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

struct BSNavmeshTriangleEdgePortal {
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t flags;
    BSNavmeshTriangleEdgePortal portal;

    BSNavmeshEdgeExtraInfo(uint32_t meshID, uint16_t triangleIndex, uint8_t edgeIndex)
    {
        flags = 0;
        portal.meshID = meshID;
        portal.triangleIndex = triangleIndex;
        portal.edgeIndex = edgeIndex;
    }

    BSNavmeshEdgeExtraInfo(const BSNavmeshEdgeExtraInfo& other)
    {
        flags = other.flags;
        portal.meshID = other.portal.meshID;
        portal.triangleIndex = other.portal.triangleIndex;
        portal.edgeIndex = other.portal.edgeIndex;
    }
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;

    void SetPortal(int edgeIndex, uint16_t extraEdgeIndex)
    {
        edgeFlags |= 1u << edgeIndex;
        edges[edgeIndex] = extraEdgeIndex;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    uint32_t Add(const T& element)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (&(*this)[index]) T(element);
        return index;
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    void CreatePortal(uint16_t sourceTriangleIndex, uint32_t sourceEdgeIndex, BSNavmesh* destNavmesh,
        uint16_t destTriangleIndex, uint32_t destEdgeIndex);

private:
    uint32_t AddPortal(const BSNavmeshEdgeExtraInfo& extraInfo)
    {
        const uint32_t navmeshMemoryContext = 0x48;
        AutoMemContext context(navmeshMemoryContext);
        return ExtraEdgeInfo.Add(extraInfo);
    }

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424ad350
void BSNavmesh::CreatePortal(uint16_t ausSourceTriangleIndex, uint32_t auiSourceEdgeIndex, BSNavmesh* apDestNavmesh,
    uint16_t ausDestTriangleIndex, uint32_t auiDestEdgeIndex)
{
    if (!apDestNavmesh || apDestNavmesh == this)
        return;

    const BSNavmeshEdgeExtraInfo destPortal(apDestNavmesh->GetNavmeshID(), ausDestTriangleIndex, static_cast<uint8_t>(auiDestEdgeIndex));
    const uint32_t sourcePortalIndex = AddPortal(destPortal);
    Triangles[ausSourceTriangleIndex].SetPortal(auiSourceEdgeIndex, static_cast<uint16_t>(sourcePortalIndex));

    const BSNavmeshEdgeExtraInfo sourcePortal(GetNavmeshID(), ausSourceTriangleIndex, static_cast<uint8_t>(auiSourceEdgeIndex));
    const uint32_t destPortalIndex = apDestNavmesh->AddPortal(sourcePortal);
    apDestNavmesh->Triangles[ausDestTriangleIndex].SetPortal(auiDestEdgeIndex, static_cast<uint16_t>(destPortalIndex));
}
}   // namespace ns_BSNavmesh_CreatePortal

// @f4 0x1424ad590  bspathfinding/BSNavmesh.cpp:745
namespace ns_BSNavmesh_AddTriangle {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangle;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::Add(BSNavmeshTriangle&)  // src: modding community (Buffout 4 PDB)
    void Add(BSNavmeshTriangle& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddTriangle(BSNavmeshTriangle& value);

    uint8_t pad00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddTriangle(BSNavmeshTriangle& aTriangle)
{
    MemoryContextScope context(72);
    items.Add(aTriangle);
}
}   // namespace ns_BSNavmesh_AddTriangle

// @f4 0x1424ad5e0  bspathfinding/BSNavmesh.cpp:756
namespace ns_BSNavmesh_AddExtraEdgeInfo {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshEdgeExtraInfo;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::Add(BSNavmeshEdgeExtraInfo&)  // src: modding community (Buffout 4 PDB)
    void Add(BSNavmeshEdgeExtraInfo& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& value);

    uint8_t pad00[0x40];
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddExtraEdgeInfo(BSNavmeshEdgeExtraInfo& aExtraInfo)
{
    MemoryContextScope context(72);
    items.Add(aExtraInfo);
}
}   // namespace ns_BSNavmesh_AddExtraEdgeInfo

// @f4 0x1424ad630  bspathfinding/BSNavmesh.cpp:766
namespace ns_BSNavmesh_AddDoorPortal {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSNavmeshTriangleDoorPortal;

// src: RTTI
template <class T, class Allocator>
class BSTArray;

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator;

template <>
class BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> {
public:
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add(BSNavmeshTriangleDoorPortal&)  // src: modding community (Buffout 4 PDB)
    void Add(BSNavmeshTriangleDoorPortal& value);
};

// src: RTTI (class key)
class BSNavmesh {
public:
    void AddDoorPortal(BSNavmeshTriangleDoorPortal& value);

    uint8_t pad00[0x58];
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> items;
};

// Forwards to the items in memory context 72.  src: modding community (Buffout 4 PDB)
void BSNavmesh::AddDoorPortal(BSNavmeshTriangleDoorPortal& aDoorPortal)
{
    MemoryContextScope context(72);
    items.Add(aDoorPortal);
}
}   // namespace ns_BSNavmesh_AddDoorPortal

// @f4 0x1424ad680  bspathfinding/BSNavmesh.cpp:716
namespace ns_BSNavmesh_GetOrCreateVertexAt {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

struct BSNavmeshVertex {
    explicit BSNavmeshVertex(const NiPoint3& point) : position(point) {}
    NiPoint3 position;
};

enum MEM_CONTEXT { kNavmesh = 0x48 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = this->AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

class BSNavmeshVertexArray : public BSTArray<BSNavmeshVertex> {};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    uint16_t GetOrCreateVertexAt(const NiPoint3& position, float tolerance);

    uint16_t AddVertex(const BSNavmeshVertex& vertex)
    {
        AutoMemContext context(kNavmesh);
        return static_cast<uint16_t>(vertices.Add(vertex));
    }
private:
    BSNavmeshVertexArray vertices;
};

// src: PC_PDB_2019 0x1424ad680
uint16_t BSNavmesh::GetOrCreateVertexAt(const NiPoint3& arPosition, float afMaxError)
{
    AutoMemContext context(kNavmesh);
    uint16_t index = 0xffff;
    if (afMaxError > 0.0f) {
        const int count = static_cast<uint16_t>(vertices.size);
        const float squaredTolerance = afMaxError * afMaxError;
        for (uint16_t i = 0; i < count; ++i) {
            const NiPoint3& vertex = vertices[i].position;
            const float x = vertex.x - arPosition.x;
            const float y = vertex.y - arPosition.y;
            const float z = vertex.z - arPosition.z;
            if (y * y + x * x + z * z <= squaredTolerance)
                index = i;
        }
        if (index != 0xffff)
            return index;
    }
    return AddVertex(BSNavmeshVertex(arPosition));
}
}   // namespace ns_BSNavmesh_GetOrCreateVertexAt

// @f4 0x1424ad820  bspathfinding/BSNavmesh.cpp:3630
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_BreakTriangleOnEdge {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    ~MemoryContext() { etMemContextS = previous; }
};

template <class T> class MeshArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
    T *GetAt(unsigned index) const { return index < size ? &(*this)[index] : 0; }
    unsigned Add(const T &arItem) {
        unsigned uiAllocSize = capacity;
        unsigned uiIndex =
            AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiAllocSize, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T *>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    unsigned short GetVertex(unsigned auiIndex) const { return Vertices[auiIndex]; }
    void SetVertices(const unsigned short *apVertices) {
        Vertices[0] = apVertices[0];
        Vertices[1] = apVertices[1];
        Vertices[2] = apVertices[2];
    }
    bool IsPortal(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
    void ClearEdge(int aiEdge) {
        TriangleFlags &= ~(1 << aiEdge);
        Triangles[aiEdge] = 0xffff;
    }
    void SetTriangle(unsigned auiEdge, unsigned short ausTriangle) {
        ClearEdge(auiEdge);
        Triangles[auiEdge] = ausTriangle;
    }
    void SetPortal(int aiEdge, unsigned short ausPortal) {
        TriangleFlags |= 1 << aiEdge;
        Triangles[aiEdge] = ausPortal;
    }
};
struct BSNavmeshVertex;

class BSNavmesh;
class BSNavmeshInfo {
  public:
    bool GetNavMesh(BSNavmesh *&aReturnNavMeshPtr) const;
};
struct BSNavmeshInfoMap {
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
    virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

struct BSNavmeshTriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSNavmeshEdgeLocation {
    BSNavmeshTriangleLocation location;
    int index;
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    MeshArray<BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;

    MeshArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;

    void ResolvePortal(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                       unsigned short &arOUTRemappedTriIndex, int &arOUTRemappedEdgeIndex) const;
    const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short index, int edge) const {
        if (static_cast<unsigned>(edge) > 2 || !Triangles[index].IsPortal(edge))
            return 0;
        return ExtraEdgeInfo.GetAt(Triangles[index].Triangles[edge]);
    }
    void CloneTriangleSettings(unsigned short aSourceTriIndex, unsigned short aDestTriIndex);
    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex,
                       int aNewEdgeIndex);
    unsigned AddTriangle(const BSNavmeshTriangle &arTriangle) {
        MemoryContext context(0x48);
        return Triangles.Add(arTriangle);
    }
    void SetAdjacentTriangle(const BSNavmeshEdgeLocation &arEdge, unsigned short ausTriangle) {
        if (arEdge.location.triangle != 0xffff && arEdge.index != -1)
            Triangles[arEdge.location.triangle].SetTriangle(arEdge.index, ausTriangle);
    }
    BSNavmeshTriangle &GetTriangle(unsigned short index) { return Triangles[index]; }
    int BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex, unsigned short ausCutVertIndex);
};

// GetMatchingEdge receives the mesh first and writes all three results by reference.
// @f4-second-body 0x1424af190
bool BSNavmesh_GetMatchingEdge_ushort_int(BSNavmesh *self, unsigned short ausTriangleIndex, int aiEdgeIndex,
                   BSNavmesh *&arpReturnNavMesh, unsigned short &arOtherTriangleIndex, int &arOtherEdgeIndex) {
    bool found = false;
    const BSNavmeshTriangle *triangle =
        ausTriangleIndex < self->Triangles.size ? &self->Triangles[ausTriangleIndex] : 0;
    if (triangle && triangle->Triangles[aiEdgeIndex] != 0xffff) {
        if (triangle->IsPortal(aiEdgeIndex)) {
            const BSNavmeshEdgeExtraInfo *info = self->GetEdgeExtraInfo(ausTriangleIndex, aiEdgeIndex);
            if (info && info->portal.otherMeshID) {
                BSNavmeshInfo *other = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(info->portal.otherMeshID);
                BSNavmesh *potherMesh;
                if (other && other->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xffff;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(info->portal.triangle, info->portal.edgeIndex, otherTriangleIndex,
                                              otherEdgeIndex);
                    if (otherTriangleIndex != 0xffff) {
                        if (otherTriangleIndex < potherMesh->Triangles.size &&
                            static_cast<unsigned>(otherEdgeIndex) <= 2) {
                            arpReturnNavMesh = potherMesh;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                            found = true;
                        }
                    } else {
                        arpReturnNavMesh = self;
                        arOtherTriangleIndex = otherTriangleIndex;
                    }
                }
            }
        } else {
            arpReturnNavMesh = self;
            arOtherTriangleIndex = triangle->Triangles[static_cast<unsigned>(aiEdgeIndex)];
            if (arOtherTriangleIndex < self->Triangles.size) {
                const BSNavmeshTriangle &other = self->Triangles[arOtherTriangleIndex];
                for (int edge = 0; edge < 3 && !found; ++edge) {
                    if (!other.IsPortal(edge) && other.Triangles[edge] == ausTriangleIndex) {
                        arOtherEdgeIndex = edge;
                        found = true;
                    }
                }
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1424ad820
int BSNavmesh::BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                   unsigned short ausCutVertIndex) {
    BSNavmeshTriangle &rOldTri = GetTriangle(ausTriIndex);
    unsigned short usVert0 = rOldTri.GetVertex(aiSplitEdgeIndex);
    unsigned short usVert1 = rOldTri.GetVertex((aiSplitEdgeIndex + 1) % 3);
    unsigned short usVert2 = rOldTri.GetVertex((aiSplitEdgeIndex + 2) % 3);

    BSNavmeshEdgeLocation adjTriEdges[3] = {{{this, 0xffff}, -1}, {{this, 0xffff}, -1}, {{this, 0xffff}, -1}};
    for (int i = 0; i < 3; ++i) {
        if (!rOldTri.IsPortal(i))
            BSNavmesh_GetMatchingEdge_ushort_int(this, ausTriIndex, i, adjTriEdges[i].location.mesh, adjTriEdges[i].location.triangle,
                          adjTriEdges[i].index);
    }

    const unsigned uiEdge1 = (aiSplitEdgeIndex + 1) % 3;
    const unsigned uiEdge2 = (aiSplitEdgeIndex + 2) % 3;
    unsigned short usNewTri = static_cast<unsigned short>(Triangles.size);

    unsigned short ustri0Verts[3] = {0xffff, 0xffff, 0xffff};
    ustri0Verts[aiSplitEdgeIndex] = usVert0;
    ustri0Verts[uiEdge1] = ausCutVertIndex;
    ustri0Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri0;
    tri0.SetVertices(ustri0Verts);
    tri0.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri0.SetTriangle(uiEdge1, static_cast<unsigned short>(usNewTri + 1));
    tri0.SetTriangle(uiEdge2, adjTriEdges[uiEdge2].location.triangle);

    unsigned short ustri1Verts[3];
    ustri1Verts[aiSplitEdgeIndex] = ausCutVertIndex;
    ustri1Verts[uiEdge1] = usVert1;
    ustri1Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri1;
    tri1.SetVertices(ustri1Verts);
    tri1.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri1.SetTriangle(uiEdge1, adjTriEdges[uiEdge1].location.triangle);
    tri1.SetTriangle(uiEdge2, usNewTri);

    rOldTri.TriangleFlags |= 0x20;

    unsigned short uiTri0 = static_cast<unsigned short>(AddTriangle(tri0));
    unsigned short uiTri1 = static_cast<unsigned short>(AddTriangle(tri1));
    CloneTriangleSettings(ausTriIndex, uiTri0);
    CloneTriangleSettings(ausTriIndex, uiTri1);

    // Appending can move the triangle array. Reacquire all three references.
    BSNavmeshTriangle &rTri = GetTriangle(ausTriIndex);
    BSNavmeshTriangle &rTri0 = Triangles[uiTri0];
    BSNavmeshTriangle &rTri1 = Triangles[uiTri1];

    if (!rTri.IsPortal(aiSplitEdgeIndex))
        SetAdjacentTriangle(adjTriEdges[aiSplitEdgeIndex], 0xffff);
    else
        SetPortalSwap(ausTriIndex, aiSplitEdgeIndex, 0xffff, 0);

    if (!rTri.IsPortal(uiEdge1)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge1], uiTri1);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge1, uiTri1, uiEdge1);
        rTri1.SetPortal(uiEdge1, rTri.Triangles[static_cast<int>(uiEdge1)]);
    }

    if (!rTri.IsPortal(uiEdge2)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge2], uiTri0);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge2, uiTri0, uiEdge2);
        rTri0.SetPortal(uiEdge2, rTri.Triangles[static_cast<int>(uiEdge2)]);
    }
    return 2;
}
}   // namespace ns_BSNavmesh_BreakTriangleOnEdge
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424af380  bspathfinding/BSNavmesh.cpp:390
namespace ns_BSNavmesh_GetMatchingEdge_BSNavmeshEdgeHandle {
// src: PC_PDB_2019 0x1424af380

class BSNavmeshInfo;
class BSNavmesh;
struct BSTSmartPointerIntrusiveRefCount;
struct BSNavmeshTriHandle;
struct BSNavmeshEdgeHandle;

template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}

    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->m_refCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long m_refCount;                 // 0x08
    char m_reserved[0x1dc];          // 0x0c
    BSNavmeshInfo* pNavmeshInfo;     // 0x1e8

    bool GetMatchingEdge(unsigned short usTriangle, int iEdgeIndex, BSNavmesh*& pOtherMesh,
        unsigned short& usOtherTriangle, int& iOtherEdge);

    static bool GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
        BSNavmeshEdgeHandle& aRetOtherEdge);
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& spNavmesh) const;
};

struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavmeshInfo;     // 0x00
    unsigned short usTriangle;       // 0x08
    char m_reserved[6];              // 0x0a
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    int iEdgeIndex;                  // 0x10
};

bool BSNavmesh::GetMatchingEdge(const BSNavmeshEdgeHandle& aThisEdge,
    BSNavmeshEdgeHandle& aRetOtherEdge)
{
    bool bResult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spthisMesh;
    if (aThisEdge.pNavmeshInfo->GetNavMesh(spthisMesh))
    {
        BSNavmesh* potherMesh = 0;
        unsigned short usotherTriangle = 0xFFFF;
        int iotherEdge = -1;
        if (spthisMesh->GetMatchingEdge(aThisEdge.usTriangle, aThisEdge.iEdgeIndex,
                potherMesh, usotherTriangle, iotherEdge))
        {
            bResult = true;
            aRetOtherEdge.pNavmeshInfo = potherMesh->pNavmeshInfo;
            aRetOtherEdge.usTriangle = usotherTriangle;
            aRetOtherEdge.iEdgeIndex = iotherEdge;
        }
    }
    return bResult;
}
}   // namespace ns_BSNavmesh_GetMatchingEdge_BSNavmeshEdgeHandle

// @f4 0x1424af9c0  bspathfinding/BSNavmesh.cpp:3930
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_Read {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float&) = 0;
    virtual void ReadDouble(double&) = 0;
    virtual void ReadSigned(int&) = 0;
    virtual void Read(unsigned&) = 0;
    virtual void ReadShort(short&) = 0;
    virtual void ReadUShort(unsigned short&) = 0;
};
template<class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void SetSize(unsigned n) {
        if (!n || n == size || n <= capacity ||
            (!capacity ? Allocate(n, sizeof(T)) : Reallocate(n, size, 0, 0, sizeof(T)))) size = n;
    }
    ~MeshArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct BSNavmeshGrid {
    unsigned iGridSize;
    float fColumnSectionLen, fRowSectionLen;
    NiPoint3 GridBoundsMin, GridBoundsMax;
    MeshArray<unsigned short>* GridData;
};
extern bool BSTPathingFactoryManager_Read_BSPathingCell(class BSPathingStreamRead & arStream, void * aspRetObject);
extern bool BSPathingStream_Trait_Read_BSNavmeshVertex(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSPathingStream_Trait_Read_BSNavmeshTriangle(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(void *self, unsigned int aiNewSize);
extern void BSNavmeshTriangleDoorPortal_Read(BSNavmeshTriangleDoorPortal *self, class BSPathingStreamRead & arStream);
extern bool BSPathingStreamRead_Read_BSNavmeshCoverEdge(BSPathingStreamRead *self, void * arRetVal);
extern bool BSPathingStream_Trait_Read_ushort(class BSPathingStreamRead & arStream, void * arRetVal);
extern void BSCRC32_GenerateCRC_2(unsigned int & aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(void *self, void * apTable, unsigned int auiHashValue, unsigned short const & aKey, unsigned short const & aValue, void * arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(void *self);
extern bool BSPathingStream_Trait_Read_BSNavmeshWaypoint(class BSPathingStreamRead & arStream, void * arRetVal);
extern void BSNavmeshGrid_Read(BSNavmeshGrid *self, class BSPathingStreamRead & arStream);

extern char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableHeapAllocator;
extern void BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator(void*);
struct CoverEntry { unsigned short key, value; CoverEntry* next; };
struct CoverIterator {
    CoverEntry *entry, *end;
    bool Empty() const { return entry < end && !entry->next; }
    CoverIterator() : entry(0), end(0) {}
    CoverIterator(CoverEntry* first, unsigned size) : entry(0), end(0) {
        if (first) {
            entry = first;
            end = first + size;
            while (Empty()) ++entry;
        }
    }
    void Advance() { do { ++entry; } while (entry < end && !entry->next); }
};
struct CoverTable {
    unsigned reserved, capacity, freeCount, freeIndex;
    void *sentinel, *allocator;
    CoverEntry *entries;
    CoverTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableHeapAllocator), entries(0) {}
    ~CoverTable() { BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator(this); }
    CoverIterator begin() const { return CoverIterator(entries,capacity); }
    CoverIterator end() const {
        CoverIterator pos;
        if (entries) pos.entry = pos.end = entries + capacity;
        return pos;
    }
    void SetAt(const unsigned short& key, const unsigned short& value) {
        unsigned crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        const unsigned hash = crc;
        struct NoOpPreviousValueFunctor {} handler;
        if (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(this, entries, hash, key, value, &handler)) {
            do {
                BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(this);
            } while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(this, entries, hash, key, value, &handler));
        }
    }
};
struct CoverHashMap {
    void* policy;
    CoverTable table;
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};
static inline void ReadPortals(BSPathingStreamRead& aStream, MeshArray<BSNavmeshTriangleDoorPortal>& DoorPortals) {
    unsigned portalCount;
    aStream.Read(portalCount);
    BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(&DoorPortals, portalCount);
    for (unsigned i = 0; i < portalCount; ++i) BSNavmeshTriangleDoorPortal_Read(&DoorPortals[i], aStream);
}
class BSNavmesh {
    virtual ~BSNavmesh();
    unsigned refCount;
    BSTArray<struct BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<struct BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    MeshArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<struct BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    CoverHashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*, BSTArrayHeapAllocator> Obstacles;
    void* pTriangleToObstacleMap;
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    char Precuts[48], ActivePrecutsA[48], PortalSwapsA[48];
    BSTArray<struct DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    class BSNavmeshInfo* pNavmeshInfo;
    BSTArray<struct BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
public:
    void Read(BSPathingStreamRead&);
};
// src: PC_PDB_2019 0x1424af9c0
void BSNavmesh::Read(BSPathingStreamRead& aStream) {
    ScopedMemoryContext context(0x48);
    unsigned ifileVersion = 0;
    aStream.Read(ifileVersion);
    BSTPathingFactoryManager_Read_BSPathingCell(aStream, &spParentCell);
    BSPathingStream_Trait_Read_BSNavmeshVertex(aStream, &Vertices);
    BSPathingStream_Trait_Read_BSNavmeshTriangle(aStream, &Triangles);
    BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo(aStream, &ExtraEdgeInfo);
    ReadPortals(aStream, DoorPortals);
    if (ifileVersion >= 13) {
        BSPathingStreamRead_Read_BSNavmeshCoverEdge(&aStream, &CoverArray);
        if (ifileVersion >= 15) {
            BSPathingStream_Trait_Read_ushort(aStream, &CoverMap);
        } else {
            CoverHashMap* destination = &CoverMap;
            CoverHashMap tempCoverMap;
            BSPathingStream_Trait_Read_ushort(aStream, &tempCoverMap);
            CoverTable& table = tempCoverMap.table;
            CoverIterator it = table.begin(), finish = table.end();
            while (it.entry != finish.entry) {
                unsigned short value = it.entry->value;
                // Older files reserve one low bit in the key. Leave room for a second.
                const unsigned short oldKey = it.entry->key;
                destination->table.SetAt(
                    static_cast<unsigned short>(((oldKey & 0xfffe) << 1) | (oldKey & 1)), value);
                it.Advance();
            }
        }
        if (ifileVersion >= 14) BSPathingStream_Trait_Read_BSNavmeshWaypoint(aStream, &WaypointsA);
    } else {
        MeshArray<unsigned short> tempArray;
        unsigned count;
        aStream.Read(count);
        tempArray.SetSize(count);
        for (unsigned i = 0; i < count; ++i) aStream.ReadUShort(tempArray[i]);
        for (unsigned i = 0; i < Triangles.size; ++i)
            static_cast<BSNavmeshTriangle*>(Triangles.data)[i].TriangleFlags &= 0xb000ffff;
    }
    BSNavmeshGrid_Read(&MeshGrid, aStream);
}
}   // namespace ns_BSNavmesh_Read
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424afdf0  bspathfinding/BSNavmesh.cpp:2101
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_FindPortalTriangles {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool HasPortals() const { return (TriangleFlags & 7) != 0; }
};

struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short sTriangle;
  unsigned char EdgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
  int eType;
  BSNavmeshTriangleEdgePortal Portal;
};


template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  void Clear() {
    if (data) {
      if (!__has_trivial_destructor(T)) {
        T *items = static_cast<T *>(data);
        for (unsigned i = 0; i < size; ++i)
          items[i].~T();
      }
      size = 0;
    }
    size = 0;
  }

  void Reserve(unsigned amount) {
    SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                 capacity, amount, sizeof(T));
  }

  void Add(const T &item) {
    unsigned pos = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                    capacity, sizeof(T));
    if (pos != ~0u)
      new (static_cast<T *>(QBuffer()) + pos) T(item);
  }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  struct EdgeLocation {
    const BSNavmeshTriangle *triangle;
    int edge;
    unsigned mask;
  };

  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;

  bool FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                           BSScrapArray<int> &arOUTPortalTriangleIndicesA);
};

// src: PC_PDB_2019 0x1424afdf0
bool BSNavmesh::FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                                    BSScrapArray<int> &arOUTPortalTriangleIndicesA) {
  arOUTPortalTriangleIndicesA.Clear();
  arOUTPortalTriangleIndicesA.Reserve(100);
  const unsigned short count = static_cast<unsigned short>(Triangles.size);

  for (unsigned short i = 0; i < count; ++i) {
    const BSNavmeshTriangle &tri = static_cast<const BSNavmeshTriangle *>(Triangles.data)[i];
    const unsigned &flags = tri.TriangleFlags;
    if ((static_cast<unsigned char>(flags >> 5) & 1) || !tri.HasPortals())
      continue;

    const unsigned edgeFlags = flags;
    for (int edge = 0; edge < 3; ++edge) {
      EdgeLocation location = { &tri, edge, 1u << edge };
      if (edgeFlags & location.mask) {
        const int index = i;
        const BSNavmeshEdgeExtraInfo *info =
            static_cast<const BSNavmeshEdgeExtraInfo *>(ExtraEdgeInfo.data);
        if (info[location.triangle->Triangles[location.edge]].eType != -1 &&
            info[tri.Triangles[edge]].Portal.OtherMeshID == apNavMeshInfo->NavMeshID) {
          arOUTPortalTriangleIndicesA.Add(index);
          break;
        }
      }
    }
  }

  return arOUTPortalTriangleIndicesA.size > 0;
}
}   // namespace ns_BSNavmesh_FindPortalTriangles
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b0570  bspathfinding/BSNavmesh.cpp:1127
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_CloneTriangleSettings {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's constructor and destructor, which the game's code
// calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b0570 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter and local names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.






// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, Clear, QEmpty,
// begin, end and operator[] with their parameters); the inline members with their bodies as the template defines them;
// an empty array gives null iterators, as the game's own copies of begin and end do (0x1400149a0, 0x1400149c0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members; GetHeight, SetHeight, GetTraversalFlags, SetTraversalFlags, GetObjectCount and
// SetObjectCount with their parameters, with the bodies of the game's own copies 0x140799920, 0x1424c1830, 0x140784f50,
// 0x1424c1960, 0x1424bfe30, 0x1424c1850: the object count is bits 13 to 15 of the triangle flags, at most 7); a private
// stand-in until include/ has it
struct BSNavmeshTriangle
{
    float GetHeight() const { return fHeight; }
    void SetHeight(const float afHeight) { fHeight = afHeight; }

    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ucTraversalFlags = aucTraversalFlags; }

    unsigned short GetObjectCount() const { return (TriangleFlags >> 13) & 7; }

    void SetObjectCount(unsigned short aiCount)
    {
        if (aiCount > 7)
            aiCount = 7;
        TriangleFlags &= ~0xE000;
        TriangleFlags |= aiCount << 13;
    }

    uint8_t unknown000[0xC];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
    uint8_t unknown015[0x3];
};

// src: PDB 1.10.155 (the virtual destructor in slot 0, the triangle array, GetPrecutIDsForTriangle, AddPrecut and
// CloneTriangleSettings with their parameters; the size, 0x208); a private stand-in until include/ has it
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    void GetPrecutIDsForTriangle(const unsigned short aTriangleIndex, BSScrapArray<unsigned int>& arOUTPrecutIDsA) const;
    void AddPrecut(const unsigned int aPrecutID, const unsigned short aTriangleIndex);
    void CloneTriangleSettings(const unsigned short aSourceTriIndex, const unsigned short aDestTriIndex);

private:
    uint8_t unknown008[0x20];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t unknown040[0x1C8];
};

// Gives the destination triangle the source triangle's height, traversal flags, object count and precuts; of the
// destination's own flags only bit 11 is kept (a literal: the PDB names no triangle flags).
void BSNavmesh::CloneTriangleSettings(const unsigned short aSourceTriIndex, const unsigned short aDestTriIndex)
{
    const BSNavmeshTriangle& source = Triangles[aSourceTriIndex];
    BSNavmeshTriangle& dest = Triangles[aDestTriIndex];
    dest.TriangleFlags &= 0x800;

    const unsigned short objectCount = source.GetObjectCount();
    const unsigned char traversalFlags = source.GetTraversalFlags();
    const float height = source.GetHeight();

    BSScrapArray<unsigned int> precutIDsA;
    GetPrecutIDsForTriangle(aSourceTriIndex, precutIDsA);

    dest.SetTraversalFlags(traversalFlags);
    dest.SetHeight(height);
    dest.SetObjectCount(objectCount);

    for (unsigned int precutID : precutIDsA)
        AddPrecut(precutID, aDestTriIndex);
}
}   // namespace ns_BSNavmesh_CloneTriangleSettings
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b4240  bspathfinding/BSNavmesh.cpp:2222
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_SetEmptyEdgeExtraInfo {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b4240

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->data[auiIndex]; }

    unsigned int QSize() const { return size; }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};


struct BSNavmeshTriangle
{
    bool EdgeHasExtraInfo(int aiEdgeIndex) const { return (TriangleFlags & (1 << aiEdgeIndex)) != 0; }
    unsigned short GetEdgeExtraInfo(int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetEdgeExtraInfo(int aiEdgeIndex, unsigned short ausExtraInfoIndex)
    {
        TriangleFlags |= 1 << aiEdgeIndex;
        Triangles[aiEdgeIndex] = ausExtraInfoIndex;
    }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext) : iOldMemContext(etMemContextS) { etMemContextS = aMemContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    uint32_t iOldMemContext;
};

struct BSNavmeshTriangleEdgePortal
{
    void SetInvalid()
    {
        OtherMeshID = 0;
        sTriangle = 0xffff;
        EdgeIndex = 3;
    }

    unsigned int OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};

struct BSNavmeshEdgeExtraInfo
{
    BSNavmeshEdgeExtraInfo()
    {
        eType = EIT_INVALID;
        Portal.SetInvalid();
    }

    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSNavmeshEdgeExtraInfo* GetEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
    {
        BSNavmeshEdgeExtraInfo* pExtraInfo = 0;
        if (aEdgeIndex >= 0 && aEdgeIndex < 3 && Triangles[aTriangle].EdgeHasExtraInfo(aEdgeIndex))
        {
            const unsigned int uiIndex = Triangles[aTriangle].GetEdgeExtraInfo(aEdgeIndex);
            if (uiIndex < ExtraEdgeInfo.QSize())
                pExtraInfo = &ExtraEdgeInfo[uiIndex];
        }
        return pExtraInfo;
    }

    // Q14: the add is its own inlined step that ends in a release barrier (no code of its own); the barrier is what
    // keeps the allocator functor's destructor after BSTArrayBase::AddUninitialized, as in the game's code.
    __forceinline unsigned int AddEmptyEdgeExtraInfo()
    {
        AutoMemContext memContext(MC_NM_DATA);
        const unsigned int uiIndex = ExtraEdgeInfo.AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&ExtraEdgeInfo[uiIndex]) BSNavmeshEdgeExtraInfo();
        std::atomic_thread_fence(std::memory_order_release);
        return uiIndex;
    }

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424b4240
BSNavmeshEdgeExtraInfo* BSNavmesh::SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);

    BSNavmeshEdgeExtraInfo* pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    if (!pExtraInfo)
    {
        const unsigned int uiNewIndex = AddEmptyEdgeExtraInfo();
        Triangles[aTriangle].SetEdgeExtraInfo(aEdgeIndex, static_cast<unsigned short>(uiNewIndex));
        pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    }

    pExtraInfo->Portal.SetInvalid();
    return pExtraInfo;
}
}   // namespace ns_BSNavmesh_SetEmptyEdgeExtraInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b4400  bspathfinding/BSNavmesh.cpp:2246
namespace ns_BSNavmesh_ClearPortal {
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};



template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(&apObj->uiRefCount);
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0)
        {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    BSTSmartPointer& operator=(T* const& apPtr)
    {
        if (apPtr != pPtr)
        {
            if (apPtr)
            {
                RefCountPolicy<T>::Acquire(apPtr);
            }
            if (pPtr)
            {
                RefCountPolicy<T>::Release(pPtr);
            }
            pPtr = apPtr;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT aContext)
        : uiOldContext(etMemContextS)
    {
        etMemContextS = static_cast<uint32_t>(aContext);
    }

    ~AutoMemContext()
    {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();                                         // vftable slot 0
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;    // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles; // 0x28

    // Q14: GetMatchingEdge is defined earlier in BSNavmesh.cpp; noalias reflects intra-TU alias analysis that its out-params do not escape
    __declspec(noalias) bool GetMatchingEdge(unsigned short aTriangle, int aEdgeIndex, BSNavmesh*& arpOtherMesh, unsigned short& arOtherTriangle, int& arOtherEdgeIndex);

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);
    void DeleteExtraEdgeInfo(unsigned short aEdgeInfoIndex);
    void ClearPortal(unsigned short aTriangle, int aEdgeIndex);
};

// src: PC_PDB_2019 0x1424b4400
void BSNavmesh::ClearPortal(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);
    BSTSmartPointer<BSNavmesh> spOtherMesh;
    unsigned short usotherTri = 0xFFFF;
    int iotherEdge = -1;

    BSNavmesh* pOtherMesh = nullptr;
    if (GetMatchingEdge(aTriangle, aEdgeIndex, pOtherMesh, usotherTri, iotherEdge))
    {
        spOtherMesh = pOtherMesh;
        spOtherMesh->SetEmptyEdgeExtraInfo(usotherTri, iotherEdge);
        BSNavmeshTriangle* pOtherTriangles = static_cast<BSNavmeshTriangle*>(spOtherMesh->Triangles.data);
        spOtherMesh->DeleteExtraEdgeInfo(pOtherTriangles[usotherTri].Triangles[iotherEdge]);
    }

    SetEmptyEdgeExtraInfo(aTriangle, aEdgeIndex);
    BSNavmeshTriangle* pTriangles = static_cast<BSNavmeshTriangle*>(Triangles.data);
    DeleteExtraEdgeInfo(pTriangles[aTriangle].Triangles[aEdgeIndex]);
}
}   // namespace ns_BSNavmesh_ClearPortal

// @f4 0x1424b55b0  bspathfinding/BSNavmesh.cpp:3268
namespace ns_BSNavmesh_RemoveObstacle_NiPointer {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class BSNavmeshObstacleUndoData
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void v2();
    virtual void v3();
    char pad08[0x18 - 0x8];
    BSNavmeshObstacleData* pObstacleData;   // 0x18
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmesh
{
public:
    // src: PC_PDB_2019 0x1424b55b0
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState);
    bool RemoveObstacle(uint32_t auiIndex, bool abUpdateState);

    char pad00[0x100];
    BSNavmeshObstacleUndoData** obstacleData;   // 0x100
    uint32_t obstacleCap;                       // 0x108
    uint32_t pad10c;
    uint32_t obstacleSize;                      // 0x110
};

bool BSNavmesh::RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& apObstacle, bool abUpdateState)
{
    ScopedMemoryContext scope(0x48);
    for (uint32_t i = 0; i < obstacleSize; i++)
    {
        if (obstacleData[i]->pObstacleData == apObstacle.m_pObject)
        {
            if (i == 0xFFFFFFFF)
                return false;
            return RemoveObstacle(i, abUpdateState);
        }
    }
    return false;
}
}   // namespace ns_BSNavmesh_RemoveObstacle_NiPointer

// @f4 0x1424b5650  bspathfinding/BSNavmesh.cpp:3283
namespace ns_BSNavmesh_RemoveObstacle_uint {
extern __declspec(thread) unsigned etMemContextS;
class NavMemoryScope {
  unsigned previous;

public:
  NavMemoryScope() : previous(etMemContextS) { etMemContextS = 72; }
  ~NavMemoryScope() { etMemContextS = previous; }
};
class BSNavmeshObstacleData {
public:
  void *vtable;
  long references;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    T *p = rhs.ptr;
    if (p)
      _InterlockedIncrement(&p->references);
    ptr = p;
  }
};
class BSNavmeshObstacleUndoData {
public:
  char objectState[16];
  int eState;
  NiPointer<BSNavmeshObstacleData> spObstacle;
};
class ChunkQueue : private BSTObjectArenaScrapAlloc {
public:
  typedef NiPointer<BSNavmeshObstacleData> Value;
  struct Page {
    Value entries[128];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  Value *endPos, *beginPos;
  unsigned size;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue();
  Value *allocateSlot() {
    if (!tail || endPos == tail->entries + 128) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = (Page *)Allocate(sizeof(Page));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      endPos = (Value *)tail;
      beginPos = beginPos ? beginPos : endPos;
    }
    ++size;
    return endPos++;
  }
  void push(const Value &v) {
    Value *slot = allocateSlot();
    new (slot) Value(v);
  }
};
class BSNavmesh;
class BSNavmeshObstacleCutter {
public:
  void *spObstacle, *pUndoData;
  char OverlappedTriangles[24];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
  bool UndoNavmeshCut(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool ResetNavmesh(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
  bool CutNavmesh(BSNavmesh &, const NiPointer<BSNavmeshObstacleData> &, bool,
                  bool);
};
class BSNavmesh {
  char geometry[256];
  struct {
    BSNavmeshObstacleUndoData **data;
    unsigned capacity;
    unsigned state;
    unsigned size;
  } Obstacles;

public:
  void RemoveObstacleUndoData(unsigned);
  bool RemoveObstacle(unsigned, bool);
};
// src: PC_PDB_2019 0x1424b5650
bool BSNavmesh::RemoveObstacle(unsigned aiUndoDataIndex, bool abUpdateState) {
  NavMemoryScope context;
  BSNavmeshObstacleUndoData *undo = Obstacles.data[aiUndoDataIndex];
  if (aiUndoDataIndex == Obstacles.size - 1) {
    BSNavmeshObstacleCutter cutter;
    switch (undo->eState) {
    case ::BSNavmeshObstacleUndoData::OBSTACLE_UNDO_STATE_ACTIVE:
      cutter.UndoNavmeshCut(*this, *undo, abUpdateState);
    case ::BSNavmeshObstacleUndoData::OBSTACLE_UNDO_STATE_UNDONE:
      cutter.ResetNavmesh(*this, *undo, abUpdateState);
    case ::BSNavmeshObstacleUndoData::OBSTACLE_UNDO_STATE_RESET:
      RemoveObstacleUndoData(aiUndoDataIndex);
    }
    return true;
  }
  ChunkQueue obstaclesToReAdd;
  BSNavmeshObstacleCutter cutter;
  unsigned i = Obstacles.size - 1;
  for (; i != aiUndoDataIndex - 1; --i) {
    switch (Obstacles.data[i]->eState) {
    case 1:
      cutter.UndoNavmeshCut(*this, *Obstacles.data[i], abUpdateState);
      if (i > aiUndoDataIndex) {
        const NiPointer<BSNavmeshObstacleData> &obstacle =
            Obstacles.data[i]->spObstacle;
        obstaclesToReAdd.push(obstacle);
      }
    case 2:
      cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    case 3:
      RemoveObstacleUndoData(i);
    }
  }
  for (; i != ~0u && Obstacles.data[i]->eState == 2; --i) {
    cutter.ResetNavmesh(*this, *Obstacles.data[i], abUpdateState);
    RemoveObstacleUndoData(i);
  }
  ChunkQueue::Page *page = obstaclesToReAdd.head;
  ChunkQueue::Value *p = obstaclesToReAdd.beginPos,
                              *end = page->entries + 128;
  unsigned remaining = obstaclesToReAdd.size;
  while (remaining--) {
    cutter.CutNavmesh(*this, *p, true, true);
    if (++p >= end && (page = page->next) != 0) {
      p = page->entries;
      end = p + 128;
    }
  }
  return true;
}
}   // namespace ns_BSNavmesh_RemoveObstacle_uint

// @f4 0x1424b6290  bspathfinding/BSNavmesh.cpp:3386
namespace ns_BSNavmesh_AddObstacleUndoData {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previous; }

    int32_t previous;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// Holds a reference to a BSNavmeshObstacleUndoData.  src: PC_PDB_2019 NiPointer<BSNavmeshObstacleUndoData>
class Unknown_UndoPtr {
public:
    Unknown_UndoPtr(BSNavmeshObstacleUndoData* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    BSNavmeshObstacleUndoData* m_pObject;
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown_HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<NiPointer<BSNavmeshObstacleUndoData> > on the heap allocator.
class Unknown_UndoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A hash map whose entries this function never reaches.  src: PC_PDB_2019 BSTHashMap (layout)
struct Unknown_HashMap {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};


// A navmesh, up to its obstacles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // src: PC_PDB_2019 0x1424b6290
    uint32_t AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData);

    uint32_t uiRefCount;
    Unknown_HeapArray Vertices;
    Unknown_HeapArray Triangles;
    Unknown_HeapArray ExtraEdgeInfo;
    Unknown_HeapArray DoorPortals;
    Unknown_HeapArray ClosedDoors;
    Unknown_HeapArray CoverArray;
    Unknown_HashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    Unknown_UndoArray Obstacles;
};

static_assert(offsetof(BSNavmesh, Obstacles) == 0x100, "Obstacles");

// Adds the undo data of an obstacle and returns its index.
uint32_t BSNavmesh::AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData)
{
    Unknown_ContextScope kContext(0x48);
    Unknown_UndoArray& kArray = Obstacles;
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &kArray;
    uint32_t index = kArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kArray.capacity, sizeof(Unknown_UndoPtr));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_UndoPtr*>(kArray.data) + index) Unknown_UndoPtr(apUndoData);
    }
    return index;
}
}   // namespace ns_BSNavmesh_AddObstacleUndoData

// @f4 0x1424b6350  bspathfinding/BSNavmesh.cpp:3396
namespace ns_BSNavmesh_RemoveObstacleUndoData {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual void Unknown00() throw();
    virtual void DeleteThis() throw();   // 0x08

    volatile long refCount;      // 0x08
};

class BSNavmesh
{
public:
    void BSNavmesh_RemoveObstacleUndoData(uint32_t index);

    char pad00[0x100];
    NiRefObject** Obstacles_pBuffer;   // 0x100
    uint32_t Obstacles_iAllocSize;              // 0x108
    uint32_t pad10C;
    BSTArrayBase base;              // 0x110
};

void BSNavmesh::BSNavmesh_RemoveObstacleUndoData(uint32_t aiUndoDataIndex)
{
    ScopedMemoryContext context(0x48);
    uint32_t remaining = base.size - aiUndoDataIndex - 1;
    uint32_t count = remaining < 1 ? remaining : 1;
    NiRefObject* object = Obstacles_pBuffer[aiUndoDataIndex];
    if (object && AtomicDecrement(&object->refCount) == 0)
        object->DeleteThis();
    base.MoveItems(Obstacles_pBuffer, aiUndoDataIndex, base.size - count, count, sizeof(NiRefObject*));
    --base.size;
}
}   // namespace ns_BSNavmesh_RemoveObstacleUndoData

// @f4 0x1424b6be0  bspathfinding/BSNavmesh.cpp:3574
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_GetClosedDoorInfoForTriangle {
#define BSTARRAY_SPECIAL_MEMBERS


struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Attach(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    template <class T>
    static void Detach(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) { RefCount::Attach(other.pointer); }
    ~BSTSmartPointer() { RefCount::Detach(pointer); }

    bool operator==(const BSTSmartPointer& other) const { return pointer == other.pointer; }

private:
    T* pointer;
};


static const uint32_t kInvalidArrayIndex = UINT32_MAX;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }

    void Clear() {
        if (Allocator::data) {
            if (size) {
                T* items = static_cast<T*>(Allocator::data);
                size_t remaining = size;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            size = 0;
        }
    }

    void ReserveAdditional(uint32_t additional) {

        if (size + additional > Allocator::capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase::SetAllocSize(functor, Allocator::capacity, size + additional, sizeof(T));
        }

    }

    uint32_t Add(const T& value) {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, Allocator::capacity, sizeof(T));
        }
        if (index != kInvalidArrayIndex) {

            void* slot = &(*this)[index];
            if (slot) {
                ::new (slot) T(value);
            }

        }
        return index;
    }
};

template <class T, class Allocator>
uint32_t Find(const BSTArray<T, Allocator>& array, const T& value) {
    uint32_t found = kInvalidArrayIndex;
    const uint32_t count = array.GetSize();
    for (uint32_t index = 0; index < count; ++index) {
        if (found != kInvalidArrayIndex) {
            break;
        }
        if (array[index] == value) {
            found = index;
        }
    }
    return found;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> door;
    uint16_t triangleIndex;
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    bool GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6be0
bool BSNavmesh::GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors) {
    bool found = false;
    for (uint32_t index = 0; index < ClosedDoors.GetSize(); ++index) {

        if (ClosedDoors[index].triangleIndex == aiTriangle) {

            if (!found) {
                arOutClosedDoors.Clear();
                arOutClosedDoors.ReserveAdditional(ClosedDoors.GetSize());
                found = true;
            }

            const BSTSmartPointer<BSPathingDoor>& door = ClosedDoors[index].door;
            if (Find(arOutClosedDoors, door) == kInvalidArrayIndex) {
                arOutClosedDoors.Add(door);
            }

        }
    }
    return found;
}
}   // namespace ns_BSNavmesh_GetClosedDoorInfoForTriangle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b72a0  bspathfinding/BSNavmesh.cpp:4035
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_DeleteOrphanVertices {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b72a0 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, parameter and local names, bases, layouts and
// template arguments of the stand-in types; the template parameter names T, TAllocator, TTraits, TLookup, TStored,
// TStorage, THashPolicy, TAllocator (the allocator templates), CHUNK, TFunctor, TEntry, KeyType, ValueType, LookupType
// and EntryType are ours where the PDB gives none)

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830, 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the two-byte dispatch, and the dispatch itself)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<2>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, static_cast<unsigned int>(aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash with its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the constructor, QKey, QValue and SetValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const TLookup& aKey, const TStored&) : Item(aKey) {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }
    void SetValue(const TStored&) {}

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the constructor, the link, QKey,
// QValue and SetValue with their parameters)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}
    // the entry destructor the table's destructor calls for each used entry (out of line in the game)
    ~BSTScatterTableEntry();

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void SetValue(const TStored& aValue) { TStorage<TLookup, TStored>::SetValue(aValue); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    // src: PC_PDB_2019 0x1424bf0d0 (Allocate, with its parameter), 0x1424bf510 (Deallocate, with its parameter)
    TEntry* Allocate(unsigned int auiCount);
    void Deallocate(TEntry* apBlock);
};

// MemoryManager.h comes after this point in some builds of the kit, so the bodies sit below the class.
template <class TEntry>
inline TEntry* BSTScatterTableHeapAllocator<TEntry>::Allocate(unsigned int auiCount)
{
    return static_cast<TEntry*>(MemoryManager::Instance().Allocate(auiCount * sizeof(TEntry), 0, false));
}

template <class TEntry>
inline void BSTScatterTableHeapAllocator<TEntry>::Deallocate(TEntry* apBlock)
{
    MemoryManager::Instance().Deallocate(apBlock, false);
}

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PC_PDB_2019 0x1424bcb60 (SetAt<NoOpPreviousValueFunctor> for unsigned short), 0x1424b9e90 (ConditionalRemoveAt<AlwaysMatchFunctor> for unsigned short); src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the functors, HashToIndex, HashToEntry, ConstructEntry, GetNewEntry, SetAt and ConditionalRemoveAt with their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (NoOpPreviousValueFunctor)
    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    // src: PDB 1.10.155 (AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
        bool operator()(const KeyType&, const ValueType&) const { return true; }
    };

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue);

    unsigned int HashToIndex(unsigned int aHashValue) const { return aHashValue & (uiSize - 1); }

    EntryType* HashToEntry(EntryType* apTable, unsigned int aHashValue)
    {
        return &apTable[HashToIndex(aHashValue)];
    }

    EntryType* GetNewEntry(EntryType* apTable);

    bool SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& aFunctor);

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor)
    {
        bool bRemoved = false;
        if (apTable)
        {
            EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry->pNext)
            {
                EntryType* pPrev = 0;
                do
                {
                    if (pEntry->QKey() == arKey && arFunctor(pEntry->QKey(), pEntry->QValue()))
                    {
                        bRemoved = true;
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator)
                        {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    }
                    else
                    {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
void BSTScatterTableKernel<TTraits>::ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
{
    new (apEntry) EntryType(aKey, aValue, apNext);
}

// src: PC_PDB_2019 0x1424bfd90 (GetNewEntry for unsigned short; this body compiles to that copy exactly)
// The write-back on every pass, the mask held in a local and the single candidate pointer are what the kept copy
// needs; the step and the mask as two statements is what this caller needs (the kept copy matches either way).
// The local names uiMask and pCandidate are ours.
template <class TTraits>
typename BSTScatterTableKernel<TTraits>::EntryType* BSTScatterTableKernel<TTraits>::GetNewEntry(EntryType* apTable)
{
    EntryType* pFree = 0;
    if (uiFree > 0)
    {
        const unsigned int uiMask = uiSize - 1;
        do
        {
            --uiLastFree;
            uiLastFree &= uiMask;
            EntryType* pCandidate = &apTable[uiLastFree];
            if (!pCandidate->pNext)
                pFree = pCandidate;
        } while (!pFree);
        --uiFree;
    }
    return pFree;
}

// src: PC_PDB_2019 0x1424c1290 (SetAt with an entry, for unsigned short: the parameters)
// The entry form used when the table is rebuilt: the stored entry is copied whole, with no search for the key.
template <class TTraits>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry)
{
    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (!pEntry->pNext)
        {
            memcpy_s(pEntry, sizeof(EntryType), apEntry, sizeof(EntryType));
            pEntry->pNext = pTerminator;
            --uiFree;
            return true;
        }

        EntryType* pFree = GetNewEntry(apTable);
        EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
        if (pEntry == pHome)
        {
            memcpy_s(pFree, sizeof(EntryType), apEntry, sizeof(EntryType));
            pFree->pNext = pEntry->pNext;
            pEntry->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pFree;
            memcpy_s(pEntry, sizeof(EntryType), apEntry, sizeof(EntryType));
            pEntry->pNext = pTerminator;
        }
        return true;
    }
    return false;
}
template <class TTraits>
template <class TFunctor>
inline bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& aFunctor)
{
    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, aHashValue);
        if (!pEntry->pNext)
        {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            return true;
        }

        EntryType* pIter = pEntry;
        do
        {
            if (pIter->QKey() == aKey)
            {
                aFunctor(pIter->QValue());
                pIter->SetValue(aValue);
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != pTerminator);

        EntryType* pFree = GetNewEntry(apTable);
        if (pFree)
        {
            EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
            if (pEntry == pHome)
            {
                ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                pEntry->pNext = pFree;
            }
            else
            {
                EntryType* pPrev = pHome;
                while (pPrev->pNext != pEntry)
                    pPrev = pPrev->pNext;
                memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
                pPrev->pNext = pFree;
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

// src: PC_PDB_2019 0x1424c16f0 (SetAtImpl for unsigned short), 0x1424c1070 (RemoveImpl for unsigned short), 0x1424baca0 (ForEachImpl for the orphan array's shim); src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the constructor, the destructor, Rehash, SetAtImpl, RemoveImpl, ForEachImpl with their parameters, the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

    static void NoOpKill(const KeyType&, const ValueType&) {}

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    template <class TFunctor>
    void ForEachImpl(TFunctor& aFunctor) const;

private:
    void Rehash();

    typename TTraits::EntryType* pTable;
};

// src: PC_PDB_2019 0x1424bd5b0 (the constructor), 0x1424be300 (the destructor), 0x1424bc780 (KillTable), 0x1424c09c0
// (Rehash), 0x1424baca0 (ForEachImpl for the orphan array's shim): template members instantiated in this unit.
// The constructor and KillTable compile to the game's kept copies exactly; the destructor and Rehash do so row for
// row (the checker cannot name one callee of each). ForEachImpl follows the kept copy's begin/end walk but does not
// compile to it yet. NoOpKill is our name for the empty callback the destructor passes (folded in the game).
extern char BSTScatterTableKernel_deadbeef_ushort_BSTSetKeyValuePolicy;

template <class TTraits>
BSTScatterTableBase<TTraits>::BSTScatterTableBase(unsigned int auiSize)
{
    unsigned int uiNewSize;
    if (auiSize)
    {
        uiNewSize = 1;
        unsigned int uiBits = 31;
        while (uiNewSize < auiSize && uiBits--)
            uiNewSize += uiNewSize;
    }
    else
    {
        uiNewSize = 0;
    }
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    this->pTerminator = reinterpret_cast<typename TTraits::EntryType*>(&BSTScatterTableKernel_deadbeef_ushort_BSTSetKeyValuePolicy);
    typename TTraits::EntryType* pNewTable = auiSize ? this->Allocate(uiNewSize) : 0;
    pTable = pNewTable;
    if (auiSize && pNewTable)
    {
        unsigned int uiCount = this->uiSize;
        while (uiCount--)
        {
            pNewTable->pNext = 0;
            ++pNewTable;
        }
    }
}

// src: PC_PDB_2019 0x1424bc780 (KillTable for a plain function: the parameters)
template <class TTraits>
template <class TFunctor>
void BSTScatterTableBase<TTraits>::KillTable(TFunctor& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        typename TTraits::EntryType* pEntry = pTable;
        unsigned int uiCount = this->uiSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
            {
                aFunctor(pEntry->QKey(), pEntry->QValue());
                pEntry->pNext = 0;
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

// src: PC_PDB_2019 0x1424be300 (the destructor)
template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    KillTable(NoOpKill, true);
}

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    typedef typename TTraits::EntryType EntryType;
    const unsigned int uiOldSize = this->uiSize;
    EntryType* pOldTable = pTable;
    const unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    pTable = this->Allocate(uiNewSize);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    if (pTable)
    {
        EntryType* pEntry = pTable;
        for (unsigned int uiCount = uiNewSize; uiCount != 0; --uiCount)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
    if (pOldTable)
    {
        EntryType* pEntry = pOldTable;
        unsigned int uiCount = uiOldSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
                this->SetAt(pTable, this->Hash(pEntry->QKey()), pEntry);
            ++pEntry;
        }
        this->Deallocate(pOldTable);
    }
}

template <class TTraits>
template <class TFunctor>
void BSTScatterTableBase<TTraits>::ForEachImpl(TFunctor& aFunctor) const
{
    typedef typename TTraits::EntryType EntryType;
    const EntryType* pIter = 0;
    const EntryType* pIterEnd = 0;
    if (pTable)
    {
        pIterEnd = pTable + this->uiSize;
        pIter = pTable;
        while (pIter < pIterEnd && !pIter->pNext)
            ++pIter;
    }
    const EntryType* pEnd = 0;
    if (pTable)
        pEnd = pTable + this->uiSize;
    while (pIter != pEnd)
    {
        if (aFunctor(pIter->QKey(), pIter->QValue()) == BSContainer::Stop)
            break;
        do
            ++pIter;
        while (pIter < pIterEnd && !pIter->pNext);
    }
}

// src: PDB 1.10.155 (class template BSTScatterTable: base, the constructor)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
public:
    BSTScatterTable(unsigned int auiSize) : BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >(auiSize) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult, with its enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PC_PDB_2019 0x1424bf030 (AddElement for unsigned short), 0x1424c0d90 (RemoveElement for unsigned short), 0x1424c0370 (QSize for unsigned short); src: PDB 1.10.155 (class template BSTSetBase: the bases, the constructor, the nested shim functor with its member, the constructor and call operator, AddElement, RemoveElement, QSize and ForEach with their parameters and the shim local)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::KeyType LookupType;

    template <class TFunctor>
    class SetForEachShimFunctor
    {
    public:
        SetForEachShimFunctor(TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const LookupType& akKey, const LookupType&)
        {
            return rFunctor(akKey);
        }

        TFunctor& rFunctor;
    };

    typedef typename TTraits::TableType TableType;

    BSTSetBase(unsigned int auiSize);

    bool AddElement(const LookupType& arElem) { return this->SetAtImpl(arElem, arElem); }
    bool RemoveElement(const LookupType& arElem) { return this->RemoveImpl(arElem); }
    unsigned int QSize() const { return this->uiSize - this->uiFree; }

    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        SetForEachShimFunctor<TFunctor> kfunctorShim(arFunctor);
        this->ForEachImpl(kfunctorShim);
    }
};

template <class TTraits>
BSTSetBase<TTraits>::BSTSetBase(unsigned int auiSize) : TableType(auiSize)
{
}

// src: PDB 1.10.155 (class template BSTSet: the base, the constructor)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
public:
    BSTSet(unsigned int auiSize);
};

template <class TLookup, template <class> class THashPolicy>
BSTSet<TLookup, THashPolicy>::BSTSet(unsigned int auiSize) : BSTSetBase(auiSize)
{
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, operator[] with
// its parameter, AddUninitialized, the two Add overloads with their parameters, InitialReserve with its parameter and
// Clear with its parameter; the inline members with their bodies as the template defines them)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return this->QBuffer()[aiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    void Swap(unsigned int aiLeftIndex, unsigned int aiRightIndex)
    {
        T& rLeft = (*this)[aiLeftIndex];
        T& rRight = (*this)[aiRightIndex];
        const T item = rLeft;
        rLeft = rRight;
        rRight = item;
    }

    bool InitialReserve(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<TAllocator> allocator(this);
        return BSTArrayBase::InitialReserve(allocator, auiCount, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pItem = static_cast<T*>(this->QBuffer());
        if (pItem)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiItem = 0; uiItem < uiCount; ++uiItem)
            {
                pItem->~T();
                ++pItem;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x14074b230 (the functor's call operator for unsigned short); src: PDB 1.10.155 (struct template ArrayQuickSortFunctor: the call operator with its parameters)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arLeft < arRight)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x14074ac10 (the partition for unsigned short); src: PDB 1.10.155 (function template ArrayPartitionRecursive with its parameters)
template <class T, class TFunctor, class TAllocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    const T& rPivot = arArray[aiLowIndex];
    while (uiLow < uiHigh)
    {
        while (uiLow < uiHigh && arFunctor(arArray[uiHigh], rPivot) > 0)
            --uiHigh;
        while (uiLow < uiHigh && arFunctor(arArray[uiLow], rPivot) <= 0)
            ++uiLow;
        if (uiLow < uiHigh)
            arArray.Swap(uiLow, uiHigh);
    }
    arArray.Swap(aiLowIndex, uiHigh);
    return uiHigh;
}

// src: PC_PDB_2019 0x14074ace0 (the quicksort for unsigned short); src: PDB 1.10.155 (function template ArrayQuickSortRecursive with its parameters)
template <class T, class TFunctor, class TAllocator>
void ArrayQuickSortRecursive(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        const unsigned int uiPartitionIndex = ArrayPartitionRecursive(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (uiPartitionIndex != 0)
            ArrayQuickSortRecursive(arArray, arFunctor, aiLowIndex, uiPartitionIndex - 1);
        if (uiPartitionIndex < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, uiPartitionIndex + 1, aiHighIndex);
    }
}

// src: PC_PDB_2019 0x14074afd0 (QuickSort for unsigned short in a scrap array: the parameters)
template <class T, class TFunctor, class TAllocator>
void QuickSort(BSTArray<T, TAllocator>& arArray, const TFunctor& arFunctor)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

// src: PDB 1.10.155 (function template ArrayQuickSort with its parameter)
template <class T, class TAllocator>
void ArrayQuickSort(BSTArray<T, TAllocator>& arArray)
{
    QuickSort(arArray, ArrayQuickSortFunctor<T>());
}

// src: PDB 1.10.155 (struct, the constructor with its parameter, the call operator with its parameter; the size, 0x20)
namespace
{
    struct OrphanVertexArray : BSTArray<unsigned short, BSScrapArrayAllocator>
    {
        OrphanVertexArray(const BSTSet<unsigned short, BSTScatterTableDefaultHashPolicy>& arSet)
        {
            InitialReserve(arSet.QSize());
            arSet.ForEach(*this);
        }

        BSContainer::ForEachResult operator()(unsigned short ausIndex)
        {
            Add(ausIndex);
            return BSContainer::Continue;
        }
    };
}



// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the two members used and DeleteVertex with its
// parameter, at their offsets; the members after them are left out)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    void DeleteOrphanVertices();
    void DeleteVertex(unsigned short ausVertexIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b72a0
// Delete the remaining vertices in descending order so pending indices stay valid.
void BSNavmesh::DeleteOrphanVertices()
{
    BSTSet<unsigned short, BSTScatterTableDefaultHashPolicy> vertexSet(Vertices.size);
    for (unsigned short usVertexIndex = 0; usVertexIndex < Vertices.size; ++usVertexIndex)
        vertexSet.AddElement(usVertexIndex);

    for (unsigned int uiTriangleIndex = 0; uiTriangleIndex < Triangles.size; ++uiTriangleIndex)
    {
        for (unsigned int uiVertex = 0; uiVertex < 3; ++uiVertex)
        {
            // The index is read once into a local: the game keeps it in a register across the hash call and
            // compares that copy afterwards, where a reference to the triangle's field would be read again.
            const unsigned short usVertex = Triangles[uiTriangleIndex].Vertices[uiVertex];
            vertexSet.RemoveElement(usVertex);
        }
    }

    if (vertexSet.QSize() != 0)
    {
        OrphanVertexArray orphanVertexArray(vertexSet);
        ArrayQuickSort(orphanVertexArray);

        for (int iVertexIndex = static_cast<int>(orphanVertexArray.size) - 1; iVertexIndex >= 0; --iVertexIndex)
            DeleteVertex(orphanVertexArray[iVertexIndex]);
    }
}
}   // namespace ns_BSNavmesh_DeleteOrphanVertices
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b7f90  bspathfinding/BSNavmesh.cpp:4200
namespace ns_BSNavmesh_UpdatePrecutState {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

struct ScopedMemoryContext {
  unsigned int uiPrevious;
  explicit ScopedMemoryContext(unsigned int auiContext)
      : uiPrevious(etMemContextS) {
    etMemContextS = auiContext;
  }
  ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
  unsigned int QSize() const { return size; }
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  unsigned int Add();
  struct iterator {
    T *pItem;
    iterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
  };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &aValue) {
    key = aKey;
    value = aValue;
  }
};
template <class K, class V>
struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy> {
  K key;
  BSTScatterTableEntry *next;
  void SetKeyValue(const K &aKey, const V &) { key = aKey; }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Key K;
  typedef typename Traits::Value V;
  typedef typename Traits::Entry Entry;
  struct NoOpPreviousValueFunctor {};
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(const K &key) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *apTable);
  template <class Previous>
  bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey,
             const V &aValue, Previous &arPreviousValueHandler) {
    if (apTable) {
      Entry *pHome =
          apTable + (static_cast<size_t>(auiHashValue) & (capacity - 1));
      if (!pHome->next) {
        pHome->SetKeyValue(aKey, aValue);
        pHome->next = sentinel;
        --freeCount;
        return true;
      }
      Entry *pEntry = pHome;
      do {
        if (pEntry->key == aKey) {
          pEntry->SetKeyValue(aKey, aValue);
          return true;
        }
        pEntry = pEntry->next;
      } while (pEntry != sentinel);
      Entry *pNew = GetNewEntry(apTable);
      if (pNew) {
        Entry *pPrevious = apTable + (static_cast<size_t>(Hash(pHome->key)) &
                                      (capacity - 1));
        if (pHome == pPrevious) {
          pNew->SetKeyValue(aKey, aValue);
          pNew->next = pHome->next;
          pHome->next = pNew;
        } else {
          while (pPrevious->next != pHome)
            pPrevious = pPrevious->next;
          memcpy_s(pNew, sizeof(Entry), pHome, sizeof(Entry));
          pPrevious->next = pNew;
          pHome->SetKeyValue(aKey, aValue);
          pHome->next = sentinel;
        }
        return true;
      }
    }
    return false;
  }
  __forceinline bool find(const K &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool GetAt(const K &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(const K &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  __forceinline void Insert(const typename Traits::Key &key,
                            const typename Traits::Value &value) {
    unsigned int hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!Kernel::SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }

private:
  void Rehash();
};

template <class K, class V> class BSTHashMap {
public:
  unsigned __int64 uiPad;
  BSTScatterTableBase<BSTScatterTableTraits<
      K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
      BSTScatterTableHeapAllocator<
          BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>>,
      8>>
      Table;
};

template <class K, template <class> class Hash, template <class> class Alloc>
struct BSTSetTraits {
  typedef K key_type;
  typedef BSTScatterTableTraits<
      K, K, BSTSetKeyValuePolicy, Hash<K>,
      Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy>>, 8>
      TableTraits;
};
template <class Traits> class BSTSetBase {
public:
  typedef typename Traits::key_type key_type;
  typedef BSTScatterTableBase<typename Traits::TableTraits> TableType;
  bool GetIsElement(const key_type &arElem) const {
    typename TableType::Entry *pEntry;
    return Table.find(arElem, pEntry);
  }
  __forceinline void Insert(const key_type &arElem) {
    Table.Insert(arElem, arElem);
  }
  __forceinline void Remove(const key_type &arElem) { Table.RemoveAt(arElem); }

  unsigned __int64 uiPad;
  TableType Table;
};

static unsigned int NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh = 0x00f00000;

static const unsigned short BSNAVMESH_INVALID_TRIANGLE = 0xffff;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int uiTriangleFlags;
  char cTraversalFlags[4];

  unsigned char GetPrecutCount() const {
    return static_cast<unsigned char>((uiTriangleFlags & NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh) >> 20);
  }
  void SetPrecutCount(unsigned char aucCount) {
    uiTriangleFlags = (uiTriangleFlags & ~NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh) |
                      ((static_cast<unsigned int>(aucCount) << 20) &
                       NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh);
  }
  void SetDeleted(bool abDeleted) {
    if (abDeleted)
      uiTriangleFlags |= 0x20;
    else
      uiTriangleFlags &= ~0x20;
  }
  bool GetEdgeHasExtraInfo(unsigned int auiEdge) const {
    return (uiTriangleFlags & (1 << auiEdge)) != 0;
  }
  void ClearEdge(int aiEdge) {
    uiTriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = BSNAVMESH_INVALID_TRIANGLE;
  }
  void SetEdgeTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    uiTriangleFlags &= ~(1 << auiEdge);
    Triangles[auiEdge] = ausTriangle;
  }
  void SetTriangle(unsigned int auiEdge, unsigned short ausTriangle) {
    Triangles[auiEdge] = ausTriangle;
  }
};

class BSNavmesh {
public:
  struct DisabledLink {
    unsigned short TriangleA;
    unsigned short TriangleB;
    int EdgeA;
    int EdgeB;
  };

  virtual ~BSNavmesh();
  void UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut);
  void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                     unsigned short aNewTriIndex, int aNewEdgeIndex);
  void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

  unsigned int uiRefCount;
  char Vertices[0x18];
  BSTArray<BSNavmeshTriangle> Triangles;
  char EdgeDoorCoverGridObstacleData[0x138 - 0x40];
  BSTHashMap<unsigned int, BSTArray<unsigned short> *> Precuts;
  BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy,
                          BSTScatterTableHeapAllocator>>
      ActivePrecutsA;
  BSTHashMap<unsigned int, unsigned int> PortalSwapsA;
  BSTArray<DisabledLink> DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b7f90
void BSNavmesh::UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut) {
  ScopedMemoryContext context(0x48);
  BSTArray<unsigned short> *pPrecutTriangles;
  if (!Precuts.Table.GetAt(aPrecutID, pPrecutTriangles) || !pPrecutTriangles)
    return;
  if (ActivePrecutsA.GetIsElement(aPrecutID) == aEnablePrecut)
    return;
  if (aEnablePrecut)
    ActivePrecutsA.Insert(aPrecutID);
  else
    ActivePrecutsA.Remove(aPrecutID);
  for (BSTArray<unsigned short>::iterator it = pPrecutTriangles->begin(),
                                         itEnd = pPrecutTriangles->end();
       it != itEnd; ++it) {
    unsigned short usTriangle = *it;
    if (usTriangle >= Triangles.QSize())
      continue;
    BSNavmeshTriangle &rTriangle = Triangles[usTriangle];
    unsigned char ucPrecutCount = rTriangle.GetPrecutCount();
    bool bChanged;
    if (aEnablePrecut) {
      bChanged = ucPrecutCount == 0;
      if (ucPrecutCount < 15)
        rTriangle.SetPrecutCount(ucPrecutCount + 1);
    } else {
      bChanged = ucPrecutCount == 1;
      if (ucPrecutCount != 0)
        rTriangle.SetPrecutCount(ucPrecutCount - 1);
    }
    if (!bChanged)
      continue;
    rTriangle.SetDeleted(aEnablePrecut);
    for (unsigned int uiEdge = 0; uiEdge < 3; ++uiEdge) {
      if (!rTriangle.GetEdgeHasExtraInfo(uiEdge)) {
      unsigned short usAdjacent = rTriangle.Triangles[uiEdge];
      bool bFound = false;
      if (usAdjacent < Triangles.QSize()) {
        BSNavmeshTriangle &rAdjacent = Triangles[usAdjacent];
        for (unsigned int uiAdjacentEdge = 0; uiAdjacentEdge < 3 && !bFound;
             ++uiAdjacentEdge) {
          if (!rAdjacent.GetEdgeHasExtraInfo(uiAdjacentEdge) &&
              rAdjacent.Triangles[uiAdjacentEdge] == usTriangle) {
            if (aEnablePrecut) {
              bool bExists = false;
              for (DisabledLink *pLink = DisabledLinksA.begin(),
                                *pLinkEnd = DisabledLinksA.end();
                   pLink != pLinkEnd; ++pLink) {
                if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge)
                  bExists = true;
                else if (pLink->TriangleB == usTriangle &&
                         pLink->EdgeB == uiEdge)
                  bExists = true;
              }
              if (!bExists) {
                DisabledLink &rLink = DisabledLinksA[DisabledLinksA.Add()];
                rLink.TriangleB = usAdjacent;
                rLink.TriangleA = usTriangle;
                rLink.EdgeA = uiEdge;
                rLink.EdgeB = uiAdjacentEdge;
              }
              rAdjacent.ClearEdge(uiAdjacentEdge);
            } else {
              rAdjacent.SetEdgeTriangle(uiAdjacentEdge, usTriangle);
            }
            bFound = true;
          }
        }
      }
      if (!bFound) {
        int iOtherEdge = -1;
        bool bLinked = false;
        unsigned short usOther = BSNAVMESH_INVALID_TRIANGLE;
        for (DisabledLink *pLink = DisabledLinksA.begin(),
                          *pLinkEnd = DisabledLinksA.end();
             pLink != pLinkEnd; ++pLink) {
          if (pLink->TriangleA == usTriangle && pLink->EdgeA == uiEdge) {
            usOther = pLink->TriangleB;
            iOtherEdge = pLink->EdgeB;
            bLinked = true;
          } else if (pLink->TriangleB == usTriangle &&
                     pLink->EdgeB == uiEdge) {
            iOtherEdge = pLink->EdgeA;
            usOther = pLink->TriangleA;
            bLinked = true;
          }
        }
        if (bLinked) {
          BSNavmeshTriangle &rOther = Triangles[usOther];
          rOther.ClearEdge(iOtherEdge);
          rOther.SetTriangle(iOtherEdge, aEnablePrecut ? BSNAVMESH_INVALID_TRIANGLE
                                                       : usTriangle);
        }
      }
      } else if (aEnablePrecut) {
        SetPortalSwap(usTriangle, uiEdge, BSNAVMESH_INVALID_TRIANGLE, 0);
      } else {
        ReenablePortal(usTriangle, uiEdge);
      }
    }
  }
}
}   // namespace ns_BSNavmesh_UpdatePrecutState
