// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <new>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <cmath>
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x1424b09f0  bspathfinding/BSNavmesh.cpp:1227
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_CreateGrid {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T &operator[](uint32_t auiIndex) const { return static_cast<T *>(this->data)[auiIndex]; }
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }
    void Add(const T &arItem) {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
    }
};



class BSNavmeshGrid {
public:
    void Clear();
    void SetBoundingExtents(const NiPoint3 &aMin, const NiPoint3 &aMax, unsigned int aiNumTriangles);
    NiPoint3 GetGridPosition(unsigned int aiColumn, unsigned int aiRow);
    BSTArray<unsigned short> &GetCell(unsigned int aiColumn, unsigned int aiRow) { return pGridData[GridSize * aiRow + aiColumn]; }

    unsigned int GridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short> *pGridData;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Accept(unsigned short asTriangle, float afDelta);
};

struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDeltaZ) : fBestDeltaZ(FLT_MAX), fMaxDeltaZ(afMaxDeltaZ) {}
    virtual bool Accept(unsigned short asTriangle, float afDelta);

    float fBestDeltaZ;
    float fMaxDeltaZ;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint2 &aSegment1Start, const NiPoint2 &aSegment1End, const NiPoint2 &aSegment2Start, const NiPoint2 &aSegment2End);
};

// the thread's memory context (a thread-local the shared map does not name)
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    bool ComputeLogicalBounds(NiPoint3 &arRetMin, NiPoint3 &arRetMax);
    bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3 &arLocation, FindTriangleForLocationFilter &arFilter, float &arfRetZDiff) const;
    void CreateGrid();

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    char navmeshState40[0xd0 - 0x40];
    BSNavmeshGrid MeshGrid;
};

