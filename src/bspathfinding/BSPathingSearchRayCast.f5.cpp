// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <math.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "shared/IPathFollowerAction.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPrecisionTimer.h"
#include "types/BSPathingNode.h"
#include "types/MovementMessage.h"

// @f4 0x142555720  bspathfinding/BSPathingSearchRayCast.cpp:68
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingSearchRayCast_BuildPath {
// src: PC_PDB_2019 0x142555720
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern float fFloatMaxStepMultC, fFloatMaxDropMultC;
enum RAYCAST_REQUEST_TYPE { FromGoal, ToGoal, Direct };
enum RAYCASTPATH_RESULT { Pending, Success, Failure };

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    BSPathingActorAttributes ActorAttributes;
    uint64_t unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
};
template<> class BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> {
public:
    BSPathingRequest* pPtr;
    BSTSmartPointer& operator=(const BSTSmartPointer& ptr) {
        BSPathingRequest* next = ptr.pPtr;
        BSPathingRequest* old = pPtr;
        if (next != old) {
            if (next) _InterlockedIncrement(reinterpret_cast<long*>(&next->uiRefCount));
            pPtr = next;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))) delete old;
        }
        return *this;
    }
};
typedef BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> RequestPtr;
struct BSNavmeshVertex { NiPoint3 Location; };
struct BSNavmeshTriangle {
    unsigned short Vertices[3],Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> Triangles;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200;
    NiPoint3 Center(unsigned short index) const {
        const BSNavmeshTriangle& t = static_cast<const BSNavmeshTriangle*>(Triangles.data)[index];
        const BSNavmeshVertex* v = static_cast<const BSNavmeshVertex*>(Vertices.data);
        NiPoint3 result = v[t.Vertices[0]].Location;
        result += v[t.Vertices[1]].Location;
        result += v[t.Vertices[2]].Location;
        return result * 0.333333f;
    }
};
template<> class BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> {
public:
    BSNavmesh* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        BSNavmesh* p = pPtr;
        if (p && !_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount))) delete p;
    }
};
typedef BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> MeshPtr;
class BSNavmeshInfo {
public:
    bool GetNavMesh(MeshPtr&) const;
};
struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
    BSNavmeshTriHandle() {}
    BSNavmeshTriHandle(const BSNavmeshTriHandle& other) : pNavMeshInfo(other.pNavMeshInfo), usTriangle(other.usTriangle) {}
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    unsigned int iEdgeIndex;
    BSNavmeshEdgeHandle() {}
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& other) : BSNavmeshTriHandle(other) {}
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    NiPoint3 Location;
};
typedef BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator> EdgeArray;
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fMaxDistAbove, fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(unsigned char,float,float);
    unsigned char ucTraversalFlags;
};

BSPathingLocation* BSPathingLocation_ctor_ushort(BSPathingLocation*,const NiPoint3&,const BSNavmeshInfo*,unsigned short);
BSPathingLocation* BSPathingLocation_ctor_NiPoint3(BSPathingLocation*,const NiPoint3&,const BSPathingLocation&);
void BSPathingLocation_dtor(BSPathingLocation*);
BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation*,const BSPathingLocation&);
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation*,FindTriangleForLocationFilter&);
// Q14: stand-in that gives the flag-only BSPathingLocation its out-of-line constructors and destructor (the header
// declares no methods), so a local and the conditional temporary are built and destroyed as the engine's class does
struct LocalLocation : BSPathingLocation {
    LocalLocation(const NiPoint3& p,const BSNavmeshInfo* info,unsigned short tri) { BSPathingLocation_ctor_ushort(this,p,info,tri); }
    LocalLocation() {}
    const BSPathingLocation& init(const NiPoint3& p,const BSPathingLocation& hint) { return *BSPathingLocation_ctor_NiPoint3(this,p,hint); }
    ~LocalLocation() { BSPathingLocation_dtor(this); }
};
class BSPathingNode {
public:
    ~BSPathingNode();
    BSPathingLocation Location;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};
