// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <new>
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "NiPointer.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/BSPathingCell.h"

// @f4 0x1424b1450  bspathfinding/BSNavmesh.cpp:1436
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_AddTrianglesToGrid {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// The game's global delete, which releases through the memory manager (src: PDB 1.10.155 memory types)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1424b1450 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, parameter and local names, bases, layouts and
// template arguments of the stand-in types; the template parameter names T and TAllocator are ours)

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, operator[] with
// its parameter, AddUninitialized, the two Add overloads with their parameters and Clear with its parameter; the inline
// members with their bodies as the template defines them)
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

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(amValue);
        return uiIndex;
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pItem = this->QBuffer();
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


template <class T0, class T1, template <class, class> class T2> class BSTHashMap;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <class TA, class TB> struct BSTDefaultScatterTable;
template <class TA, class TB> class BSTSmartPointer;

// src: PDB 1.10.155 (members, the constructor, GetGridRowAndColumn and the GetTriangleArray overloads with their
// parameters, with the bodies of the game's own copies 0x1424bfc90 and 0x1424bfea0; the size, 0x30)
struct BSNavmeshGrid
{
    void GetGridRowAndColumn(const NiPoint3& aLoc, unsigned int* apRetRow, unsigned int* apRetCol) const
    {
        const float fCol = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
        const float fRow = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;

        int iCol = static_cast<int>(floorf(fCol));
        int iMax = static_cast<int>(iGridSize) - 1;
        if (iCol > iMax)
            iCol = iMax;
        else if (iCol < 0)
            iCol = 0;
        *apRetCol = iCol;

        int iRow = static_cast<int>(floorf(fRow));
        iMax = static_cast<int>(iGridSize) - 1;
        if (iRow > iMax)
            iRow = iMax;
        else if (iRow < 0)
            iRow = 0;
        *apRetRow = iRow;
    }

    BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangleArray(unsigned int aiColumn, unsigned int aiRow)
    {
        return &GridData[iGridSize * aiRow + aiColumn];
    }
    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangleArray(unsigned int aiColumn, unsigned int aiRow) const;
    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangleArray(unsigned int aiGridIndex) const;

    BSNavmeshGrid();

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};



// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the members used, at their offsets, the
// size, 0x208, gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    bool AddTrianglesToGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint8_t unknown040[0x90];
    BSNavmeshGrid MeshGrid;
    uint8_t unknown100[0x108];
};

// Adds each triangle from the first to the last to every grid cell its vertices' bounds touch, in the data memory
// context, and returns true.
bool BSNavmesh::AddTrianglesToGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex)
{
    AutoMemContext memContext(MC_NM_DATA, false, __FILE__, __LINE__);

    for (unsigned int uiTriangleIndex = ausFirstTriangleIndex; uiTriangleIndex <= ausLastTriangleIndex; ++uiTriangleIndex)
    {
        const unsigned short usTriangleIndex = static_cast<unsigned short>(uiTriangleIndex); // Q14: the cast triangle index, kept for the bytes (1070 B with it and the reference below, 1064 B with the cast written inline and no reference; the PDB lists no such local)
        const BSNavmeshTriangle& triangle = Triangles[usTriangleIndex]; // Q14: the triangle reference, declared before the bounds, kept for the bytes (1070 B with it and the cast index, 1064 B without both; the PDB lists no such local)
        NiPoint3 boundsMin = { FLT_MAX, FLT_MAX, FLT_MAX };
        NiPoint3 boundsMax = { -FLT_MAX, -FLT_MAX, -FLT_MAX };
        for (unsigned int uiVertex = 0; uiVertex < 3; ++uiVertex)
        {
            const NiPoint3& vertexLocation = Vertices[triangle.Vertices[uiVertex]].Location;
            if (vertexLocation.x < boundsMin.x)
                boundsMin.x = vertexLocation.x;
            if (vertexLocation.x > boundsMax.x)
                boundsMax.x = vertexLocation.x;
            if (vertexLocation.y < boundsMin.y)
                boundsMin.y = vertexLocation.y;
            if (vertexLocation.y > boundsMax.y)
                boundsMax.y = vertexLocation.y;
        }

        unsigned int uiRowMin;
        unsigned int uiColMin;
        unsigned int uiRowMax;
        unsigned int uiColMax;
        MeshGrid.GetGridRowAndColumn(boundsMin, &uiRowMin, &uiColMin);
        MeshGrid.GetGridRowAndColumn(boundsMax, &uiRowMax, &uiColMax);

        for (unsigned int uiRow = uiRowMin; uiRow <= uiRowMax; ++uiRow)
        {
            for (unsigned int uiCol = uiColMin; uiCol <= uiColMax; ++uiCol)
            {
                BSTArray<unsigned short, BSTArrayHeapAllocator>* pCell = MeshGrid.GetTriangleArray(uiCol, uiRow);
                if (pCell)
                    pCell->Add(static_cast<unsigned short>(uiTriangleIndex));
            }
        }
    }
    return true;
}
}   // namespace ns_BSNavmesh_AddTrianglesToGrid
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
