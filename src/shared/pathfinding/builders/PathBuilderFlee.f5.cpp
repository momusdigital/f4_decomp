// Functions of shared/pathfinding/builders/PathBuilderFlee in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/AStarNode.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSNavmeshEdgeLocation.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSPathingDoor.h"

// @f4 0x14079a350  shared/pathfinding/builders/PathBuilderFlee.cpp:48
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlee_BuildFleePath {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14079a350 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method and enumeration names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

class BSNavmesh;
class BSPathingLockData;
class MovementMessage;
class BSPathingRequest;
struct BSFastNavmeshTriLocation;

// src: PDB 1.10.155 (struct, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the dereference and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor,
// operator[], AddUninitialized, Add, Clear with its parameter, InitialReserve with its parameter and the
// member template Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class TItem, class TInfo>
    unsigned int Add(TItem aItem, TInfo aInfo);

    bool InitialReserve(unsigned int auiCount)
    {
        size = 0;
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template over the heap array's base and allocator; the default constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the small array's allocator; the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct, members)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;        // 00
    unsigned short usTriangle;  // 08
    uint8_t unknown00a[6];
};

// src: PDB 1.10.155 (struct over its base, member)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // 10
};








// BSNavmesh::QNavmeshInfo (no map name): read in a plain comment only
// src: PDB 1.10.155 (class over its base; the size, 0x208)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSNavmeshInfo* QNavmeshInfo() const;

    uint8_t unknown00c[4];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;    // 10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 28
    uint8_t unknown040[0x208 - 0x40];
};

// src: PDB 1.10.155 (class, the virtual function and its parameter)
struct IPathSmootherRayCast
{
    virtual ~IPathSmootherRayCast();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd,
                                            BSFastNavmeshEdgeLocation& arRetLocation, float& afRetDistance) = 0;
};

// src: PDB 1.10.155 (struct, members)
struct BSPathSmootherRayCastParams
{
    float fPreferredCostMultiplier;  // 00
    uint8_t unknown004[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;  // 08
    unsigned char ucTraversalFlags;  // 10
    bool IgnoreLocks;                // 11
    uint8_t unknown012[6];
};

// src: PDB 1.10.155 (struct over its base, the constructor with its parameters, the destructor and the
// virtual function; the size, 0x58)
struct PathSmootherRayCastUseTrianglePath : public IPathSmootherRayCast
{
    PathSmootherRayCastUseTrianglePath(const BSScrapArray<BSFastNavmeshTriLocation>& arTrianglePath,
                                       const BSPathSmootherRayCastParams& arParams);
    virtual ~PathSmootherRayCastUseTrianglePath();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd,
                                            BSFastNavmeshEdgeLocation& arRetLocation, float& afRetDistance);

    const BSScrapArray<BSFastNavmeshTriLocation>& rTrianglePath;  // 08
    uint8_t unknown010[0x30];
    BSPathSmootherRayCastParams Params;  // 40
};

// src: PDB 1.10.155 (class, the virtual function and its parameter)
struct FindTriangleForLocationFilter
{
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short ausTriangle,
                            const NiPoint3& arTriLocation) = 0;
};

// src: PDB 1.10.155 (struct over its base, the constructor with its parameters, members)
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short ausTriangle,
                            const NiPoint3& arTriLocation);

    float fMaxDistAbove;  // 08
    float fMaxDistBelow;  // 0c
};

// src: PDB 1.10.155 (struct over its base, the constructor with its parameters, member; the size, 0x18)
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ
{
    FindTriangleForLocationTraversableFilter(const unsigned char aucTraversalFlags, float afMaxDistAbove,
                                             float afMaxDistBelow);

    unsigned char ucTraversalFlags;  // 10
    uint8_t unknown011[7];
};

// src: PDB 1.10.155 (struct, the constructor and the destructor; the size, 0x1)
struct ExpiredNavmeshesAutoReadLock
{
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();

    uint8_t unknown000[1];
};

// src: PDB 1.10.155 (class, the constructors with their parameters, the destructor, the methods with their
// parameters and members; the size, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo);
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();

    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspRetNavMesh,
                               unsigned short& ausRetTriangle) const;

    NiPoint3 Location;  // 00
    const BSNavmeshInfo* pNavMesh;  // 10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;  // 18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;  // 20
    unsigned short usTriangle;    // 28
    unsigned char uiFlags;        // 2a
    unsigned char uiClientData;   // 2b
    uint8_t unknown02c[4];
};

// src: PDB 1.10.155 (class, its nested enumeration and members; the size, 0x38)
class BSPathingStart
{
public:
    enum START_TANGENT_TYPE
    {
        START_TANGENT_NONE = 0,
        START_TANGENT_SET = 1,
        START_TANGENT_KEEP = 2,
        START_TANGENT_MASK = 3
    };

    BSPathingLocation Location;  // 00
    float Tangent;               // 30
    uint8_t unknown034[4];
};