typedef BSTArray<BSPathingNode,BSTArrayHeapAllocator> PathNodes;
namespace BSTArrayInternal { void SwapElements(void*,void*,void*,unsigned); }
class BSTSmallArrayHeapAllocatorCore {
public:
    struct Header {
        unsigned uiAllocSize:31;
        unsigned uiUsingInternalBuffer:1;
        Header() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    } Hdr;
    union { void* pExternal; unsigned char InternalA[576]; } Buffer;
    void Deallocate();
    void* QBuffer() { return Hdr.uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
};
template<> class BSTSmallArrayHeapAllocator<576> : public BSTSmallArrayHeapAllocatorCore {};
template<class T,int N> class BSTSmallArray;
template<> class BSTSmallArray<BSPathingNode,8> : public BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> > {
public:
    BSPathingNode& operator[](unsigned i) { return static_cast<BSPathingNode*>(QBuffer())[i]; }
    // Q14: the array destructor releases through a plain inline member
    ~BSTSmallArray() { Release(); }
    void Release() {
        if (QBuffer()) {
            BSPathingNode* p = static_cast<BSPathingNode*>(QBuffer());
            const unsigned count = size;
            for (unsigned i=0; i<count; i++) p[i].~BSPathingNode();
            Deallocate();
            size=0;
        }
    }
    // Q14: the reversal swaps through a separate plain inline member
    void Reverse() {
        if (size > 1) ReverseItems();
    }
    void ReverseItems() {
        unsigned char temp[sizeof(BSPathingNode)];
        for (unsigned i=0, j=size-1; i<j; ++i,--j)
            BSTArrayInternal::SwapElements(&(*this)[i],&(*this)[j],temp,sizeof(BSPathingNode));
    }
};
typedef BSTSmallArray<BSPathingNode,8> NodeArray;
bool BSTArray_CopyTo_BSPathingNode_576(const NodeArray*,PathNodes&);
class BSPrecisionTimer {
public:
    __int64 iStartTime,iTargetTime;
    static __int64 GetTimer();
    bool Check() const { return iTargetTime && GetTimer()-iStartTime>iTargetTime; }
};
struct BSRayCastPathRequest {
    RAYCAST_REQUEST_TYPE eType;
    RequestPtr spInitialPathRequest;
    BSPathingLocation StartLocation, GoalLocation;
    EdgeArray Edges;
    const BSNavmeshEdgeLocation& first() const { return *static_cast<const BSNavmeshEdgeLocation*>(Edges.data); }
    static void ClearEdges(EdgeArray& Edges, bool bDealloc = true) {
        if (Edges.QBuffer()) {
            if (bDealloc) Edges.Deallocate();
            Edges.size = 0;
        }
    }
    static void RemoveFirst(EdgeArray& Edges) {
        unsigned count = Edges.size;
        if (count == 1) {
            if (Edges.data != nullptr) Edges.size = 0;
        } else {
            Edges.MoveItems(Edges.data,0,1,count-1,sizeof(BSNavmeshEdgeLocation));
            --Edges.size;
        }
    }
};
struct BSRayCastPath {
    RAYCAST_REQUEST_TYPE eType;
    RAYCASTPATH_RESULT eResult;
    PathNodes Nodes;
};
class BSPathingSearchRayCast {
public:
    virtual ~BSPathingSearchRayCast();
    BSPathingLocation StartLocation, GoalLocation;
    RequestPtr spRequest;
    RAYCAST_REQUEST_TYPE eType;
    NiPoint3 BoundsMin,BoundsMax;
    float fActorRadius;
    int iStackSize;
    class bhkWorld* pHavokWorld;
    class bhkPickData* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop,fMaxStep,fMaxJump;
    bool RayCastRecurse(const BSPathingLocation&,const NiPoint3&,NodeArray&);
    void ComputeBounds(const EdgeArray&);
    bool InitRayCasts();
    void CleanUpRayCasts();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest&,BSRayCastPath&);
};
static_assert(sizeof(BSPathingSearchRayCast)==200 && sizeof(BSPathingRequest)==320 && sizeof(BSNavmesh)==520,"search");
static_assert(sizeof(BSRayCastPathRequest)==136 && sizeof(BSRayCastPath)==32 && sizeof(BSNavmeshEdgeLocation)==40,"request");
static_assert(sizeof(NodeArray)==592 && sizeof(BSPathingNode)==72 && sizeof(FindTriangleForLocationTraversableFilter)==24,"nodes");

