// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "types/EditorNavMeshBoundsVertex.h"
#include "types/EditorNavMeshBoundsTriangle.h"

// @f4 0x142511550  bspathfinding/BSNavmeshBounds.cpp:446
namespace ns_EditorNavMeshBounds_dtor {

// Block header of an array whose storage comes from the thread's scrap heap.
// src: PDB 1.10.155
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;  // 00
    void* pBuffer;          // 08
    uint32_t uiAllocSize;   // 10
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

// A growable array of pointers backed by the scrap heap.
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;  // 18

    ~BSScrapArray()
    {
        if (pBuffer != nullptr) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

// Vertices and triangles of a navigation mesh in editor form.
// src: PDB 1.10.155
struct EditorNavMeshBounds {
    void Clear();

    BSScrapArray Vertices;   // 00
    BSScrapArray Triangles;  // 20

    // Releases both arrays after dropping their elements.
    ~EditorNavMeshBounds();
};

void EditorNavMeshBounds_Clear(EditorNavMeshBounds* self);

void EditorNavMeshBounds::Clear()
{
    EditorNavMeshBounds_Clear(this);
}

EditorNavMeshBounds::~EditorNavMeshBounds()
{
    Clear();
}
}   // namespace ns_EditorNavMeshBounds_dtor

// @f4 0x142511700  bspathfinding/BSNavmeshBounds.cpp:474
namespace ns_EditorNavMeshBounds_MakeConvex {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


// src: PC_PDB_2019 (class name)
class EditorNavMeshBounds {
public:
    // src: PC_PDB_2019 0x142511700
    void MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& otherBounds);

private:
    // src: PC_PDB_2019 0x142512950
    void GetAdjacentVerts(const EditorNavMeshBoundsVertex* vertex, BSScrapArray<EditorNavMeshBoundsVertex*>* adjacent);
    // src: PC_PDB_2019 0x142512c50
    bool CanMakeTriangle(const EditorNavMeshBoundsVertex* a, const EditorNavMeshBoundsVertex* b,
                         const EditorNavMeshBoundsVertex* c, const BSScrapArray<EditorNavMeshBounds*>& otherBounds) const;
    // src: PC_PDB_2019 0x142513240
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* a, EditorNavMeshBoundsVertex* b, EditorNavMeshBoundsVertex* c);

    uint64_t Vertices_pScrapHeap;
    BSTArray<EditorNavMeshBoundsVertex*, BSTArrayHeapAllocator> vertices;
};

// Keeps closing triangles over vertices with exactly two neighbours until none can be added.
void EditorNavMeshBounds::MakeConvex(const BSScrapArray<EditorNavMeshBounds*>& aOtherBounds)
{
    bool added;
    do {
        added = false;
        uint32_t count = vertices.size;
        for (uint32_t i = 0; i < count; ++i) {
            EditorNavMeshBoundsVertex* vertex = vertices[i];
            BSScrapArray<EditorNavMeshBoundsVertex*> AdjacentVerts;
            GetAdjacentVerts(vertex, &AdjacentVerts);
            if (AdjacentVerts.size == 2 && CanMakeTriangle(AdjacentVerts[0], vertex, AdjacentVerts[1], aOtherBounds)) {
                AddNewTri(AdjacentVerts[0], vertex, AdjacentVerts[1]);
                added = true;
            }
        }
    } while (added);
}
}   // namespace ns_EditorNavMeshBounds_MakeConvex

// @f4 0x142511a10  bspathfinding/BSNavmeshBounds.cpp:712
namespace ns_EditorNavMeshBounds_FromNavMeshBounds {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};


class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    bool Allocate(uint32_t auiCount, uint32_t auiItemSize);
    bool Reallocate(uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount,
                    uint32_t auiItemSize);

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSTArrayBase's constructor (0x141b10d00).
void BSTArrayBase_ctor(uint32_t* apSize);

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayAllocatorFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(&size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->pData)
        {
            size = 0;
        }
    }

    bool SetSize(uint32_t auiNewSize)
    {
        bool bResult = true;
        if (auiNewSize == 0)
        {
            Clear();
        }
        else if (auiNewSize != size)
        {
            if (auiNewSize > this->uiCapacity)
            {
                if (this->uiCapacity == 0)
                {
                    bResult = Allocator::Allocate(auiNewSize, sizeof(T));
                }
                else
                {
                    bResult = Allocator::Reallocate(auiNewSize, size, 0, 0, sizeof(T));
                }
            }
        }
        if (bResult)
        {
            size = auiNewSize;
        }
        return bResult;
    }

    uint32_t Add(const T& aItem)
    {
        ScrapArrayAllocatorFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                            this->uiCapacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != (uint32_t)-1)
        {
            new (&static_cast<T*>(this->pData)[uiIndex]) T(aItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& aItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arArray[i] == aItem)
        {
            uiIndex = i;
        }
    }
    if (uiIndex == (uint32_t)-1)
    {
        uiIndex = arArray.Add(aItem);
    }
    return uiIndex;
}

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    NiPoint3 kPosition;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void* pUnknown30;
};

