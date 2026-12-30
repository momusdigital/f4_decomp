// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include "Setting.h"
#include "shared/BSPathingRequest.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/AStarNode.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/AStarSearchBase.h"
#include "types/BSPathSmootherPOVNode.h"
#include "types/BSPathSmootherPOVLink.h"
#include "types/IPathSmootherRayCast.h"
#include "types/ISmoothingRayValidator.h"
#include "types/IPathingNodeGenerator.h"
#include "types/BSNavmeshEdge.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x1424cd1e0  bspathfinding/BSPathSmootherPOV.cpp:249
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathSmootherPOVSearch_AddPOVsFromTrianglePath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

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

// src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}   // src: reasoned (no stores before GetMatchingEdge fills it)
    // src: reasoned (field by field, as the inlined Add's stores show)
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavMesh;        // 0x0
    unsigned short usTriangle;  // 0x8
};


// src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}   // src: reasoned (no stores before GetMatchingEdge fills it)
    // src: reasoned (field by field, as the inlined Add's stores show)
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int iEdgeIndex;             // 0x10
};


template <class T0, class T1>
struct BSTTuple {   // src: PC_PDB_2019 BSTTuple
    T0 First;
    T1 Second;
};



template <class T, class ALLOC, int SIZE>
class BSTObjectArena : public ALLOC {   // src: PC_PDB_2019 BSTObjectArena
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class NODE, class LINK, int SIZE>
class AStarNodeHeap {   // src: PC_PDB_2019 AStarNodeHeap
public:
    BSTObjectArena<AStarNode<NODE, LINK>, BSTObjectArenaHeapAlloc, SIZE> Arena;
};

template <class KEY, class VALUE, class ENTRY, class ALLOC, int SIZE, bool FREE>
class BSTBTreePolicy : public ALLOC {   // src: PC_PDB_2019 BSTBTreePolicy
public:
    struct Node;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template <class KEY, class VALUE, class POLICY>
struct BSTHashMapTraits {   // src: PC_PDB_2019 BSTHashMapTraits
};

template <class TRAITS>
class BSTHashMapBase;

template <class KEY, class VALUE, class POLICY>
class BSTHashMapBase<BSTHashMapTraits<KEY, VALUE, POLICY> > : public BSTHashMapTraits<KEY, VALUE, POLICY>, public POLICY {
};

template <class KEY, class VALUE, class ENTRY, class ALLOC, int SIZE, bool FREE>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<KEY, VALUE, BSTBTreePolicy<KEY, VALUE, ENTRY, ALLOC, SIZE, FREE> > > {
};

template <class NODE, class LINK>
class AStarQueue {   // src: PC_PDB_2019 AStarQueue
public:
    float fMaxFitness;
    AStarNode<NODE, LINK>* Buckets[20];
};


template <int SIZE>
class BSTSmallArrayHeapAllocator {   // src: PC_PDB_2019 BSTSmallArrayHeapAllocator<96> (size 104)
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[SIZE + 8];   // the PDB's own field (unnamed type), as the shared BSTSmallArrayHeapAllocator_N.h headers write it
};

// src: PC_PDB_2019 PathEdgeVert
struct PathEdgeVert {
    // src: reasoned (fills both fields, as the inlined Add shows; PathEdgeVert has 2 methods in the PDB)
    PathEdgeVert(const BSFastNavmeshVertHandle& aVert, const BSFastNavmeshEdgeHandle& aEdge) : Vert(aVert), Edge(aEdge) {}

    BSFastNavmeshVertHandle Vert;   // 0x0
    BSFastNavmeshEdgeHandle Edge;   // 0x10
};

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
    // src: PC_PDB_2019 ??$Add@UBSFastNavmeshVertHandle@@UBSFastNavmeshEdgeHandle@@@?$BSTArray@UPathEdgeVert@@VBSScrapArrayAllocator@@@@ (map); body from its disassembly
    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2) {   // parameter names src: reasoned
        uint32_t index;   // src: reasoned
        {   // Q14: the functor's scope ends right after the call, as the vtable reset store shows
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
        }
        if (index != (uint32_t)-1) {
            T* item = static_cast<T*>(Allocator::QBuffer()) + index;
            new (item) T(aArg1, aArg2);
        }
        return index;
    }
    // src: reasoned (indexed read of the buffer)
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 BSScrapArray<T> (map)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 bscore/bstsmallarray.h:144 (BSTSmallArray<T, N> : BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >)
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
};


template <class NODE, class LINK, int CONNECTED>
class AStarSearch : public AStarSearchBase {   // src: PC_PDB_2019 AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>
public:
    struct MapEntry : public BSTTuple<unsigned __int64, AStarNode<NODE, LINK>*> {
    };
    virtual ~AStarSearch();   // src: PC_PDB_2019 (the class has a vtable pointer)

    AStarNodeHeap<NODE, LINK, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<NODE, LINK>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, false> AStarNodeMap;
    AStarQueue<NODE, LINK> SearchQueue;
    AStarNode<NODE, LINK>* pBestNodeSoFar;
    AStarNode<NODE, LINK>* pLastSearchedNode;
    AStarNode<NODE, LINK>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<NODE, LINK>*, CONNECTED> ConnectedNodes;
    bool bIsRunningInTasklet;
};