// src: PC_PDB_2019 0x1424b09f0
void BSNavmesh::CreateGrid() {
    MemoryContextScope context(0x48);
    unsigned int uiTriangleCount = Triangles.size;
    MeshGrid.Clear();
    if (uiTriangleCount == 0)
        return;
    NiPoint3 tempMax;
    NiPoint3 tempMin;
    if (!ComputeLogicalBounds(tempMin, tempMax))
        return;
    MeshGrid.SetBoundingExtents(tempMin, tempMax, uiTriangleCount);
    const float fColumnLen = MeshGrid.fColumnSectionLen;
    const float fRowLen = MeshGrid.fRowSectionLen;
    unsigned int uiGridSize = MeshGrid.GridSize;
    for (unsigned int uiTriangle = 0; uiTriangle < uiTriangleCount; ++uiTriangle) {
        const BSNavmeshTriangle &rTriangle = Triangles[(unsigned short)uiTriangle];
        unsigned int vertCell[3][2];
        NiPoint3 verts[3];
        float fMinY = FLT_MAX;
        float fMinX = FLT_MAX;
        float fMaxY = -FLT_MAX;
        float fMaxX = -FLT_MAX;
        for (int i = 0; i < 3; ++i) {
            NiPoint3 vertex = Vertices[rTriangle.Vertices[i]].Location;
            verts[i] = vertex;
            if (verts[i].x < fMinX)
                fMinX = verts[i].x;
            if (verts[i].x > fMaxX)
                fMaxX = verts[i].x;
            if (verts[i].y < fMinY)
                fMinY = verts[i].y;
            if (verts[i].y > fMaxY)
                fMaxY = verts[i].y;
            vertCell[i][0] = (unsigned int)floorf((verts[i].x - tempMin.x) / fColumnLen);
            vertCell[i][1] = (unsigned int)floorf((verts[i].y - tempMin.y) / fRowLen);
            if (vertCell[i][0] >= uiGridSize)
                vertCell[i][0] = uiGridSize - 1;
            if (vertCell[i][1] >= uiGridSize)
                vertCell[i][1] = uiGridSize - 1;
        }
        unsigned int uiMaxColumn = vertCell[0][0];
        unsigned int uiMinColumn = vertCell[0][0];
        unsigned int uiMaxRow = vertCell[0][1];
        unsigned int uiMinRow = vertCell[0][1];
        for (int i = 1; i < 3; ++i) {
            if (vertCell[i][0] < uiMinColumn)
                uiMinColumn = vertCell[i][0];
            if (vertCell[i][0] > uiMaxColumn)
                uiMaxColumn = vertCell[i][0];
            if (vertCell[i][1] < uiMinRow)
                uiMinRow = vertCell[i][1];
            if (vertCell[i][1] > uiMaxRow)
                uiMaxRow = vertCell[i][1];
        }
        if (uiMinColumn == uiMaxColumn && uiMinRow == uiMaxRow) {
            MeshGrid.GetCell(uiMinColumn, uiMinRow).Add((unsigned short)uiTriangle);
        } else {
            for (unsigned int uiColumn = uiMinColumn; uiColumn <= uiMaxColumn; ++uiColumn) {
                for (unsigned int uiRow = uiMinRow; uiRow <= uiMaxRow; ++uiRow) {
                    if ((vertCell[0][0] == uiColumn && vertCell[0][1] == uiRow) || (vertCell[1][0] == uiColumn && vertCell[1][1] == uiRow) ||
                        (vertCell[2][0] == uiColumn && vertCell[2][1] == uiRow)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    NiPoint3 topLeft;
                    NiPoint3 bottomRight;
                    NiPoint3 bottomLeft;
                    NiPoint3 topRight;
                    bottomLeft = MeshGrid.GetGridPosition(uiColumn, uiRow);
                    bottomRight = MeshGrid.GetGridPosition(uiColumn + 1, uiRow);
                    topLeft = MeshGrid.GetGridPosition(uiColumn, uiRow + 1);
                    topRight = MeshGrid.GetGridPosition(uiColumn + 1, uiRow + 1);
                    // the second vertex is tested against the third vertex's y, as the game does
                    if ((verts[0].x <= topRight.x && verts[0].y <= topRight.y && verts[0].x >= bottomLeft.x && verts[0].y >= bottomLeft.y) ||
                        (verts[1].x <= topRight.x && verts[1].y <= topRight.y && verts[1].x >= bottomLeft.x && verts[2].y >= bottomLeft.y) ||
                        (verts[2].x <= topRight.x && verts[2].y <= topRight.y && verts[2].x >= bottomLeft.x && verts[2].y >= bottomLeft.y)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    FindTriangleForLocationFilterCheckDeltaZ filter(64.0f);
                    float fdontCare;
                    if (IsPointInsideTriangle((unsigned short)uiTriangle, bottomLeft, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, bottomRight, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, topLeft, filter, fdontCare) ||
                        IsPointInsideTriangle((unsigned short)uiTriangle, topRight, filter, fdontCare)) {
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                        continue;
                    }
                    bool bIntersects = false;
                    for (unsigned int uiCellEdge = 0; uiCellEdge < 4 && !bIntersects; ++uiCellEdge) {
                        NiPoint3 cellEdge0;
                        NiPoint3 cellEdge1;
                        switch (uiCellEdge) {
                        case 0:
                            cellEdge0 = bottomLeft;
                            cellEdge1 = bottomRight;
                            break;
                        case 1:
                            cellEdge0 = bottomRight;
                            cellEdge1 = topRight;
                            break;
                        case 2:
                            cellEdge0 = topRight;
                            cellEdge1 = topLeft;
                            break;
                        case 3:
                            cellEdge0 = topLeft;
                            cellEdge1 = bottomLeft;
                            break;
                        }
                        for (int iTriEdge = 0; iTriEdge < 3; ++iTriEdge) {
                            NiPoint3 triEdge0;
                            NiPoint3 triEdge1;
                            switch (iTriEdge) {
                            case 0:
                                triEdge0 = verts[0];
                                triEdge1 = verts[1];
                                break;
                            case 1:
                                triEdge0 = verts[1];
                                triEdge1 = verts[2];
                                break;
                            case 2:
                                triEdge0 = verts[2];
                                triEdge1 = verts[0];
                                break;
                            }
                            if (BSNavmeshMath::Find2DIntersection(NiPoint2(cellEdge0.x, cellEdge0.y), NiPoint2(cellEdge1.x, cellEdge1.y),
                                    NiPoint2(triEdge0.x, triEdge0.y), NiPoint2(triEdge1.x, triEdge1.y))) {
                                bIntersects = true;
                                break;
                            }
                        }
                    }
                    if (bIntersects)
                        MeshGrid.GetCell(uiColumn, uiRow).Add((unsigned short)uiTriangle);
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_CreateGrid
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b18a0  bspathfinding/BSNavmesh.cpp:1511
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_RemoveTrianglesFromGrid {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b18a0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, layouts; the grid helpers'
//      bodies as the game's own kept copies of them have them)
// Private stand-ins over include/ BSTArray.h until include/ has these types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// NiPoint3 is the kit's shared header (with its three-float constructor).

// src: PDB 1.10.155 (bases, operator[], QSize, RemoveFast, MoveItems and their parameters): a fast removal moves the
// last items into the gap instead of shifting the rest
template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t aiIndex) { return QBuffer()[aiIndex]; }
    uint32_t QSize() const { return size; }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
    {
        uint32_t remaining = size - aiIndex - aiHowMany;
        uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
        MoveItems(aiIndex, size - moveCount, moveCount);
        size -= aiHowMany;
    }

    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }
};



// src: PDB 1.10.155 (members, GetGridRowAndColumn, GetTriangleArray and their parameters)
struct BSNavmeshGrid
{
    // the grid cell of a location, each index clamped to the grid
    void GetGridRowAndColumn(const NiPoint3& aLoc, unsigned int* apRetRow, unsigned int* apRetCol) const
    {
        float fColumn = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
        float fRow = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;
        int iColumn = static_cast<int>(floorf(fColumn));
        unsigned int uiLast = iGridSize - 1;
        *apRetCol = iColumn > static_cast<int>(uiLast) ? uiLast : (iColumn < 0 ? 0 : iColumn);
        int iRow = static_cast<int>(floorf(fRow));
        uiLast = iGridSize - 1;
        *apRetRow = iRow > static_cast<int>(uiLast) ? uiLast : (iRow < 0 ? 0 : iRow);
    }

    BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangleArray(unsigned int aiColumn, unsigned int aiRow)
    {
        return &GridData[iGridSize * aiRow + aiColumn];
    }

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (members, RemoveTrianglesFromGrid); the ranges this function does not touch are gaps
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    bool RemoveTrianglesFromGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex);

    uint8_t unknown008[0x8];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t unknown040[0x90];
    BSNavmeshGrid MeshGrid;
};

// Takes the triangles from ausFirstTriangleIndex to ausLastTriangleIndex out of every grid cell their bounds cover.
bool BSNavmesh::RemoveTrianglesFromGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex)
{
    AutoMemContext memContext(MC_NM_DATA, false, __FILE__, __LINE__);

    for (unsigned short usTriangle = ausFirstTriangleIndex; usTriangle <= ausLastTriangleIndex; ++usTriangle)
    {
        NiPoint3 kMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 kMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        const BSNavmeshTriangle& kTriangle = Triangles[usTriangle];
        for (int iVertex = 0; iVertex < 3; ++iVertex)
        {
            const NiPoint3& kLocation = Vertices[kTriangle.Vertices[iVertex]].Location;
            if (kLocation.x < kMin.x)
                kMin.x = kLocation.x;
            if (kLocation.x > kMax.x)
                kMax.x = kLocation.x;
            if (kLocation.y < kMin.y)
                kMin.y = kLocation.y;
            if (kLocation.y > kMax.y)
                kMax.y = kLocation.y;
        }

        unsigned int uiFirstRow;
        unsigned int uiFirstColumn;
        unsigned int uiLastRow;
        unsigned int uiLastColumn;
        MeshGrid.GetGridRowAndColumn(kMin, &uiFirstRow, &uiFirstColumn);
        MeshGrid.GetGridRowAndColumn(kMax, &uiLastRow, &uiLastColumn);

        for (unsigned int uiRow = uiFirstRow; uiRow <= uiLastRow; ++uiRow)
        {
            for (unsigned int uiColumn = uiFirstColumn; uiColumn <= uiLastColumn; ++uiColumn)
            {
                BSTArray<unsigned short, BSTArrayHeapAllocator>* ptriangles = MeshGrid.GetTriangleArray(uiColumn, uiRow);
                uint32_t found = 0xFFFFFFFF;
                uint32_t uiSize = ptriangles->QSize(); // Q14: the cell triangle count, kept for the bytes (the PDB lists no such local; reading QSize() in the loop condition, or a break loop, makes the target DIFFER)
                for (uint32_t index = 0; index < uiSize && found == 0xFFFFFFFF; ++index)
                {
                    if ((*ptriangles)[index] == usTriangle)
                        found = index;
                }
                if (found != 0xFFFFFFFF)
                    ptriangles->RemoveFast(found, 1);
            }
        }
    }

    return true;
}
}   // namespace ns_BSNavmesh_RemoveTrianglesFromGrid
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b65f0  bspathfinding/BSNavmesh.cpp:3473
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_AddClosedDoor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static const uint32_t kInvalidArrayIndex = UINT32_MAX;

template <class T, class Allocator>
class NavmeshArray : public BSTArray<T, Allocator> {
public:
    ~NavmeshArray() {
        if (Allocator::data) {
            for (uint32_t index = 0; index < size; ++index) {
                (*this)[index].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return Allocator::data[index]; }

    uint32_t AddUninitialized() {
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, Allocator::capacity, sizeof(T));
    }

    uint32_t Add(const T& value) {
        const uint32_t index = AddUninitialized();
        if (index != kInvalidArrayIndex) {
            void* slot = &(*this)[index];
            if (slot) {
                ::new (slot) T(value);
            }
        }
        return index;
    }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
    virtual uint32_t GetType() = 0;
    virtual uint32_t GetDoorID() const = 0;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Attach(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pointer->uiRefCount));
        }
    }

    static void Detach(T* pointer) {
        if (pointer && pointer->DecRef() == 0) {
            delete pointer;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) { RefCount<T>::Attach(pointer); }
    ~BSTSmartPointer() { RefCount<T>::Detach(pointer); }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        if (pointer != other.pointer) {
            // Q14: Cache the replacement after the identity check.
            T* current = other.pointer;
            RefCount<T>::Attach(current);
            RefCount<T>::Detach(pointer);
            pointer = current;
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return get(); }

private:
    T* pointer;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    uint8_t obstacleOwner[0x10];
    NiPoint3A origin;
    uint8_t obstacleTransform[0x40];
    NiMatrix3 orientation;
    uint8_t obstacleBounds[0x20];
    hkAabb bounds;
};

struct BSNavmeshTriangle {
    enum { kClosedDoor = 0x08 };

    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> door;
    uint16_t triangleIndex;
};

class BSNavmeshClosedDoorInfoArray : public NavmeshArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> {};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPointer<BSNavmeshObstacleData>& aspData);

