#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "types/ScrapHeap.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSTObjectArenaScrapAlloc.h"


namespace BSContainer {
// src: PC_PDB_2019 BSContainer::ForEachResult (enumerator names src: reasoned; the visitor returns 1 to keep going)
enum ForEachResult { Stop = 0, Continue = 1 };
}



// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::BSTArray(unsigned int) (map); body from the disassembly
    BSTArray(uint32_t auiReserve) {   // parameter name src: reasoned
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::~BSTArray (map); body from the disassembly
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    // src: PC_PDB_2019 BSTArray::Add (map); body from the disassembly
    uint32_t Add(const T& arItem) {   // parameter name src: reasoned
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned
        if (index != (uint32_t)-1) {
            T* item = static_cast<T*>(Allocator::QBuffer()) + index;
            new (item) T(arItem);
        }
        return index;
    }
    // src: PC_PDB_2019 BSTArray::Add<...> (map: the constructing form); body from the disassembly
    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2) {   // parameter names src: reasoned
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned
        if (index != (uint32_t)-1) {
            T* item = Allocator::QBuffer() + index;
            new (item) T(aArg1, aArg2);
        }
        return index;
    }
    // src: PC_PDB_2019 BSTArray::Insert<...> (map); body from the disassembly
    bool Insert(uint32_t auiIndex, const T& arItem) {   // parameter names src: reasoned
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QBuffer(), Allocator::QAllocSize(), auiIndex, sizeof(T))) {
            T* item = static_cast<T*>(Allocator::QBuffer()) + auiIndex;
            new (item) T(arItem);
            return true;
        }
        return false;
    }
    // src: PC_PDB_2019 BSTArray::RemoveFast (map); body from the disassembly
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1) {   // parameter names src: reasoned
        uint32_t uiRest = size - auiIndex - auiCount;              // src: reasoned
        uint32_t uiMove = (uiRest < auiCount) ? uiRest : auiCount;  // src: reasoned
        MoveItems(Allocator::QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
    // src: PC_PDB_2019 ??$AppendTo@UBSFastNavmeshVertHandle@@VBSScrapArrayAllocator@@@?$BSTArray@... (map)
    template <class T2, class A2>
    bool AppendTo(BSTArray<T2, A2>& arDest) const;   // parameter name src: reasoned
    // src: reasoned (indexed read of the buffer)
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 BSScrapArray<T> (map)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
    // src: reasoned (allocated on the thread's scrap heap with the heap stored in front, as the disassembly shows)
    static void* operator new(size_t auiSize) {
        ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();   // src: reasoned
        void* pMem = pHeap->Allocate(auiSize + sizeof(ScrapHeap*), 8);       // src: reasoned
        if (pMem) {
            *static_cast<ScrapHeap**>(pMem) = pHeap;
            pMem = static_cast<ScrapHeap**>(pMem) + 1;
        }
        return pMem;
    }
    // src: reasoned (frees the block through the heap stored in front of it)
    static void operator delete(void* apMem) {
        ScrapHeap** pBlock = static_cast<ScrapHeap**>(apMem) - 1;   // src: reasoned
        (*pBlock)->Deallocate(pBlock);
    }
};

class BSNavmesh;

// src: PC_PDB_2019 BSFastNavmeshVertHandle
struct BSFastNavmeshVertHandle {
    // src: reasoned (fills both fields, as the disassembly's stores show)
    BSFastNavmeshVertHandle(BSNavmesh* apNavMesh, unsigned short ausVertex) : pNavMesh(apNavMesh), usVertex(ausVertex) {}
    // src: reasoned (field by field, as the inlined Add's stores show)
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& arOther) : pNavMesh(arOther.pNavMesh), usVertex(arOther.usVertex) {}
    // src: reasoned (compares both fields, as the disassembly does)
    bool operator==(const BSFastNavmeshVertHandle& arOther) const { return pNavMesh == arOther.pNavMesh && usVertex == arOther.usVertex; }

    BSNavmesh* pNavMesh;        // 0x0
    unsigned short usVertex;    // 0x8
};

// src: PC_PDB_2019 BSNavmesh (fields used; offsets from the PDB; methods from the map)
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();   // src: PC_PDB_2019 (the class has a vtable pointer)
    bool GetEdgeVertices(unsigned short ausTriangle, int aiEdge, unsigned short& ausVert0, unsigned short& ausVert1) const;   // parameter names src: reasoned

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;   // 0x10
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> (8 bytes: pPtr)
template <> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> {
public:
    // src: reasoned (stores the pointer and takes a reference, as the disassembly shows)
    BSTSmartPointer(BSNavmesh* apPtr) : pPtr(apPtr) {
        if (pPtr)
            _InterlockedIncrement((long*)&pPtr->uiRefCount);
    }
    BSNavmesh* pPtr;
};


