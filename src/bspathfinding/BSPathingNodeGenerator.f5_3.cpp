// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include "types/BSPathingNode.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x142558eb0  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// src: PC_PDB_2019 0x142558eb0
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,PathSmootherAddNodeForLargeZDeltaFunctor> (BSPathfinding/BSPathingNodeGenerator.cpp).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// BSTArray (names: PC_PDB_2019 symbols; kit base types from BSTArray.h).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        T* pData = QData();
        if (pData) {
            for (unsigned int i = 0; i < QSize(); ++i)
                pData[i].~T();
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](unsigned int auiIndex) { return QData()[auiIndex]; }

    unsigned int AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != (unsigned int)-1)
            new (&QData()[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// BSScrapArray<T> (name: PC_PDB_2019 symbols).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
};



struct BSFastNavmeshEdgeHandle;

// EDGE_EXTRA_INFO_TYPE (name: PC_PDB_2019 symbols; -1 = no extra info, as GetEdgeType's callers test it; reasoned enumerator name).
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_TYPE_NONE = -1
};

// The navmesh (name and methods: PC_PDB_2019 symbols; arrays at 0x10 and 0x28 from the bytes).
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    int FindExitEdge(unsigned short ausTri, const NiPoint3& arRayStart, const NiPoint3& arRayEnd, NiPoint3& arIntersection);
    bool ComputeTriangleZForLocation(unsigned short ausTri, const NiPoint3& arLocation, float& arfZ) const;
    bool GetEdgeVertices(unsigned short ausTri, int aiEdge, NiPoint3* apVert0, NiPoint3* apVert1);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatchingEdge);

    void GetTriangleCenter(unsigned short ausTri, NiPoint3& arCenter) {
        const BSNavmeshTriangle& tri = Triangles[ausTri];
        arCenter = Vertices[tri.Vertices[0]];
        arCenter += Vertices[tri.Vertices[1]];
        arCenter += Vertices[tri.Vertices[2]];
        arCenter *= 0.333333f;
    }

    unsigned int uiRefCount;                                         // 0x08
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;              // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;    // 0x28
};

// src: PC_PDB_2019 symbols (BSNavmeshMath::LineSegmentToLine2DIntersection)
class BSNavmeshMath {
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment0, const NiPoint3& arSegment1, const NiPoint3& arLine0, const NiPoint3& arLine1, float& arfParameter);
};

// The edge handles (names: PC_PDB_2019; layouts from the bytes; reasoned field names).
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle) { pNavmesh = arHandle.pNavmesh; usTriangle = arHandle.usTriangle; return *this; }
    BSNavmesh* pNavmesh;               // 0x00
    unsigned short usTriangle;         // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;                         // 0x10
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                 // 0x18
};

// src: PC_PDB_2019 (layout)
class FindMatchingEdgeFunctorUseHandles {
public:
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatchingEdge) { return BSNavmesh::GetMatchingEdge(arEdge, arMatchingEdge); }
};

// src: PC_PDB_2019 (layout); operator() compiles to its kept copy 0x142557d20
class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    PathSmootherAddNodeForLargeZDeltaFunctor(BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afMaxDistanceFromNavmesh, bool abCanFloat);

    bool operator()(const BSFastNavmeshEdgeLocation& arLocation, const BSFastNavmeshEdgeHandle& arMatchingEdge, EDGE_EXTRA_INFO_TYPE aeType) {
        BSFastNavmeshEdgeLocation kLocation(arLocation);
        arLocation.pNavmesh->ComputeTriangleZForLocation(arLocation.usTriangle, arLocation.Location, kLocation.Location.z);
        Intersections.Add(kLocation);
        return true;
    }

    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;   // 0x00
    const BSFastNavmeshEdgeLocation& rStart;                 // 0x20
    const BSFastNavmeshEdgeLocation& rEnd;                   // 0x28
    const NiPoint3& rUnitDelta;                              // 0x30
    float fActorRadius;                                      // 0x38
    bool bCanFloat;                                          // 0x3C
    float fMaxDistanceFromNavmesh;                           // 0x40
    BSScrapArray<BSPathingNode>& rOutNodes;                  // 0x48
};

extern const float BSNavmeshRaycast_fEpsilonSC;

// src: PC_PDB_2019 (layout)
class BSNavmeshRaycast {
public:
    template <class FIND_MATCHING_EDGE, class TRAVERSE>
    bool Cast(FIND_MATCHING_EDGE& arFindMatchingEdgeFunctor, TRAVERSE& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);

    const BSFastNavmeshEdgeLocation& rStartLocation;   // 0x00
    const NiPoint3& rGoalLocation;                     // 0x08
};

template <class FIND_MATCHING_EDGE, class TRAVERSE>
bool BSNavmeshRaycast::Cast(FIND_MATCHING_EDGE& arFindMatchingEdgeFunctor, TRAVERSE& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bResult = rStartLocation.pNavmesh != 0;
    if (bResult) {
        NiPoint3 rayStart = rStartLocation.Location;
        NiPoint3 rayEnd = rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = rStartLocation;
        unsigned int uiSteps = 0;
        do {
            hcurrentEdge.iEdge = hcurrentEdge.pNavmesh->FindExitEdge(hcurrentEdge.usTriangle, rayStart, rayEnd, hcurrentEdge.Location);
            if (hcurrentEdge.iEdge == -1)
                break;
            bResult = ++uiSteps < 1000;
            if (!bResult)
                break;
            const EDGE_EXTRA_INFO_TYPE eType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            if (!arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge)) {
                bResult = false;
                break;
            }
            bResult = arTraverseFunctor(hcurrentEdge, hmatchingEdge, eType);
            if (!bResult)
                break;
            if (eType != EDGE_EXTRA_INFO_TYPE_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                bResult = hmatchingEdge.pNavmesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdge, &edgeVert0, &edgeVert1);
                if (!bResult)
                    break;
                float fsegmentParameter = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (fsegmentParameter < 0.0f)
                    fsegmentParameter = 0.0f;
                const NiPoint3 kEdge = edgeVert1 - edgeVert0;
                rayStart = edgeVert0 + kEdge * fsegmentParameter;
                NiPoint3 kCenter;
                hmatchingEdge.pNavmesh->GetTriangleCenter(hmatchingEdge.usTriangle, kCenter);
                rayStart = rayStart + (kCenter - rayStart) * BSNavmeshRaycast_fEpsilonSC;
                const NiPoint3 kToEnd = rayEnd - rayStart;
                if (!(kToEnd.y * kEdge.x - kToEnd.x * kEdge.y > 0.0f))
                    rayEnd = rayStart;
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.iEdge != -1);

        arOutLocation = hcurrentEdge;
        if (bResult) {
            arOutLocation.iEdge = -1;
            float ftriZ = rayEnd.z;
            arOutLocation.pNavmesh->ComputeTriangleZForLocation(arOutLocation.usTriangle, rayEnd, ftriZ);
            arOutLocation.Location.x = rayEnd.x;
            arOutLocation.Location.y = rayEnd.y;
            arOutLocation.Location.z = ftriZ;
        }
    }
    return bResult;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherAddNodeForLargeZDeltaFunctor>(FindMatchingEdgeFunctorUseHandles&, PathSmootherAddNodeForLargeZDeltaFunctor&, BSFastNavmeshEdgeLocation&);
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