// src: PC_PDB_2019 BSNavmesh (methods from the map)
class BSNavmesh {
public:
    BSNavmeshEdge GetEdge(unsigned short ausTriangle, int aiEdge);   // src: PC_PDB_2019 (map 0x1424aed10); parameter names src: reasoned
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatchingEdge);   // src: PC_PDB_2019 (map 0x1424af450); parameter names src: reasoned
};

// src: PC_PDB_2019 BSPathSmootherPOVSearch (fields used; offsets from the PDB)
class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
private:
    void AddPOVsFromTrianglePath();
    void AddPOVForVert(const BSScrapArray<PathEdgeVert>& arVerts, uint32_t auiIndex, bool abLeft);   // src: PC_PDB_2019 (map 0x1424cd7d0); parameter names src: reasoned

    BSPathingRequest& rRequest;                                     // 0x1b0
    BSFastNavmeshTriLocation StartTriLocation;                      // 0x1b8
    BSFastNavmeshTriLocation GoalTriLocation;                       // 0x1d8
    IPathSmootherRayCast& rPreferredRayCast;                        // 0x1f8
    ISmoothingRayValidator& rRayValidator;                          // 0x200
    IPathingNodeGenerator& rNodeGenerator;                          // 0x208
    const BSScrapArray<BSFastNavmeshTriLocation>& rTriangles;       // 0x210
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rEdges;            // 0x218
};

// src: PC_PDB_2019 0x1424cd1e0
void BSPathSmootherPOVSearch::AddPOVsFromTrianglePath()
{
    BSScrapArray<PathEdgeVert> LeftVerts(rEdges.size);    // src: PC_PDB_2019 local LeftVerts
    BSScrapArray<PathEdgeVert> RightVerts(rEdges.size);   // src: PC_PDB_2019 local RightVerts
    for (uint32_t i = 0; i < rEdges.size; ++i) {
        BSFastNavmeshEdgeHandle edgeHandle = rEdges[i];   // src: reasoned (the edge's handle, kept across the call as the disassembly does)
        BSNavmeshEdge edge = rEdges[i].pNavMesh->GetEdge(edgeHandle.usTriangle, edgeHandle.iEdgeIndex);   // src: PC_PDB_2019 local edge; Q14: navmesh read from the array, indices from the copy, as the load order shows
        BSFastNavmeshVertHandle vert0(rEdges[i].pNavMesh, edge.Vertices[0]);   // src: reasoned (the edge's first vertex)
        BSFastNavmeshVertHandle vert1(rEdges[i].pNavMesh, edge.Vertices[1]);   // src: reasoned (the edge's second vertex)
        if (i == 0) {
            RightVerts.Add(vert0, edgeHandle);
            LeftVerts.Add(vert1, edgeHandle);
        } else {
            if (vert0 == LeftVerts[LeftVerts.size - 1].Vert) {   // Q14: new vertex on the left of each compare, as the compare operand order shows
                RightVerts.Add(vert1, edgeHandle);
            } else if (vert0 == RightVerts[RightVerts.size - 1].Vert) {
                LeftVerts.Add(vert1, edgeHandle);
            } else if (vert1 == LeftVerts[LeftVerts.size - 1].Vert) {
                RightVerts.Add(vert0, edgeHandle);
            } else if (vert1 == RightVerts[RightVerts.size - 1].Vert) {
                LeftVerts.Add(vert0, edgeHandle);
            } else {
                BSFastNavmeshEdgeHandle newEdgeHandle;   // src: PC_PDB_2019 local newEdgeHandle
                if (BSNavmesh::GetMatchingEdge(rEdges[i - 1], newEdgeHandle)) {
                    BSNavmeshEdge newEdge = newEdgeHandle.pNavMesh->GetEdge(newEdgeHandle.usTriangle, newEdgeHandle.iEdgeIndex);   // src: PC_PDB_2019 local newEdge
                    BSFastNavmeshVertHandle newVert0(rEdges[i].pNavMesh, newEdge.Vertices[0]);   // src: reasoned (the matching edge's first vertex)
                    BSFastNavmeshVertHandle newVert1(rEdges[i].pNavMesh, newEdge.Vertices[1]);   // src: reasoned (the matching edge's second vertex)
                    if (vert0 == newVert0) {
                        RightVerts.Add(vert1, newEdgeHandle);
                    } else if (vert0 == newVert1) {
                        LeftVerts.Add(vert1, newEdgeHandle);
                    } else if (vert1 == newVert0) {
                        RightVerts.Add(vert0, newEdgeHandle);
                    } else if (vert1 == newVert1) {
                        LeftVerts.Add(vert0, newEdgeHandle);
                    }
                }
            }
        }
    }
    for (uint32_t i = 0; i < LeftVerts.size; ++i)
        AddPOVForVert(LeftVerts, i, true);
    for (uint32_t i = 0; i < RightVerts.size; ++i)
        AddPOVForVert(RightVerts, i, false);
}
}   // namespace ns_BSPathSmootherPOVSearch_AddPOVsFromTrianglePath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142c021e0
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
