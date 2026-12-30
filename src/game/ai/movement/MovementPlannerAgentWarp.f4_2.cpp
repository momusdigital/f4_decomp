// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <new>
#include "shared/BSPathingRequest.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingSearchParameters.h"
#include "types/BSPathingSolution.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingAvoidNode.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/BSPathingLockData.h"

// @f4 0x140f3cb00  game/ai/movement/MovementPlannerAgentWarp.cpp:80
namespace ns_MovementPlannerAgentWarp_ctor {
class MemoryManager {
public:void* Allocate(size_t,unsigned int,bool);static MemoryManager* GetSingleton();
protected:static void UpdateInitState(char*,unsigned int*);
};
extern char MemoryManager_Instance_cbuffer[];extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager* MemoryManager::GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);}
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;BSIntrusiveRefCounted():uiRefCount(0){}};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
public:T* pPtr;
    BSTSmartPointer(T* value=0):pPtr(value){if(pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));}
    ~BSTSmartPointer();
};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){BSTArrayBase_ctor(this);}};
template<unsigned int Bytes>class BSTSmallArrayHeapAllocator {
public:unsigned int uiAllocSize;union{void* pBuffer;unsigned char cSmallBuffer[Bytes];};
    BSTSmallArrayHeapAllocator():uiAllocSize(0x80000000){}
};
template<class T,unsigned int Count>class BSTSmallArray:public BSTSmallArrayHeapAllocator<sizeof(T)*Count>,public ArrayCountInit {};
enum PATHING_MESSAGE_TYPE {UnknownPathingMessage=0};
class BSActorPathingMessage {public:PATHING_MESSAGE_TYPE msgType;BSTSmartPointer<BSPathingRequest> spRequest;BSTSmartPointer<BSPathingSolution> spSolution;};
class BSActorPathingMessageQueue:public BSIntrusiveRefCounted {
public:BSTSmallArray<BSActorPathingMessage,1> MessagesA;InitializedSpinLock MessagesALock;
    static void* operator new(size_t size)throw(){return MemoryManager::GetSingleton()->Allocate(size,0,false);}
};
class IMovementState;
class MovementAgent:public BSIntrusiveRefCounted {public:virtual ~MovementAgent();const IMovementState* pMovementState;};
class MovementPlannerAgent:public MovementAgent,public IMovementPlannerAgent {public:MovementPlannerAgent();};
class IMovementSetWarp {public:virtual ~IMovementSetWarp();};
class BSPathingLocation {public:unsigned char locationState[48];BSPathingLocation();};
class MovementPlannerAgentWarp:public MovementPlannerAgent,public IMovementSetWarp {
public:
    virtual ~MovementPlannerAgentWarp();
    BSPathingLocation LastFailureLocation,WarpLocation;float fWarpTimer;Actor* pActor;
    BSTSmartPointer<BSActorPathingMessageQueue> spBackwardPathQueue,spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;unsigned int eState,uiPathFailureCount;InitializedSpinLock Lock;
    bool ForceWarpBehavior,DisableWarping;
    MovementPlannerAgentWarp();
};
// src: PC_PDB_2019 0x140f3cb00
MovementPlannerAgentWarp::MovementPlannerAgentWarp():fWarpTimer(0),pActor(0),spBackwardPathQueue(new BSActorPathingMessageQueue),spForwardPathQueue(new BSActorPathingMessageQueue),pRegisterInterface(0),eState(0),uiPathFailureCount(0),ForceWarpBehavior(false),DisableWarping(false){}
}   // namespace ns_MovementPlannerAgentWarp_ctor

