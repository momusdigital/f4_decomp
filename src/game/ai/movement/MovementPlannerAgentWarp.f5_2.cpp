// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <float.h>
#include "shared/FindTriangleForLocationFilter.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingNode.h"
#include "types/BSPathingRequest.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/BSVirtualPathingNode.h"

// @f4 0x140f3cf00  game/ai/movement/MovementPlannerAgentWarp.cpp:175
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class __declspec(align(16)) NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
};
template <int N, int Tag>
struct VPad : VPad<N - 1, Tag> {
    virtual void Pad(char (*)[N], char (*)[Tag + 1]);
};
template <int Tag>
struct VPad<0, Tag> {};

class NiCamera;
extern const void* FindTriangleForLocationFilter_vftable[];
extern const void* FindTriangleForLocationFilterCheckDeltaZ_vftable[];
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fHeight, fDelta;
    unsigned char uiTraversalFlags;
    ~FindTriangleForLocationTraversableFilter() { vtable = FindTriangleForLocationFilter_vftable; }
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fZ;
    float fDelta;
};
extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter* self, unsigned char aFlags, float a, float b);

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    char adjacencyAndFlags[0x12];
};
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
    virtual unsigned GetMessageType() const;
    virtual unsigned GetType() const;
};
template <class T>
class RefPtr {
public:
    T* ptr;
    RefPtr() : ptr(0) {}
    ~RefPtr()
    {
        T* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return ptr; }
};

extern void BSPathingLocation_ctor(BSPathingLocation* self);
extern BSPathingLocation* BSPathingLocation_ctor_NiPoint3(BSPathingLocation* self, const NiPoint3& arLoc, const BSPathingLocation& arOther);
extern void BSPathingLocation_dtor(BSPathingLocation* self);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation* self, const BSPathingLocation& arLoc);
extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* self, FindTriangleForLocationFilter& arFilter);
extern bool BSPathingLocation_HasNavMeshData(const BSPathingLocation* self);
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPtr;
extern const PathingCellPtr& BSPathingLocation_GetCell(const BSPathingLocation* self);
extern void BSPathingLocation_SetLocationAndCell(BSPathingLocation* self, const NiPoint3& arLocation, const PathingCellPtr& aspCell);
// The mesh calls write an intrusive pointer through a single pointer-sized output.
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation* self, RefPtr<BSNavmesh>& arRetNavMesh, unsigned short& arRetTriangle);
extern const BSNavmeshInfo* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation* self);
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* self, RefPtr<BSNavmesh>& aReturnNavMeshPtr);
extern bool BSNavmesh_ComputeTriangleZForLocation(const BSNavmesh* self, unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord);

struct PathLoc : BSPathingLocation {
    PathLoc() { BSPathingLocation_ctor(this); }
    ~PathLoc() { BSPathingLocation_dtor(this); }
};

// The node supplies a single intrusive action pointer through the second argument.
extern bool BSPathingNode_GetActionAtNode(const BSPathingNode* self, RefPtr<MovementMessage>& aspRetAction);
extern unsigned MovementMessageJump_GetClassType();


struct VirtualNodeStorage {
    unsigned int capacityAndFlags;
    union {
        BSVirtualPathingNode* heap;
        unsigned char local[2 * sizeof(BSVirtualPathingNode)];
    };

    const BSVirtualPathingNode* data() const {
        return capacityAndFlags & 0x80000000u ? reinterpret_cast<const BSVirtualPathingNode*>(local) : heap;
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};
// This destructor receives the solution before its storage is released.
extern void BSPathingSolution_dtor(BSPathingSolution* self);

// The node lookup reads the first loaded index and takes only the solution as input.
// @f4-second-body 0x140f3ed40
const BSVirtualPathingNode* BSPathingSolution_GetFirstLoadedVirtualNode(const BSPathingSolution* self)
{
    int index = self->iFirstLoadedVirtualNodeIndex;
    if (index >= 0) {
        const VirtualNodeStorage& nodes =
            *reinterpret_cast<const VirtualNodeStorage*>(self->VirtualPathingNodes.ExtendedBuffer);
        return nodes.data() + static_cast<unsigned>(index);
    }
    return 0;
}
extern bool BSPathingSolution_FindPointOnPath(const BSPathingSolution* self, float afCurrentParameter, float afDist, bool abForward, float& arfNewSplineT, NiPoint3A& arNewPoint, float afTolerance);

inline void ReleaseSolution(BSPathingSolution* p)
{
    if (p && p->DecRef() == 0) {
        BSPathingSolution_dtor(p);
        MemoryManager::Instance().Deallocate(p, false);
    }
}
struct SolutionPtr {
    BSPathingSolution* ptr;
    explicit SolutionPtr(BSPathingSolution* solution) : ptr(solution)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
    }
    ~SolutionPtr() { ReleaseSolution(ptr); }
    __forceinline SolutionPtr& operator=(BSPathingSolution* p)
    {
        if (p != ptr) {
            BSPathingSolution* old = ptr;
            ptr = p;
            if (ptr)
                _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
            ReleaseSolution(old);
        }
        return *this;
    }
    BSPathingSolution* operator->() const { return ptr; }
};