// src: PDB 1.10.155 (class, members; the size, 0x50)
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;               // 00
    float fTargetAngleTolerance;        // 0c
    BSPathingLocation Location;         // 10
    float fZDelta;                      // 40
    float fGoalRadius;                  // 44
    float fNormalizedSpeedAtGoal;       // 48
    uint8_t unknown04c[4];
};

// src: PDB 1.10.155 (class over its base, the virtual destructor and members; the size, 0x10)
class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();

    uint8_t unknown00c[4];
};


// src: PDB 1.10.155 (class over its base with its virtual destructor, its members at their offsets and
// GetSmoothingParameters with its parameter; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void GetSmoothingParameters(BSPathSmootherRayCastParams& arParams) const;

    uint8_t unknown00c[4];
    BSPathingStart Start;                    // 10
    BSPathingGoal Goal;                      // 48
    uint8_t unknown098[0x18];
    uint8_t unknown0b0[0x10];
    BSPathingActorAttributes ActorAttributes;  // c0
    uint8_t unknown0e0[0x140 - 0xe0];
};

// src: PDB 1.10.155 (class over its base; the size, 0x148)
class PathingRequestFlee : public BSPathingRequest
{
public:
    float fMinFleeDistance;  // 140
};

// src: PDB 1.10.155 (class, members; the size, 0x38)
class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;  // 00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;  // 30
};

// src: PDB 1.10.155 (class, members; the size, 0x48)
class BSPathingNode
{
public:
    BSPathingLocation Location;  // 00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;  // 30
    NiPoint3 Tangent;  // 38
};

// src: PDB 1.10.155 (class over its base, members, SetLoadedVirtualNodeIndices with its parameters and
// GetNode with its parameter; the size, 0xb0)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirstLoadedVirtualNodeIndex, int aiLastLoadedVirtualNodeIndex);
    unsigned int AddVirtualPathingNode(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo)
    {
        return VirtualPathingNodes.Add(arLocation, apNavMeshInfo);
    }

    uint8_t unknown004[4];
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;  // 08
    int iFirstLoadedVirtualNodeIndex;   // 88
    int iLastLoadedVirtualNodeIndex;    // 8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;  // 90
    float fGoalRadius;                  // a8
    bool bIncompletePath;               // ac
    bool bRequestGoalUnused;            // ad
    uint8_t unknown0ae[2];
};

// src: PDB 1.10.155 (class, the constructor, the destructor, BuildNodePath with its parameters and its
// virtual functions; the size, 0x1b0)
class NavMeshSearchFlee
{
public:
    NavMeshSearchFlee();
    virtual ~NavMeshSearchFlee();

    bool BuildNodePath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                       const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                       BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks);

    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                                    BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, 3>& arConnections);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode);

    uint8_t unknown008[0x168 - 0x8];
    BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;  // 168
    BSFastNavmeshTriLocation StartNode;   // 170
    NiPoint3 AvoidNodeCenter;             // 190
    float fDistanceUpperBound;            // 19c
    bool bFavorGoingTowardsGoal;          // 1a0
    uint8_t unknown1a1[3];
    NiPoint3 GoalLocation;  // 1a4
};

// src: PDB 1.10.155 (class, FindClosestOpenEdge, ComputeInitialTangentForActor and PiecewiseSmoothPath with
// their parameters)
class BSPathing
{
public:
    bool FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, const unsigned char aucActorTraversalFlags,
                             BSNavmeshEdgeLocation& arRetEdge);
    NiPoint3 ComputeInitialTangentForActor(float afHeading, const BSPathingLocation& arLocation,
                                           const BSPathingLocation& arNextLocation, float afRadius);
    bool PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution, IPathSmootherRayCast& arSmoother,
                             const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                             const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const;
};

// .rdata floats with no name in the shared map, read through their placeholders
extern float real_42800000;
extern float real_3eaaaa9f;

// The BSPathing singleton instance pointer (the shared map has no name for the read): BSTSingletonExplicit's
// instance pointer, read here where the code asks the singleton for its services.
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