// @f4 0x140f3de60  game/ai/movement/MovementPlannerAgentWarp.cpp:399
namespace ns_MovementPlannerAgentWarp_BuildBackwardRequest {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
static inline MemoryManager* Memory() throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}
struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() throw() {}
    virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float minZ, maxZ;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilterCheckDeltaZ {
    unsigned char ucTraversalFlags;
    FindTriangleForLocationTraversableFilter(unsigned char, float, float) throw();
    bool Check();
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&) throw();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&) throw();
    bool HasNavMeshData() const throw();
};
struct IMovementState {
    struct Methods {
        void* identity[2];
        void (*getPathingLocation)(IMovementState*, BSPathingLocation&);
        void* orientationAndSpeed[8];
        float (*getMovementRadius)(IMovementState*);
        void* dimensions[2];
        float (*getMovementHeight)(IMovementState*);
    } *methods;
};
class Actor {
public:
    char actorData[0x128];
    IMovementState movement;
    unsigned char GetTraversalFlags() const throw();
};
extern bool Actor_DoesSwim(const Actor*) throw();
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy=BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* p=0) : ptr(p) { if (p) p->IncRefCount(); }
    BSTSmartPointer(const BSTSmartPointer& p) : ptr(p.ptr) { if (ptr) ptr->IncRefCount(); }
    ~BSTSmartPointer() throw() { T* old=ptr; if (old) old->DecRefCount(); }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }
    void Assign(const BSTSmartPointer& p) {
        T* old=ptr;
        if (old != p.ptr) {
            if (p.ptr) p.ptr->IncRefCount();
            ptr=p.ptr;
            if (old) old->DecRefCount();
        }
    }
    void Set(T* p) {
        T* old=ptr;
        if (p != old) {
            if (p) p->IncRefCount();
            ptr=p;
            if (old) old->DecRefCount();
        }
    }
};
struct BSVirtualPathingNode { BSPathingLocation Location; void* spActionAtNode; };
class BSPathingSolution {
public:
    long refs;
    unsigned solutionFlags;
    unsigned capacity;
    union { void* data; unsigned char embedded[0x70]; } nodes;
    unsigned count, arrayAlignment;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    void IncRefCount() { _InterlockedIncrement(&refs); }
    ~BSPathingSolution() throw();
    static void operator delete(void* p) throw() { MemoryManager_Deallocate(Memory(),p,false); }
    void DecRefCount() { if (!_InterlockedDecrement(&refs)) delete this; }
    __forceinline const BSVirtualPathingNode* LastLoaded() const {
        if (iLastLoadedVirtualNodeIndex >= 0) {
            const unsigned index = static_cast<unsigned>(iLastLoadedVirtualNodeIndex);
            const BSVirtualPathingNode* data;
            if (capacity & 0x80000000) data = reinterpret_cast<const BSVirtualPathingNode*>(nodes.embedded);
            else data = static_cast<const BSVirtualPathingNode*>(nodes.data);
            return data + index;
        }
        return 0;
    }
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
class AvoidArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(AvoidArray*) throw();
extern unsigned BSTArray_Add_AVOID_NODE_TYPE(AvoidArray*, const NiPoint3&, float, float, int) throw();
class AvoidArray : public BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    long refs;
    static void* operator new(size_t bytes) throw() { return MemoryManager_Allocate(Memory(),bytes,0,false); }
    __forceinline AvoidArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        refs=0;
    }
    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() { BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(this); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal { NiPoint3 TargetPoint; float fTargetAngleTolerance; BSPathingLocation Location; float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal; };
struct BSPathingRestrictions {
    BSTSmartPointer<AvoidArray> spAvoidNodeArray;
    char AreaRestrictions[16];
};
struct BSPathingActorAttributes {
    float fRadius, fHeight, fFloatHeight;
    BSPathingLockData* spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    long refs;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    char requestData[0x140 - 0xe0];
    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() { if (!_InterlockedDecrement(&refs)) delete this; }
    void SetStart(const BSPathingLocation& loc) {
        unsigned char flags=Start.Location.uiClientData;
        Start.Location=loc;
        Start.Location.uiClientData=flags;
    }
    void SetGoal(const BSPathingLocation& loc) {
        unsigned char flags=Goal.Location.uiClientData;
        Goal.Location=loc;
        Goal.Location.uiClientData=flags;
    }
};
extern void BSPathingRequest_SetActorLockData(BSPathingRequest*, void const*) throw();
class PathingRequest : public BSPathingRequest {
public:
    static void* operator new(size_t bytes) throw() { return MemoryManager_Allocate(Memory(),bytes,0,false); }
    PathingRequest() throw();
};
class MovementAvoidancePriority {
public:
    unsigned iPriority, iTieBreaker;
    MovementAvoidancePriority() : iPriority(~0u), iTieBreaker(0) {}
};
class IMovementAvoidanceManager {
public:
    struct AvoidanceData {
        NiPoint3 Location, MovementDirection;
        MovementAvoidancePriority Priority;
        unsigned ActorID;
        float ActorRadius, MovementSpeed;
    };
    virtual ~IMovementAvoidanceManager();
    virtual unsigned GetNClosestActorsWithinRangeOfPoint(const NiPoint3&, float, AvoidanceData*, unsigned) const = 0;
};
extern IMovementAvoidanceManager* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;
class MovementPlannerAgentWarp {
    char agentState[0x10];
    IMovementState* movement;
    char warpState[0x90-0x18];
    Actor* pActor;
    bool BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>&,const BSPathingRequest&,BSTSmartPointer<BSPathingSolution>);
};