class BSActorPathingMessage;
extern void BSActorPathingMessage_ctor_BSPathManager(BSActorPathingMessage* self);
extern void BSActorPathingMessage_dtor(BSActorPathingMessage* self);
class BSActorPathingMessage {
public:
    int eType;
    BSPathingRequest* requestData;
    BSPathingSolution* pSolution;
    BSActorPathingMessage() { BSActorPathingMessage_ctor_BSPathManager(this); }
    ~BSActorPathingMessage() { BSActorPathingMessage_dtor(this); }
};
extern bool BSActorPathingMessageQueue_TryPop(BSActorPathingMessageQueue* self, BSActorPathingMessage& arMessage);
extern bool BSActorPathingMessageQueue_Push(BSActorPathingMessageQueue* self, const BSActorPathingMessage& arMessage);

struct MovementStateQueries : VPad<2, 0> {
    virtual void GetPathingLocation(BSPathingLocation* arLoc);
    virtual void DoGetLocation();
    virtual void GetAngle(NiPoint3* arAngle);
};
// Slots two and four on the movement state take path and angle outputs.
// The calls access this base directly after the reference and magic target.
struct ActorStateDispatch {
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

static inline MovementStateQueries& StateQueries(Actor& actor)
{
    return reinterpret_cast<MovementStateQueries&>(reinterpret_cast<ActorStateDispatch&>(actor).state);
}

static inline bool TestFlag(const Actor& actor, unsigned bit)
{
    return (actor.uiMoreFlags >> bit) & 1;
}

extern unsigned char Actor_GetTraversalFlags(const Actor* self);
extern const NiPoint3& Actor_GetLocationOnActor(const Actor* self);
extern NiCamera* Main_WorldRootCamera();
extern void NiCamera_ScreenSpaceBoundBoundNoClip(const NiCamera* self, const NiBound& kSBound, NiPoint3& kMinBound, NiPoint3& kMaxBound, float fZeroTolerance);

struct IMovementMessageInterface : VPad<1, 1> {
    virtual void Warp(const BSPathingLocation& arLoc, const NiPoint3& arAngle);
};
extern char IMovementMessageInterface_TypeString;
struct IMovementControllerRegisterInterface : VPad<3, 2> {
    virtual IMovementMessageInterface* GetInterface(const char* apId);
};
struct MovementAgentOwner : VPad<11, 3> {
    virtual float GetHeight();
};

extern bool bWarpOnConsecutiveFailuresSC_uValue_str;
extern float fWarpPathOffsetSC_uValue_str, fWarpMaxTimeSC_uValue_str;

struct MovementPlannerUpdateDataSmallDelta {
    float fDelta;
};
class MovementPlannerAgentReturnDataSmallDelta;

struct MovementPlannerAgentBase {
    virtual ~MovementPlannerAgentBase();
    void* agentState;
    MovementAgentOwner* pOwner;
};
struct IMovementPlannerAgentSmall {
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta& arReturn);
};
struct IMovementSetWarp : VPad<6, 4> {
    virtual void ClearWarp();
};
class MovementPlannerAgentWarp : public MovementPlannerAgentBase, public IMovementPlannerAgentSmall, public IMovementSetWarp {
public:
    BSPathingLocation LastFailureLocation;
    BSPathingLocation WarpLocation;
    float fWarpTimer;
    Actor* pActor;
    BSActorPathingMessageQueue* spBackwardPathQueue;
    BSActorPathingMessageQueue* spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;
    enum STATE { Idle, Waiting, CheckPaths, WaitForWarp, Cooldown };
    STATE eState;
    unsigned uiPathFailureCount;
    BSSpinLock Lock;
    bool ForceWarpBehavior;
    bool DisableWarping;

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta&);
};