// src: PC_PDB_2019 0x142555720
RAYCASTPATH_RESULT BSPathingSearchRayCast::BuildPath(BSRayCastPathRequest& aRequest,BSRayCastPath& aRetPath)
{
    eType = aRequest.eType;
    spRequest = aRequest.spInitialPathRequest;
    const float minimumRadius = 32.0f;
    aRetPath.eType = eType;
    fActorRadius = spRequest.pPtr->ActorAttributes.fRadius > minimumRadius ? spRequest.pPtr->ActorAttributes.fRadius : minimumRadius;
    fMaxJump = (spRequest.pPtr->ActorAttributes.ucTraversalFlags & 32) ? 80.0f : 0.0f;
    fMaxStep = (spRequest.pPtr->ActorAttributes.ucTraversalFlags & 8) ? fFloatMaxStepMultC * spRequest.pPtr->ActorAttributes.fFloatHeight : fMaxStep;
    fMaxDrop = (spRequest.pPtr->ActorAttributes.ucTraversalFlags & 8) ? fFloatMaxDropMultC * spRequest.pPtr->ActorAttributes.fFloatHeight : fMaxDrop;

    switch (aRequest.eType) {
    case FromGoal:
        BSPathingLocation_operator_assign(&GoalLocation,aRequest.GoalLocation);
        ComputeBounds(aRequest.Edges);
        break;
    case ToGoal:
        BSPathingLocation_operator_assign(&GoalLocation,aRequest.GoalLocation);
        ComputeBounds(aRequest.Edges);
        break;
    case Direct:
    {
        BSPathingLocation_operator_assign(&GoalLocation,aRequest.GoalLocation);
        BSPathingLocation_operator_assign(&StartLocation,aRequest.StartLocation);
        const NiPoint3& start = StartLocation.Location;
        const NiPoint3& goal = GoalLocation.Location;
        float dx = fabsf(goal.x - start.x);
        float dy = fabsf(goal.y - start.y);
        float maxXY = (dx > dy) ? dx : dy;
        float gz = goal.z;
        float sz = start.z;
        float zMin = (sz < gz) ? sz : gz;
        float zMax = (sz > gz) ? sz : gz;
        // Q14: 3D center with Z midpoint (dead-stored after BoundsMin.z/BoundsMax.z overrides) matches the XMM register/schedule order in the direct bounds block
        NiPoint3 c((start.x + goal.x) * 0.5f, (start.y + goal.y) * 0.5f, (zMin + zMax) * 0.5f);
        NiPoint3 h(maxXY * 0.5f, maxXY * 0.5f, 0.0f);
        BoundsMin = c - h;
        BoundsMax = c + h;
        BoundsMin.z = zMin;
        BoundsMax.z = zMax;
        if (!InitRayCasts()) {
            aRetPath.eResult = Failure;
            return Failure;
        } else {
          NodeArray pathNodeArray;
          if (RayCastRecurse(aRequest.StartLocation, aRequest.GoalLocation.Location, pathNodeArray)) {
              BSTArray_CopyTo_BSPathingNode_576(&pathNodeArray,aRetPath.Nodes);
              aRetPath.eResult = Success;
          } else {
              aRetPath.eResult = Failure;
          }
          CleanUpRayCasts();
          return aRetPath.eResult;
        }
    }
    }
    if (aRequest.Edges.size && InitRayCasts()) {
        FindTriangleForLocationTraversableFilter filter(aRequest.spInitialPathRequest.pPtr->ActorAttributes.ucTraversalFlags,0.0f,64.0f);
        while (aRequest.Edges.size) {
            if (UpdateTimer.Check()) break;
            NodeArray pathNodeArray;
            if (eType == FromGoal
                    ? RayCastRecurse(GoalLocation,aRequest.first().Location,pathNodeArray)
                    : RayCastRecurse(LocalLocation().init(aRequest.first().Location,GoalLocation),GoalLocation.Location,pathNodeArray)) {
                BSNavmeshEdgeLocation edge = aRequest.first();
                MeshPtr spmesh;
                if (edge.pNavMeshInfo->GetNavMesh(spmesh) && edge.usTriangle < spmesh.pPtr->Triangles.size) {
                    if (eType != FromGoal) pathNodeArray.Reverse();
                    BSTArray_CopyTo_BSPathingNode_576(&pathNodeArray,aRetPath.Nodes);
                    NiPoint3 pointOnEdge = edge.Location;
                    NiPoint3 center = spmesh.pPtr->Center(edge.usTriangle);
                    pointOnEdge = pointOnEdge + (center - pointOnEdge) * 0.1f;
                    LocalLocation startLoc(pointOnEdge,edge.pNavMeshInfo,edge.usTriangle);
                    BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&startLoc,filter);
                    BSPathingLocation_operator_assign(&static_cast<BSPathingNode*>(aRetPath.Nodes.data)[aRetPath.Nodes.size-1].Location,startLoc);
                    aRetPath.eResult = Success;
                    break;
                } else {
                    BSRayCastPathRequest::ClearEdges(aRequest.Edges, true);
                    aRetPath.eResult = Failure;
                }
                break;
            }
            BSRayCastPathRequest::RemoveFirst(aRequest.Edges);
            if (aRequest.Edges.size == 0) {
                aRetPath.eResult = Failure;
                break;
            }
            aRetPath.eResult = Pending;
        }
        CleanUpRayCasts();
    } else aRetPath.eResult = Failure;
    return aRetPath.eResult;
}
}   // namespace ns_BSPathingSearchRayCast_BuildPath
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1425560c0  bspathfinding/BSPathingSearchRayCast.cpp:256
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingSearchRayCast_RayCastRecurse {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8. Pathing and jump message layouts.
extern const float fJumpMoveDistanceC, fJumpStartDistanceC;
template<class T, int N> class BSTSmallArray;
typedef BSTSmallArray<BSPathingNode,8> NodeArray;
class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    MovementMessageJump(float afJumpHeight);
    float fJumpHeight;
    bool ClampJumpDistance;
};
template<> class BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> {
public:
    MovementMessage* pPtr;
    explicit BSTSmartPointer(MovementMessage* msg) : pPtr(msg) {
        if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
};
typedef BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> ActionPtr;
template<> class BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> {
public:
    BSPathingRequest* pPtr;
};

// The layout-only location header lacks the two constructors.
// Add consumes indirect by-value parameters and releases their references.
BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation&);
BSPathingLocation* BSPathingLocation_ctor_NiPoint3(BSPathingLocation*, const NiPoint3&, const BSPathingLocation&);
unsigned BSTArray_Add_BSPathingNode_576(NodeArray*, BSPathingLocation*);
unsigned BSTArray_Add_576_MovementMessage(NodeArray*, BSPathingLocation*, ActionPtr*);

