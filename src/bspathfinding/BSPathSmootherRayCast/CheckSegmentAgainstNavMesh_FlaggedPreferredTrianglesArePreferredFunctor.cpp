#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "shared/FindMatchingEdgeFunctorUseHandles.h"

// src: PC_PDB_2019 struct BSIntrusiveRefCounted (uiRefCount at 0); DecRef inline, the body of its kept copy 0x140003ed0
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;   // 0x0
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: the reference policy of BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, Policy>: pPtr)
template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            Policy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            Policy<T>::Release(pObject);
    }

    T* pPtr;
};

struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle
{
    uint16_t Vertices[3];      // 0x00
    uint16_t Triangles[3];     // 0x06
    float fHeight;             // 0x0c
    uint32_t TriangleFlags;    // 0x10
    uint8_t ucTraversalFlags;  // 0x14
};

// src: PC_PDB_2019 (BSNavmesh: vftable, BSIntrusiveRefCounted at 8, Vertices at 0x10, Triangles at 0x28)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther)
        : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    // src: reasoned name (the handle's triangle)
    const BSNavmeshTriangle* GetTriangle() const
    {
        return &static_cast<const BSNavmeshTriangle*>(pNavMesh->Triangles.data)[usTriangle];
    }

    BSNavmesh* pNavMesh;    // 0x00
    uint16_t usTriangle;    // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;   // 0x10
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeLocation, 40 bytes)
struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;   // 0x18
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation, 32 bytes)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation() {}
    // src: reasoned (the triangle and location of an edge location)
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshEdgeLocation& arLocation)
    {
        pNavMesh = arLocation.pNavMesh;
        usTriangle = arLocation.usTriangle;
        Location = arLocation.Location;
        return *this;
    }
    BSFastNavmeshTriLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location) {}

    NiPoint3 Location;   // 0x10
};

// src: PC_PDB_2019 (BSPathingLockData: vftable, BSIntrusiveRefCounted at 8)
class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
};

// src: PC_PDB_2019 (BSPathSmootherRayCastParams, 24 bytes)
struct BSPathSmootherRayCastParams
{
    float fPreferredCostMultiplier;                                                         // 0x00
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;   // 0x08
    unsigned char ucTraversalFlags;                                                         // 0x10
    bool IgnoreLocks;                                                                       // 0x11
};

// src: PC_PDB_2019 (EdgeFilterFunctor: the lock data, traversal flags and lock override of a cast)
class EdgeFilterFunctor
{
public:
    EdgeFilterFunctor(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspLockData,
        unsigned char aucTraversalFlags, bool abIgnoreLocks)
        : spActorLockData(arspLockData), ucTraversalFlags(aucTraversalFlags), IgnoreLocks(abIgnoreLocks)
    {
    }

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;   // 0x00
    unsigned char ucTraversalFlags;                                                         // 0x08
    bool IgnoreLocks;                                                                       // 0x09
};


// src: PC_PDB_2019 (BSNavmeshRaycast: the start and goal of a cast and the start triangle location)
class BSNavmeshRaycast
{
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStartLocation, const NiPoint3& arGoalLocation)
        : rStartLocation(arStartLocation), rGoalLocation(arGoalLocation)
    {
    }

    template <class FIND_FUNCTOR, class TRAVERSE_FUNCTOR>
    bool Cast(FIND_FUNCTOR& arFindFunctor, TRAVERSE_FUNCTOR& arTraverseFunctor, BSFastNavmeshEdgeLocation& arReturnLocation);   // 0x14252b0d0

    const BSFastNavmeshEdgeLocation& rStartLocation;   // 0x00
    const NiPoint3& rGoalLocation;                     // 0x08
    BSFastNavmeshTriLocation StartTriLocation;         // 0x10
};

namespace
{
// src: PC_PDB_2019 (FlaggedPreferredTrianglesArePreferredFunctor, empty)
struct FlaggedPreferredTrianglesArePreferredFunctor
{
};

// src: PC_PDB_2019 (PathSmootherCountPreferredPercentFunctor<DETECTION, BASE>: sums the cast's segment costs, preferred
// triangles weighted by the preferred cost factor)
template <class DETECTION_FUNCTOR, class BASE_FUNCTOR>
class PathSmootherCountPreferredPercentFunctor
{
public:
    PathSmootherCountPreferredPercentFunctor(BASE_FUNCTOR& arBaseFunctor, DETECTION_FUNCTOR& arDetectionFunctor,
        const BSFastNavmeshTriLocation& arStartLocation, float afPreferredCostFactor)
        : rBaseFunctor(arBaseFunctor), rDetectionFunctor(arDetectionFunctor), LastLocation(arStartLocation.Location),
          fPreferredCostFactor(afPreferredCostFactor)
    {
        const BSNavmeshTriangle* pTriangle = arStartLocation.GetTriangle();
        fTotalCost = 0.0f;   // Q14: set after the start triangle is read (an initializer stores it before)
        bCurrentIsPreferred = pTriangle ? (pTriangle->ucTraversalFlags >> 1) & 1 : false;
    }

    // src: reasoned name (adds the cost of the last segment, to the end location)
    void AddFinalSegment(const BSFastNavmeshTriLocation& arEndLocation)
    {
        if (arEndLocation.GetTriangle())
        {
            const float fDistance = (arEndLocation.Location - LastLocation).Length();
            fTotalCost = fTotalCost + (bCurrentIsPreferred ? fPreferredCostFactor : 1.0f) * fDistance;
        }
    }

    BASE_FUNCTOR& rBaseFunctor;              // 0x00
    DETECTION_FUNCTOR& rDetectionFunctor;    // 0x08
    NiPoint3 LastLocation;                   // 0x10
    float fTotalCost;                        // 0x1c
    float fPreferredCostFactor;              // 0x20
    bool bCurrentIsPreferred;                // 0x24
};


// src: PC_PDB_2019 0x14252c900
template <class TRAVERSAL_FUNCTOR>
bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStartLocation, const NiPoint3& arEndLocation,
    BSFastNavmeshEdgeLocation& arReturnLocation, const BSPathSmootherRayCastParams& arParams,
    TRAVERSAL_FUNCTOR& arTraversalFunctor, float& arfRetCost)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arStartLocation, arEndLocation);
    EdgeFilterFunctor edgeFunctor(arParams.spActorLockData, arParams.ucTraversalFlags, arParams.IgnoreLocks);
    rayCast.StartTriLocation = arStartLocation;
    PathSmootherCountPreferredPercentFunctor<TRAVERSAL_FUNCTOR, EdgeFilterFunctor> traverseEdgeFunctor(edgeFunctor,
        arTraversalFunctor, rayCast.StartTriLocation, arParams.fPreferredCostMultiplier);

    const bool bFound = rayCast.Cast(findMatchingEdgeFunctor, traverseEdgeFunctor, arReturnLocation);
    if (bFound)
        traverseEdgeFunctor.AddFinalSegment(BSFastNavmeshTriLocation(arReturnLocation));
    arfRetCost = bFound ? traverseEdgeFunctor.fTotalCost : 0.0f;
    return bFound;
}

template bool CheckSegmentAgainstNavMesh<FlaggedPreferredTrianglesArePreferredFunctor>(const BSFastNavmeshEdgeLocation&,
    const NiPoint3&, BSFastNavmeshEdgeLocation&, const BSPathSmootherRayCastParams&,
    FlaggedPreferredTrianglesArePreferredFunctor&, float&);
}