protected:
    template <class Allocator>
    // Q14: The callee receives the fudge address and has no aliasing side effects.
    __declspec(noalias) void GetOverlappedTriangleList_Priv(const NiPointer<BSNavmeshObstacleData>& aspData, const NiPoint3& fudge,
                                       BSTArray<uint16_t, Allocator>& triangles);

private:
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    NavmeshArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t ExtraEdgeInfo[0x18];
    uint8_t DoorPortals[0x18];
    BSNavmeshClosedDoorInfoArray ClosedDoors;
};

static_assert(sizeof(BSNavmeshTriangle) == 0x18, "Navmesh triangle stride");
static_assert(sizeof(BSNavmeshClosedDoorInfo) == 0x10, "Closed door record stride");
static_assert(sizeof(BSTArray<uint16_t, BSScrapArrayAllocator>) == 0x20, "Scrap array size");
static_assert(sizeof(BSNavmeshClosedDoorInfoArray) == 0x18, "Heap array size");

enum MEM_CONTEXT { kPathing = 0x48 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class ScopedPathingMemoryContext {
public:
    ScopedPathingMemoryContext() : previous(etMemContextS) { etMemContextS = kPathing; }
    ~ScopedPathingMemoryContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

// src: PC_PDB_2019 0x1424b65f0
bool BSNavmesh::AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& aspDoor,
                             const NiPointer<BSNavmeshObstacleData>& aspData) {
    const ScopedPathingMemoryContext memoryContext;

    // Q14: Compute the extents before initializing the inset vector.
    hkVector4f dimensions;
    dimensions.setSub(aspData->bounds.m_max, aspData->bounds.m_min);
    NiPoint3 fudge(NiPoint3::ZERO);
    // Inset both faces of the obstacle along its shortest axis.
    const float inset = -0.49f;
    if (fabsf(dimensions(0)) < fabsf(dimensions(1))) {
        if (fabsf(dimensions(0)) < fabsf(dimensions(2)))
            fudge.x = fabsf(dimensions(0)) * inset;
        else
            fudge.z = fabsf(dimensions(2)) * inset;
    } else {
        if (fabsf(dimensions(1)) < fabsf(dimensions(2)))
            fudge.y = fabsf(dimensions(1)) * inset;
        else
            fudge.z = fabsf(dimensions(2)) * inset;
    }

    NavmeshArray<uint16_t, BSScrapArrayAllocator> overlappedTriangles;
    GetOverlappedTriangleList_Priv<BSScrapArrayAllocator>(aspData, fudge, overlappedTriangles);
    for (uint32_t index = 0; index < overlappedTriangles.size; ++index) {
        Triangles[overlappedTriangles[index]].flags |= BSNavmeshTriangle::kClosedDoor;

        BSNavmeshClosedDoorInfo doorInfo;
        doorInfo.door = aspDoor;
        doorInfo.triangleIndex = overlappedTriangles[index];

        // Q14: Keep the array reference local to the duplicate check and insertion.
        BSNavmeshClosedDoorInfoArray& doors = ClosedDoors;
        uint32_t found = kInvalidArrayIndex;
        const uint32_t doorCount = doors.size;
        for (uint32_t doorIndex = 0; doorIndex < doorCount && found == kInvalidArrayIndex; ++doorIndex) {
            const BSNavmeshClosedDoorInfo& existing = doors[doorIndex];
            const BSPathingDoor* existingDoor = existing.door.get();
            const uint32_t doorID = doorInfo.door->GetDoorID();
            if (doorID == existingDoor->GetDoorID() && doorInfo.triangleIndex == existing.triangleIndex) {
                found = doorIndex;
            }
        }
        if (found == kInvalidArrayIndex) {
            doors.Add(doorInfo);
        }
    }
    return true;
}
}   // namespace ns_BSNavmesh_AddClosedDoor
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b7020  bspathfinding/BSNavmesh.cpp:950
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_GetGridIndicesForTriangle {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" const float real_3f800000;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void RemoveAll()
    {
        if (QBuffer())
            size = 0;
    }

    T* AddUninitialized()
    {
        const uint32_t index = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T));
        return static_cast<T*>(QBuffer()) + index;
    }
};