struct PathNodeLocation : BSPathingLocation {
    PathNodeLocation(const BSPathingLocation& loc) { BSPathingLocation_ctor_2(this,loc); }
    PathNodeLocation(const NiPoint3& p,const BSPathingLocation& hint) { BSPathingLocation_ctor_NiPoint3(this,p,hint); }
};
struct PathPoints : BSTArray<NiPoint3,BSScrapArrayAllocator> {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
    explicit PathPoints(unsigned count) {
        InitialReserve(Functor(this),count,sizeof(NiPoint3));
    }
    ~PathPoints() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const NiPoint3& p) {
        unsigned i = AddUninitialized(Functor(this),capacity,sizeof(NiPoint3));
        if (i != 0xffffffff) {
            NiPoint3* slot = static_cast<NiPoint3*>(data) + i;
            if (slot) new (slot) NiPoint3(p);
        }
    }
    NiPoint3& operator[](unsigned i) { return static_cast<NiPoint3*>(data)[i]; }
};

static __forceinline float computeDirection(NiPoint3& result,const NiPoint3& arGoal, const BSPathingLocation& arStart) {
    NiPoint3 delta; delta = arGoal-arStart.Location;
    float distance = delta.UnitizeGetLength();
    const NiPoint3 direction(delta);
    result = direction;
    return distance;
}
class BSPathingSearchRayCast {
public:
    virtual ~BSPathingSearchRayCast();
    BSPathingLocation StartLocation, GoalLocation;
    BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
    int eType;
    NiPoint3 BoundsMin,BoundsMax;
    float fActorRadius;
    int iStackSize;
    class bhkWorld* pHavokWorld;
    class bhkPickData* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop,fMaxStep,fMaxJump;
    bool RayCast(const NiPoint3& aStart,const NiPoint3& aGoal,NiPoint3& aRetLoc,float afStepHeight);
    bool RayCastRecurse(const BSPathingLocation&,const NiPoint3&,NodeArray&);
};
static_assert(sizeof(BSPathingSearchRayCast)==200 && sizeof(MovementMessageJump)==32 && sizeof(PathPoints)==32,"pathing");