namespace PathBuilderFlee
{
// src: PC_PDB_2019 0x14079aa80 (BuildFleePathNoNavMesh with its parameters)
bool BuildFleePathNoNavMesh(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

// src: PC_PDB_2019 0x14079a350
bool BuildFleePath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                   const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    FindTriangleForLocationTraversableFilter filter(aspRequest->ActorAttributes.ucTraversalFlags, 0.0f, real_42800000);
    if (!aspRequest->Start.Location.ResolveToClosestNavmeshAndTriangle(filter))
        return BuildFleePathNoNavMesh(aspRequest, aspSolution);

    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMesh;
    unsigned short stri = 0xffff;
    if (!aspRequest->Start.Location.GetNavMeshAndTriangle(spNavMesh, stri))
        return BuildFleePathNoNavMesh(aspRequest, aspSolution);

    if (!((aspRequest->Goal.Location.uiFlags & 2) > 0))
    {
        if (!aspRequest->Goal.Location.ResolveNavMeshInfo(filter))
            return BuildFleePathNoNavMesh(aspRequest, aspSolution);

        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMeshDest;
        unsigned short striUnused = 0xffff;
        if (!aspRequest->Goal.Location.GetNavMeshAndTriangle(spNavMeshDest, striUnused))
            return BuildFleePathNoNavMesh(aspRequest, aspSolution);
    }

    ExpiredNavmeshesAutoReadLock lockNavmeshes;
    BSFastNavmeshTriLocation startNode;
    startNode.pNavMesh = spNavMesh.pPtr;
    startNode.usTriangle = stri;
    NiPoint3 startLocation;
    startLocation = aspRequest->Start.Location.Location;
    NavMeshSearchFlee fleeSearch;
    BSScrapArray<BSFastNavmeshTriLocation> nodes;
    nodes.InitialReserve(32);
    BSScrapArray<BSFastNavmeshEdgeHandle> links;
    links.InitialReserve(32);

    if (!fleeSearch.BuildNodePath(aspRequest, startNode, nodes, links))
        return false;

    BSFastNavmeshTriLocation endNode;
    const BSFastNavmeshTriLocation& rLastNode = nodes[nodes.size - 1];  // Q14: the last built node, kept for the bytes (the PDB lists no such local)
    endNode.pNavMesh = rLastNode.pNavMesh;
    endNode.usTriangle = rLastNode.usTriangle;
    const BSNavmeshTriangle& triangle = endNode.pNavMesh->Triangles[endNode.usTriangle];  // Q14: the end triangle, kept for the bytes (the PDB lists no such local)
    NiPoint3 endLocation;
    endLocation = endNode.pNavMesh->Vertices[triangle.Vertices[0]].Location;
    endLocation += endNode.pNavMesh->Vertices[triangle.Vertices[1]].Location;
    endLocation += endNode.pNavMesh->Vertices[triangle.Vertices[2]].Location;
    endLocation *= real_3eaaaa9f;

    BSPathingLocation goalLoc(endLocation, endNode.pNavMesh->QNavmeshInfo());
    BSNavmeshEdgeLocation edgeLoc;
    if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindClosestOpenEdge(goalLoc, aspRequest->ActorAttributes.fRadius,
                                           aspRequest->ActorAttributes.ucTraversalFlags, edgeLoc))
    {
        NiPoint3 delta = endLocation - edgeLoc.Location;
        if (delta.UnitizeGetLength() < aspRequest->ActorAttributes.fRadius)
            endLocation = edgeLoc.Location + delta * aspRequest->ActorAttributes.fRadius;
    }

    aspSolution->AddVirtualPathingNode(startLocation, startNode.pNavMesh->QNavmeshInfo());
    aspSolution->AddVirtualPathingNode(endLocation, endNode.pNavMesh->QNavmeshInfo());
    aspSolution->SetLoadedVirtualNodeIndices(0, 1);

    BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
    BSPathSmootherRayCastParams smoothingParams;
    aspRequest->GetSmoothingParameters(smoothingParams);
    PathSmootherRayCastUseTrianglePath useTrianglePathFunctor(nodes, smoothingParams);
    bool bSmoothResult = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->PiecewiseSmoothPath(*aspRequest.pPtr, *aspSolution.pPtr, useTrianglePathFunctor,
                                            startLocation, endLocation, nodes, links);  // Q14: the smoothing result, kept for the bytes (the PDB lists no such local)
    if (bSmoothResult &&
        (aspRequest->Start.Location.uiClientData & BSPathingStart::START_TANGENT_MASK) ==
            BSPathingStart::START_TANGENT_SET &&
        aspSolution->CurrentPathingNodes.size > 2)
    {
        // Q14: the first two solution nodes as named pointers with their null tests (the PDB lists no such locals)
        BSPathingNode* pFirstNode = &aspSolution->CurrentPathingNodes[0];
        BSPathingNode* pNextNode = &aspSolution->CurrentPathingNodes[1];
        if (pFirstNode && pNextNode)
        {
            BSPathingLocation startLoc(pFirstNode->Location);
            BSPathingLocation nextLoc(pNextNode->Location);
            NiPoint3 tangent = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ComputeInitialTangentForActor(aspRequest->Start.Tangent, startLoc,
                                                                             nextLoc,
                                                                             aspRequest->ActorAttributes.fRadius);
            pFirstNode->Tangent = tangent;
        }
        return bSmoothResult;
    }
    // Q14: the tangent path returns on its own and the incomplete-path store is a separate test of the result:
    // an if/else with two returns re-materialises the false result, one shared return moves it to another register
    if (!bSmoothResult)
    {
        aspSolution->bIncompletePath = aspSolution->CurrentPathingNodes.size >= 2;
    }
    return bSmoothResult;
}
}
}   // namespace ns_PathBuilderFlee_BuildFleePath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