struct EditorNavMeshBoundsTriangle
{
    static void* operator new(size_t stSize)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(stSize, 8);
    }

    EditorNavMeshBoundsVertex* pVertices[3];
};

// The vertex array's SetSize is out of line in the game (0x142513f20); the triangle array's is inlined.
template <>
bool BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>::SetSize(uint32_t auiNewSize);

struct NavMeshBoundsTriangle
{
    uint16_t usVertices[3];
};

class BSNavmeshBounds
{
public:
    char pad00[0x18];
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    uint16_t usTriangleCount;
    uint16_t usVertexCount;
};

class EditorNavMeshBounds
{
public:
    void FromNavMeshBounds(const BSNavmeshBounds* apBounds);

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// Builds the editable vertex and triangle lists from a navmesh's bounds: one scrap-heap vertex per bounds vertex,
// one triangle per bounds triangle, and each triangle registered once with each of its three vertices.
// src: PC_PDB_2019 0x142511a10
void EditorNavMeshBounds::FromNavMeshBounds(const BSNavmeshBounds* apBounds)
{
    uint16_t usVertexCount = apBounds->usVertexCount;
    Vertices.SetSize(usVertexCount);
    for (uint16_t i = 0; i < usVertexCount; ++i)
    {
        EditorNavMeshBoundsVertex* pVertex = new EditorNavMeshBoundsVertex;
        pVertex->kPosition = apBounds->pVertices[i];
        Vertices[i] = pVertex;
    }

    uint32_t uiTriangleCount = apBounds->usTriangleCount;
    Triangles.SetSize(uiTriangleCount);
    for (uint16_t j = 0; j < uiTriangleCount; ++j)
    {
        EditorNavMeshBoundsTriangle* pTriangle = new EditorNavMeshBoundsTriangle;
        for (uint32_t k = 0; k < 3; ++k)
        {
            EditorNavMeshBoundsVertex* pVertex = Vertices[apBounds->pTriangles[j].usVertices[k]];
            pTriangle->pVertices[k] = pVertex;
            AddUnique(pVertex->Triangles, pTriangle);
        }
        Triangles[j] = pTriangle;
    }
}
}   // namespace ns_EditorNavMeshBounds_FromNavMeshBounds

// @f4 0x142512520  bspathfinding/BSNavmeshBounds.cpp:615
namespace ns_EditorNavMeshBounds_VertCollapse {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();


// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(apMemory);
}

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<EditorNavMeshBoundsTriangle*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array {
public:
    Unknown_Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_Array()
    {
        Free();
        BSTArrayBase_dtor(&base);
    }

    EditorNavMeshBoundsTriangle** Data() const { return static_cast<EditorNavMeshBoundsTriangle**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(EditorNavMeshBoundsTriangle* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = base.size - index - 1;
        if (count < moved) {
            moved = count;
        }
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(EditorNavMeshBoundsTriangle*));
        --base.size;
    }

    void Add(EditorNavMeshBoundsTriangle* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(EditorNavMeshBoundsTriangle*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) EditorNavMeshBoundsTriangle*(item);
        }
    }

    // BSTArray::CopyTo.  src: f4decomp_symbols.json
    bool CopyTo(Unknown_Array& other) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown_Array Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo);

public:
    Unknown_Array Vertices;
    Unknown_Array Triangles;
};

// Merges one vertex into another: drops the triangles the two share and moves the others to the kept vertex.
// src: PC_PDB_2019 0x142512520
void EditorNavMeshBounds::VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo)
{
    Unknown_Array modifiedTris;
    apVertToCollapse->Triangles.CopyTo(modifiedTris);
    Unknown_Array trianglesToDelete;

    for (uint32_t i = 0; i < apVertToCollapseTo->Triangles.base.size; ++i) {
        uint32_t index = modifiedTris.GetItemIndex(apVertToCollapseTo->Triangles.Data()[i]);
        if (index != 0xffffffff) {
            modifiedTris.RemoveFast(index);
            trianglesToDelete.Add(apVertToCollapseTo->Triangles.Data()[i]);
        }
    }

    for (uint32_t i = 0; i < trianglesToDelete.base.size; ++i) {
        EditorNavMeshBoundsTriangle* triangle = trianglesToDelete.Data()[i];
        RemoveTriangle(triangle);
        MemoryManager::ScrapFree(triangle);
    }

    for (uint32_t i = 0; i < modifiedTris.base.size; ++i) {
        for (uint32_t j = 0; j < 3; ++j) {
            if (modifiedTris.Data()[i]->Vertices[j] == apVertToCollapse) {
                modifiedTris.Data()[i]->Vertices[j] = apVertToCollapseTo;
                apVertToCollapseTo->Triangles.Add(modifiedTris.Data()[i]);
            }
        }
    }

    apVertToCollapse->Triangles.Free();
}
}   // namespace ns_EditorNavMeshBounds_VertCollapse
