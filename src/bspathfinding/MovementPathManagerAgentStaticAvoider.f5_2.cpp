// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <utility>
#include "BSPathingLocation.h"
#include "IMovementState.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/MovementErrorTracker.h"
#include "types/BSPathingRequest.h"
#include "types/MovementAgent.h"
#include "types/IMovementQueryStaticAvoider.h"
#include "types/IMovementSetStaticAvoider.h"
#include "types/MovementPathManagerAgentReturnData.h"

// @f4 0x14252e6e0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:232
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// The location constructors return their destination, which the assignment takes directly.
extern BSPathingLocation *BSPathingLocation_ctor(BSPathingLocation *);
extern BSPathingLocation *BSPathingLocation_ctor_NiPoint3(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingLocation &);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);


class BSPathingAvoidNode {
  public:
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    enum AVOID_NODE_TYPE { kPoint } eType;
    BSPathingAvoidNode(const NiPoint3 &where, float radius, float cost)
        : Point1(where), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template <int N> class BSTSmallArrayHeapAllocator;
template <> class BSTSmallArrayHeapAllocator<36> {
  public:
    unsigned capacityAndFlags;
    union {
        void *heap;
        unsigned char local[36];
    };
    unsigned QAllocSize() const { return capacityAndFlags & 0x7fffffff; }
    void *QBuffer() { return capacityAndFlags & 0x80000000 ? local : heap; }
};

template <>
class BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
    : public BSTSmallArrayHeapAllocator<36>, public BSTArrayBase {};
typedef BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> AvoidNodesArray;

// Add receives the array first and the node by rvalue reference.
// @f4-second-body 0x14252f370
unsigned BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(AvoidNodesArray *self, BSPathingAvoidNode &&amValue) {
    unsigned capacity = self->QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>> allocator(self);
    unsigned index = self->AddUninitialized(allocator, capacity, sizeof(BSPathingAvoidNode));
    new (static_cast<BSPathingAvoidNode *>(self->QBuffer()) + index)
        BSPathingAvoidNode(std::move(amValue));
    return index;
}



class MovementMessage {
  public:
    virtual ~MovementMessage();
    long uiRefCount;
};

template <class T> struct MovementMessagePtr {
    T *pObject;
    MovementMessagePtr(const MovementMessagePtr &rhs) : pObject(rhs.pObject) {
        if (rhs.pObject)
            _InterlockedIncrement(&rhs.pObject->uiRefCount);
    }
    ~MovementMessagePtr() {
        T *message = pObject;
        if (message && _InterlockedDecrement(&message->uiRefCount) == 0)
            delete message;
    }
};

struct MovementDefaults {
    void *arbitrators[4];
    MovementMessagePtr<MovementMessage> spMessage;
};
extern MovementDefaults *BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
struct IMovementMessageInterface {
    virtual ~IMovementMessageInterface();
    virtual void ProcessMessages();
    virtual void QueueMessage(const MovementMessagePtr<MovementMessage> &);
};

struct IMovementQueryDesiredDeltas {
    virtual ~IMovementQueryDesiredDeltas();
    virtual float GetMovementSpeed() const;
    virtual void GetDirection(NiPoint3 &) const;
    virtual void GetVelocity(NiPoint3 &) const;
    virtual void GetPredictedLocation(NiPoint3 &) const;
};

struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void UnregisterInterface();
    virtual void *GetInterface(const char *);
};
// Slots two and three fill the pathing location and world position respectively.
struct MovementLocationQueries {
    void *baseQueries[2];
    void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
    void (*GetLocation)(const IMovementState *, NiPoint3 &);
};
extern char IMovementMessageInterface_TypeString[], IMovementQueryDeltas_TypeString[];
extern SettingT<INISettingCollection> bStaticAvoidanceTriggerMovementBlockedSC, fAcceptableErrorRatioC, fDefaultAvoidNodeCostC, fDefaultStaticAvoidNodeRadiusSC;
extern const float real_40a00000;

struct MovementPathManagerUpdateData {
    float fFrameDelta;
    int eState;
};



struct IMovementPathManagerAgent {
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &,
                                   MovementPathManagerAgentReturnData &) = 0;
};

struct MovementPathManagerAgent : MovementAgent, IMovementPathManagerAgent {};



class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
  public:
    unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    MovementErrorTracker ErrorTracker;
    AvoidNodesArray AvoidNodes;
    BSPathingRequest *spRequest;
    float fErrorDistanceThreshold, fErrorTimeThreshold;
    int eState;
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &,
                                   MovementPathManagerAgentReturnData &);
};

// src: PC_PDB_2019 0x14252e6e0
void MovementPathManagerAgentStaticAvoider::PathManagerUpdate(
    const MovementPathManagerUpdateData &arUpdateData,
    MovementPathManagerAgentReturnData &arReturnData) {
    arReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;
    if (arUpdateData.eState != 0)
        return;
    NiPoint3 currentLocation;
    const MovementLocationQueries *queries =
        *reinterpret_cast<const MovementLocationQueries *const *>(pMovementState);
    queries->GetLocation(pMovementState, currentLocation);
    NiPoint3 lastPredictedLocation(currentLocation);
    if (pRegisterInterface) {
        IMovementQueryDesiredDeltas *prediction =
            static_cast<IMovementQueryDesiredDeltas *>(pRegisterInterface->GetInterface(IMovementQueryDeltas_TypeString));
        if (prediction && prediction->GetMovementSpeed() > real_40a00000)
            prediction->GetPredictedLocation(lastPredictedLocation);
    }
    ErrorTracker.AddFrame(lastPredictedLocation, currentLocation, arUpdateData.fFrameDelta);
    if (eState == 0 && ErrorTracker.fTotalTime > fErrorTimeThreshold &&
        ErrorTracker.fTotalError > ErrorTracker.fTotalPredictedDisplacement * fAcceptableErrorRatioC.uValue.f) {
        if (ErrorTracker.fTotalPredictedDisplacement > fErrorDistanceThreshold ||
            ErrorTracker.IsActorStuck()) {
            arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_FAIL;
            NiPoint3 nodeLocation(lastPredictedLocation);
            NiPoint3 delta = lastPredictedLocation - currentLocation;
            delta.Unitize();
            nodeLocation += delta * spRequest->ActorAttributes.fRadius;
            BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(&AvoidNodes,
                          BSPathingAvoidNode(nodeLocation, spRequest->ActorAttributes.fRadius,
                                             fDefaultAvoidNodeCostC.uValue.f));
            if (bStaticAvoidanceTriggerMovementBlockedSC.uValue.b && pRegisterInterface) {
                IMovementMessageInterface *queue = static_cast<IMovementMessageInterface *>(
                    pRegisterInterface->GetInterface(IMovementMessageInterface_TypeString));
                if (queue) {
                    MovementMessagePtr<MovementMessage> message = BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->spMessage;
                    queue->QueueMessage(message);
                }
            }
            BSPathingLocation actorLoc;
            BSPathingLocation_ctor(&actorLoc);
            queries = *reinterpret_cast<const MovementLocationQueries *const *>(pMovementState);
            queries->GetPathingLocation(pMovementState, actorLoc);
            BSPathingLocation failure;
            BSPathingLocation_operator_assign(&arReturnData.FailureLocation,
                          *BSPathingLocation_ctor_NiPoint3(&failure, nodeLocation, actorLoc));
            BSPathingLocation_dtor(&failure);
            arReturnData.fFailureRadius = fDefaultStaticAvoidNodeRadiusSC.uValue.f;
            BSPathingLocation_dtor(&actorLoc);
        } else {
            arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_STOP;
        }
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