// src: PC_PDB_2019 0x140f3cf00
void MovementPlannerAgentWarp::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData, MovementPlannerAgentReturnDataSmallDelta&)
{
    BSAutoLock<BSSpinLock> locker(Lock);
    if (!pActor || !bWarpOnConsecutiveFailuresSC_uValue_str || DisableWarping)
        return;
    if (eState != Idle && !ForceWarpBehavior && TestFlag(*pActor, 3))
        ClearWarp();
    switch (eState) {
    case Idle:
        return;
    case Waiting:
        return;
    case CheckPaths: {
        BSActorPathingMessage backwardMsg;
        BSActorPathingMessage forwardMsg;
        bool bbackward = BSActorPathingMessageQueue_TryPop(spBackwardPathQueue, backwardMsg);
        bool bforward = BSActorPathingMessageQueue_TryPop(spForwardPathQueue, forwardMsg);
        if (bbackward) {
            if (bforward) {
                eState = Idle;
                PathLoc actorLoc;
                StateQueries(*pActor).GetPathingLocation(&actorLoc);
                FindTriangleForLocationTraversableFilter filter;
                FindTriangleForLocationTraversableFilter_ctor(&filter, Actor_GetTraversalFlags(pActor), 0.0f, 64.0f);
                bool bwarp = forwardMsg.eType == 0;
                bool bcentered = false;
                if (!bwarp && !(BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&actorLoc, filter) && BSPathingLocation_HasNavMeshData(&actorLoc))) {
                    bwarp = true;
                    BSPathingLocation_SetLocationAndCell(&actorLoc, Actor_GetLocationOnActor(pActor), BSPathingLocation_GetCell(&actorLoc));
                    FindTriangleForLocationFilterCheckDeltaZ ignoreZFilter;
                    ignoreZFilter.vtable = FindTriangleForLocationFilterCheckDeltaZ_vftable;
                    ignoreZFilter.fZ = 0.0f;
                    ignoreZFilter.fDelta = FLT_MAX;
                    if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&actorLoc, ignoreZFilter) && BSPathingLocation_HasNavMeshData(&actorLoc)) {
                        unsigned short tri;
                        RefPtr<BSNavmesh> navmesh;
                        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&actorLoc, navmesh, tri) && tri < navmesh->Triangles.size) {
                            bcentered = bwarp;
                            const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.QBuffer())[tri];
                            const NiPoint3* vertices = static_cast<const NiPoint3*>(navmesh->Vertices.QBuffer());
                            NiPoint3 sum = vertices[triangle.vertices[0]];
                            sum += vertices[triangle.vertices[1]];
                            sum += vertices[triangle.vertices[2]];
                            actorLoc.Location = sum * 0.333333f;
                        }
                    }
                }
                SolutionPtr spSolution(backwardMsg.pSolution);
                if (bwarp) {
                    if (backwardMsg.eType != 0 && spSolution->CurrentPathingNodes.size < 2) {
                        if (BSPathingSolution_GetFirstLoadedVirtualNode(forwardMsg.pSolution) && forwardMsg.eType == 0 && forwardMsg.pSolution->CurrentPathingNodes.size > 1)
                            spSolution = forwardMsg.pSolution;
                    }
                    BSPathingSolution* forwardSolution = forwardMsg.pSolution;
                    BSPathingLocation* warpLoc;
                    bool bvalid = true;
                    if (bcentered) {
                        warpLoc = &WarpLocation;
                        BSPathingLocation_operator_assign(warpLoc, actorLoc);
                    } else if (BSPathingSolution_GetFirstLoadedVirtualNode(spSolution.ptr)) {
                        __declspec(align(16)) NiPoint3A warpPoint(BSPathingSolution_GetFirstLoadedVirtualNode(spSolution.ptr)->Location.Location);
                        if (spSolution->CurrentPathingNodes.size > 1) {
                            if (spSolution.ptr != forwardSolution) {
                                float fignore = 0.0f;
                                BSPathingSolution_FindPointOnPath(spSolution.ptr, static_cast<float>(spSolution->CurrentPathingNodes.size - 1), fWarpPathOffsetSC_uValue_str, false, fignore, warpPoint, 1.0f);
                            } else {
                                float resultingfparam = 0.0f;
                                BSPathingSolution_FindPointOnPath(spSolution.ptr, 0.5f, fWarpPathOffsetSC_uValue_str, true, resultingfparam, warpPoint, 1.0f);
                                const BSPathingNode* node = &static_cast<const BSPathingNode*>(spSolution->CurrentPathingNodes.QBuffer())[static_cast<unsigned>(resultingfparam)];
                                RefPtr<MovementMessage> spnodeAction;
                                if (node && BSPathingNode_GetActionAtNode(node, spnodeAction) && spnodeAction->GetType() == MovementMessageJump_GetClassType())
                                    BSPathingSolution_FindPointOnPath(spSolution.ptr, 1.5f, fWarpPathOffsetSC_uValue_str, true, resultingfparam, warpPoint, 1.0f);
                            }
                        }
                        warpLoc = &WarpLocation;
                        BSPathingLocation temp;
                        BSPathingLocation_operator_assign(warpLoc, *BSPathingLocation_ctor_NiPoint3(&temp, warpPoint, actorLoc));
                        BSPathingLocation_dtor(&temp);
                    } else {
                        bvalid = false;
                    }
                    if (bvalid) {
                        RefPtr<BSNavmesh> spmesh;
                        if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(warpLoc, filter) && BSPathingLocation_HasNavMeshData(warpLoc) && BSNavmeshInfo_GetNavMesh_BSTSmartPointer(BSPathingLocation_GetBestNavMeshInfo(warpLoc), spmesh)) {
                            __declspec(align(16)) NiPoint3A point(warpLoc->Location);
                            BSNavmesh_ComputeTriangleZForLocation(spmesh.ptr, WarpLocation.usTriangle, point, point.z);
                            warpLoc->Location = point;
                        }
                        fWarpTimer = fWarpMaxTimeSC_uValue_str;
                        eState = WaitForWarp;
                    }
                }
            } else {
                BSActorPathingMessageQueue_Push(spBackwardPathQueue, backwardMsg);
            }
        } else if (bforward) {
            BSActorPathingMessageQueue_Push(spForwardPathQueue, forwardMsg);
        }
        break;
    }
    case WaitForWarp: {
        NiBound warpToBound;
        NiPoint3 warpPoint(WarpLocation.Location);
        float height = pOwner->GetHeight();
        warpToBound.m_fRadius = height;
        warpToBound.m_kCenter = NiPoint3(warpPoint.x, warpPoint.y, warpPoint.z + height);
        NiPoint3 screenSpaceBoundMin(NiPoint3::ZERO);
        NiPoint3 screenSpaceBoundMax(NiPoint3::ZERO);
        NiCamera_ScreenSpaceBoundBoundNoClip(Main_WorldRootCamera(), warpToBound, screenSpaceBoundMin, screenSpaceBoundMax, 0.00001f);
        bool boffscreen = !(screenSpaceBoundMin.x < 1.0f && screenSpaceBoundMin.y < 1.0f && screenSpaceBoundMin.z < 1.0f &&
                            screenSpaceBoundMax.x > -1.0f && screenSpaceBoundMax.y > -1.0f && screenSpaceBoundMax.y > 0.0f);
        fWarpTimer -= arUpdateData.fDelta;
        if (((pActor->nVisFlags & 7) != 7 && boffscreen) || !(fWarpTimer > 0.0f)) {
            NiPoint3 actorEuler;
            StateQueries(*pActor).GetAngle(&actorEuler);
            if (pRegisterInterface) {
                IMovementMessageInterface* target = pRegisterInterface->GetInterface(&IMovementMessageInterface_TypeString);
                if (target) {
                    ForceWarpBehavior = false;
                    target->Warp(WarpLocation, actorEuler);
                }
            }
            eState = Idle;
        }
        break;
    }
    case Cooldown:
        if (fWarpTimer > 0.0f)
            fWarpTimer -= arUpdateData.fDelta;
        break;
    }
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