struct BSNavmeshTriangle
{
    unsigned short usVertices[3];
    unsigned short usLinks[3];
    char pad0C[12];
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmeshGrid
{
public:
    bool IsTriangleInGridCell(unsigned short triangleIndex, unsigned int cellIndex) const;
    unsigned int uiGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
};

class BSNavmesh
{
public:
    unsigned int GetGridIndicesForTriangle(unsigned short ausTriangleIndex,
                                           BSScrapArray<unsigned int>& arGridCells) const;

private:
    char pad00[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    char pad40[0x90];
    BSNavmeshGrid MeshGrid;
};

static inline unsigned int ClampGridCoordinate(int coordinate, int lastCell)
{
    if (coordinate > lastCell)
        return lastCell;
    return coordinate < 0 ? 0 : coordinate;
}

// src: PC_PDB_2019 0x1424b7020
unsigned int BSNavmesh::GetGridIndicesForTriangle(unsigned short ausTriangleIndex,
                                                BSScrapArray<unsigned int>& arGridCells) const
{
    const unsigned short* vertexIndex = Triangles[ausTriangleIndex].usVertices;
    arGridCells.RemoveAll();

    unsigned int minRow = UINT32_MAX;
    unsigned int maxRow = 0;
    unsigned int minColumn = UINT32_MAX;
    unsigned int maxColumn = 0;

    const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const BSNavmeshGrid& grid = MeshGrid;
    const float originY = grid.GridBoundsMin.y;
    const float originX = grid.GridBoundsMin.x;
    const float invHeight = real_3f800000 / grid.fRowSectionLen;
    const float invWidth = real_3f800000 / grid.fColumnSectionLen;
    const int lastCell = static_cast<int>(grid.uiGridSize) - 1;

    for (size_t remaining = 3; remaining != 0; --remaining, ++vertexIndex)
    {
        const NiPoint3& location = vertices[*vertexIndex].Location;
        const float relativeX = (location.x - originX) * invWidth;
        const float relativeY = (location.y - originY) * invHeight;
        const unsigned int column = ClampGridCoordinate(static_cast<int>(floorf(relativeX)), lastCell);
        const unsigned int row = ClampGridCoordinate(static_cast<int>(floorf(relativeY)), lastCell);

        maxRow = maxRow > row ? maxRow : row;
        minRow = minRow < row ? minRow : row;
        maxColumn = maxColumn > column ? maxColumn : column;
        minColumn = minColumn < column ? minColumn : column;
    }

    for (unsigned int row = minRow; row < maxRow + 1; ++row)
    {
        for (unsigned int column = minColumn; column < maxColumn + 1; ++column)
        {
            const unsigned int cell = column + row * grid.uiGridSize;
            if (grid.IsTriangleInGridCell(ausTriangleIndex, cell))
            {
                const unsigned int gridSize = grid.uiGridSize;
                new (arGridCells.AddUninitialized()) unsigned int(gridSize * row + column);
            }
        }
    }
    return arGridCells.size;
}
}   // namespace ns_BSNavmesh_GetGridIndicesForTriangle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