// src: PC_PDB_2019 0x1425560c0
bool BSPathingSearchRayCast::RayCastRecurse(const BSPathingLocation& arStart, const NiPoint3& arGoal, NodeArray& arPathNodeArray)
{
    NiPoint3 direction;
    float distance=computeDirection(direction,arGoal,arStart);
    BSPathingLocation start;
    BSTArray_Add_BSPathingNode_576(&arPathNodeArray,BSPathingLocation_ctor_2(&start,arStart));
    int steps = int(distance / fActorRadius);
    float lastX=arStart.Location.x,lastY=arStart.Location.y,lastZ=arStart.Location.z;
    NiPoint3 currentStart(lastX,lastY,lastZ);
    PathPoints pathArray(steps);
    pathArray.Add(NiPoint3(lastX,lastY,lastZ));

    NiPoint3 snappedGoal = NiPoint3::ZERO;
    bool success = true;
    for (int i=0; i<=steps && success; ++i) {
        NiPoint3 currentPos = i < steps ? NiPoint3(lastX,lastY,lastZ) + fActorRadius * direction : NiPoint3(arGoal);
        currentPos.z = lastZ;
        success = RayCast(currentStart,currentPos,snappedGoal,fMaxStep);
        if (!success && fMaxJump > 0.0f && RayCast(currentStart,currentPos,snappedGoal,fMaxJump)) {
            float minStep = fJumpMoveDistanceC / fActorRadius;
            float t = float(i) - fJumpStartDistanceC / fActorRadius;
            if (t <= minStep) t = minStep;
            int j = int(t);
            NiPoint3 jumpPoint = j < i ? pathArray[j] + (pathArray[j+1] - pathArray[j]) * (t-float(j)) : NiPoint3(pathArray[j]);
            void* memory = MemoryManager::Instance().Allocate(sizeof(MovementMessageJump),0,false);
            ActionPtr action(memory ? new (memory) MovementMessageJump(fMaxJump) : 0);
            BSPathingLocation jumpLocation, landingLocation;
            BSTArray_Add_576_MovementMessage(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3(&jumpLocation,jumpPoint,arStart),&action);
            BSTArray_Add_BSPathingNode_576(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3(&landingLocation,snappedGoal,arStart));
            success = true;
        }
        currentStart = snappedGoal;
        lastX=snappedGoal.x; lastY=snappedGoal.y; lastZ=snappedGoal.z;
        pathArray.Add(NiPoint3(snappedGoal));
    }
    BSPathingLocation end;
    BSTArray_Add_BSPathingNode_576(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3(&end,snappedGoal,arStart));
    return success && fabsf(snappedGoal.z - arGoal.z) < 64.0f;
}
}   // namespace ns_BSPathingSearchRayCast_RayCastRecurse
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