// src: PC_PDB_2019 0x140f3de60
bool MovementPlannerAgentWarp::BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
        const BSPathingRequest& arPreviousRequest, BSTSmartPointer<BSPathingSolution> aspFailedPath) {
    bool result = false;
    if (pActor) {
        BSPathingLocation backwardEndLoc;
        movement->methods->getPathingLocation(movement,backwardEndLoc);
        FindTriangleForLocationTraversableFilter filter(pActor->GetTraversalFlags(),0.0f,64.0f);
        backwardEndLoc.ResolveToClosestNavmeshAndTriangle(filter);
        BSPathingLocation backwardStartLoc;
        bool usePath=aspFailedPath;
        if (usePath) usePath=aspFailedPath->count > 1 && aspFailedPath->iLastLoadedVirtualNodeIndex != -1;
        if (usePath) {
            result=true;
            backwardStartLoc=aspFailedPath->LastLoaded()->Location;
        } else {
            backwardStartLoc=arPreviousRequest.Goal.Location;
            FindTriangleForLocationTraversableFilter filter2(pActor->GetTraversalFlags(),0.0f,64.0f);
            result=backwardStartLoc.ResolveNavMeshInfo(filter2) && backwardStartLoc.HasNavMeshData();
        }
        if (result) {
            aspOutRequest.Set(new PathingRequest);
            aspOutRequest->ActorAttributes.ucTraversalFlags=pActor->GetTraversalFlags();
            aspOutRequest->SetStart(backwardStartLoc);
            aspOutRequest->SetGoal(backwardEndLoc);
            IMovementAvoidanceManager::AvoidanceData avoidActorsA[32];
            unsigned count=BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->GetNClosestActorsWithinRangeOfPoint(backwardEndLoc.Location,512.0f,avoidActorsA,32);
            if (count) {
                BSTSmartPointer<AvoidArray> nodes(new AvoidArray);
                for (unsigned i=0; i<count; ++i) {
                    const NiPoint3& position = avoidActorsA[i].Location;
                    float radius = avoidActorsA[i].ActorRadius;
                    BSTArray_Add_AVOID_NODE_TYPE(nodes.ptr,position,radius,radius,BSPathingAvoidNode::AVOID_NODE_SPHERE_ACTOR);
                }
                aspOutRequest->Restrictions.spAvoidNodeArray.Assign(nodes);
            }
            aspOutRequest->SearchParameters.uiFlags |= 1;
            BSPathingRequest* request=aspOutRequest.ptr;
            if (Actor_DoesSwim(pActor)) request->ActorAttributes.ucTraversalFlags |= 2;
            else request->ActorAttributes.ucTraversalFlags &= ~2u;
            float radius = pActor->movement.methods->getMovementRadius(&pActor->movement);
            aspOutRequest->ActorAttributes.fRadius = radius;
            float height = pActor->movement.methods->getMovementHeight(&pActor->movement);
            aspOutRequest->ActorAttributes.fHeight = height;
            BSPathingRequest_SetActorLockData(aspOutRequest.ptr,&arPreviousRequest.ActorAttributes.spLockData);
        }
    }
    return result;
}
}   // namespace ns_MovementPlannerAgentWarp_BuildBackwardRequest