// src: PC_PDB_2019 BSTObjectArena (64 bytes)
template <class T, class ALLOC, int SIZE>
class BSTObjectArena : public ALLOC {
public:
    // src: reasoned (constructs an element in the next reserved slot)
    template <class A>
    void Add(A aArg) {   // parameter name src: reasoned
        void* p = Reserve();   // src: reasoned
        new (p) T(aArg);
    }
private:
    void* Reserve();   // src: PC_PDB_2019 (map, private)

    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool DoCircleAndSegmentIntersect(const NiPoint3& arCenter, float afRadius, const NiPoint3& arStart, const NiPoint3& arEnd);   // parameter names src: reasoned
    static bool IsPointLeft(const NiPoint3& arStart, const NiPoint3& arEnd, const NiPoint3& arPoint);   // parameter names src: reasoned
};

namespace BSPathing {
// src: PC_PDB_2019 BSPathing::EdgeFoundVisitor (8 bytes, vtable)
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor();   // src: reasoned
    virtual BSContainer::ForEachResult operator()(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge) = 0;
};
}

namespace VelocityObstacle {
namespace Utilities {
// src: PC_PDB_2019 VelocityObstacle::Utilities::BuildOpenEdgeListsVisitor (48 bytes)
class BuildOpenEdgeListsVisitor : public BSPathing::EdgeFoundVisitor {
public:
    virtual BSContainer::ForEachResult operator()(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge);

    BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle>*>& rEdgeLists;                                                       // 0x08
    BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& rKeepMeshesAround;   // 0x10
    NiPoint3 Center;                                                                                                        // 0x18
    float fRadius;                                                                                                          // 0x24
    bool bFacingOnly;                                                                                                       // 0x28
};

// src: PC_PDB_2019 0x1425666f0
BSContainer::ForEachResult BuildOpenEdgeListsVisitor::operator()(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge)
{
    rKeepMeshesAround.Add(apMesh);
    unsigned short ivert0;   // src: PC_PDB_2019 local ivert0
    unsigned short ivert1;   // src: PC_PDB_2019 local ivert1
    if (apMesh->GetEdgeVertices(ausTriangle, aiEdge, ivert0, ivert1)) {
        const NiPoint3& v0 = apMesh->Vertices[ivert0].Location;   // src: reasoned (the edge's first vertex)
        const NiPoint3& v1 = apMesh->Vertices[ivert1].Location;   // src: reasoned (the edge's second vertex)
        if (BSNavmeshMath::DoCircleAndSegmentIntersect(Center, fRadius, v0, v1)) {
            if (!bFacingOnly || BSNavmeshMath::IsPointLeft(v0, v1, Center)) {
                BSFastNavmeshVertHandle vert0(apMesh, ivert0);   // src: reasoned (the edge's first vertex handle)
                BSFastNavmeshVertHandle vert1(apMesh, ivert1);   // src: reasoned (the edge's second vertex handle)
                uint32_t iEnd = (uint32_t)-1;   // src: reasoned (the list that ends at vert0)
                for (uint32_t i = 0; i < rEdgeLists.size && iEnd == (uint32_t)-1; ++i) {
                    BSScrapArray<BSFastNavmeshVertHandle>* pList = rEdgeLists[i];   // src: reasoned
                    if ((*pList)[pList->size - 1] == vert0)
                        iEnd = i;
                }
                uint32_t iStart = (uint32_t)-1;   // src: reasoned (the list that starts at vert1)
                for (uint32_t i = 0; i < rEdgeLists.size && iStart == (uint32_t)-1; ++i) {
                    if ((*rEdgeLists[i])[0] == vert1)
                        iStart = i;
                }
                if (iEnd != (uint32_t)-1) {
                    if (iStart != (uint32_t)-1) {
                        rEdgeLists[iStart]->AppendTo(*rEdgeLists[iEnd]);
                        delete rEdgeLists[iStart];
                        rEdgeLists.RemoveFast(iStart);
                    } else {
                        rEdgeLists[iEnd]->Add(vert1);
                    }
                } else if (iStart != (uint32_t)-1) {
                    rEdgeLists[iStart]->Insert(0, BSFastNavmeshVertHandle(apMesh, ivert0));   // Q14: a fresh handle here (not vert0) gives the game's r12/r13 choice for the two vertex numbers
                } else {
                    BSScrapArray<BSFastNavmeshVertHandle>* pList = new BSScrapArray<BSFastNavmeshVertHandle>(32);   // src: reasoned
                    pList->Add(vert0);
                    pList->Add(vert1);
                    rEdgeLists.Add(pList);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}
}
