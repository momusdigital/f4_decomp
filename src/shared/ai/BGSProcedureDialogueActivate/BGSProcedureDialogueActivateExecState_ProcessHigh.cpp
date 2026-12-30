#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryEventManager.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BSPathingGoal.h"
#include "types/BGSTopicSubtypeUnion.h"
#include "types/BGSDialogueEvent.h"
#include "types/BSPathingRequest.h"

class BGSProcedureDialogueExecState;
class BSPathingAvoidNodeArray;

class TESObjectCELL;
class TESWorldSpace;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

class BGSScene {
  public:
    char sceneState[0x28];
    unsigned int uiFlags;
    bool TestFlag(unsigned int bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class TESPackage {
  public:
    char packageState[0x20];
    unsigned int uiFlags;
    bool TestFlag(unsigned int bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

// These actor operations dispatch through the primary table. Knock state uses the movement base.
inline bool IsDead(Actor *actor) {
    typedef bool (*IsDeadFn)(Actor *, bool);
    return (*reinterpret_cast<IsDeadFn **>(actor))[192](actor, false);
}
inline BGSScene *GetCurrentScene(Actor *actor) {
    typedef BGSScene *(*SceneFn)(Actor *);
    return (*reinterpret_cast<SceneFn **>(actor))[92](actor);
}
inline void StopInteractingQuick(Actor *actor) {
    typedef void (*StopFn)(Actor *);
    (*reinterpret_cast<StopFn **>(actor))[246](actor);
}
inline void StandUp(Actor *actor) {
    typedef void (*StandFn)(Actor *);
    (*reinterpret_cast<StandFn **>(actor))[249](actor);
}
inline int GetKnockState(ActorState *state) {
    typedef int (*KnockStateFn)(ActorState *);
    return (*reinterpret_cast<KnockStateFn **>(state))[36](state);
}
// GetActorHandle stores the result in the second argument and returns its address.
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);
class BSPathingSolution : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingSolution();
};



template <class T> class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
  public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T *p) : ptr(p) {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
    }
    ~BSTSmartPointer() {
        T *p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> PathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;
// The goal owns a cell until the request has been built and installed.
extern void BSPathingLocation_dtor(BSPathingLocation *);
class GoalLocation : public BSPathingLocation {
  public:
    ~GoalLocation() { BSPathingLocation_dtor(this); }
};
class Pathing {
  public:
    // Both overloads construct the result in caller storage and the caller releases its cell.
    GoalLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell,
                               TESWorldSpace *apWorldSpace);
    GoalLocation MakePathingLocation(const Actor *apActor);
};

class IAIWorldLocation {
  public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();

    virtual bool IsRefAtLocation(const TESObjectREFR *apRef) const;
    virtual void unresolved_vfunc_6();

    virtual const NiPoint3 &GetPosition() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void unresolved_vfunc_10();

    virtual float GetRadius() const;
};

struct ExecStateCreator {
    virtual void unresolved_vfunc_0();
    virtual IProcedureTreeExecState *Create();
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
template <class T> struct Entry {
    BSStringPool::Entry *key;
    T *value;
    Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
    char tableHeader[0xc];
    unsigned capacity;
    char freeListState[8];
    Entry<T> *sentinel;
    Entry<T> local[N];
    Entry<T> *entries;

    __forceinline Entry<T> *Find(const BSFixedString &name) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.pData, 0);
        Entry<T> *found = 0;
        if (entries) {
            Entry<T> *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == name.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
extern FactoryManager<ExecStateCreator, 256> &BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;


class BGSProcedureDialogueExecState : public IProcedureTreeExecState {
  public:
    unsigned int uiPad;
    ActorHandle hSpeaker;
    ActorHandle hTarget;
    BGSTopicSubtypeUnion TopicSelection;
};

struct BGSProcessParams {
    Actor *rProcessingActor;
};

class BGSProcessContext {
  public:
    BGSProcessParams *pData;
    IProcedureTreeExecState *pExecState;
    bool bNodeSucceeded;
    bool bNodeFailed;
    bool bNodeRunning;
    BGSProcessContext(BGSProcessParams *apData, IProcedureTreeExecState *apState)
        : pData(apData), pExecState(apState), bNodeSucceeded(false), bNodeFailed(false), bNodeRunning(false) {
    }
};


extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern void BGSProcedureDialogueExecState_Process(BGSProcedureDialogueExecState *self, BGSProcessContext &arContext);
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *self);
extern void BGSProcessContext_SetNodeFailed(BGSProcessContext *self);
extern bool Actor_GetCurrentPathingRequest(Actor const *self, PathingSolutionPtr &aspRetPathingSolution);
extern bool Actor_IsPathingComplete(Actor const *self);
extern bool Actor_DidPathingFail(Actor const *self);
// The callee forwards the output to ActorMover::GetCurrentGoal(NiPoint3 &).
extern bool Actor_GetCurrentPathfindingGoal_NiPoint3(Actor *self, NiPoint3 &arRetLocation);
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
extern void *operator_new(unsigned __int64 aSize);
extern BSPathingRequest *BSPathingRequest_ctor(void *self);
extern BSPathingRequest *PathingRequest_ctor(void *self);
extern void Actor_BuildRequest_BSPathingLocation(Actor *self, const PathingRequestPtr &aspRequest, BSPathingLocation &aGoalLocation,
                          float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes,
                          bool abWalkingExitsOnly);
extern void BSPathingRequest_SetActorAvoidanceParametersIgnoreOneActor(BSPathingRequest *self, unsigned int aiActorID);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self, const PathingRequestPtr &aspPathingRequest);
extern bool Actor_ShouldRotateToTrack(Actor *self);
extern bool Actor_RequestRotate_NiPoint3(Actor *self, NiPoint3 aTargetPoint, float afAngleTolerance);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
extern bool BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BGSAIOperationsMeter *self);
extern const PathingRequestPtr &BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(PathingRequestPtr *self, BSPathingRequest *apRhs);
extern bool Actor_IsPathing(Actor const *self);
extern TESPackage *Actor_GetCurrentPackage(Actor const *self);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned int auiIndex, void const *apEvent);
extern void Actor_InitiateWaitForDialoguePackage(Actor *self);
extern void BGSDialogueEvent_ctor(BGSDialogueEvent *self, BGSLocation *apLocation, TESObjectREFR *apActor1,
                          TESObjectREFR *apActor2);

extern Actor *TESObjectREFR_pPlayerRefr;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern unsigned int BGSDialogueEvent_uiIndex;
extern float fAIDialogueDistance_uValue_str;
extern float fAISocialTimerToWaitForEvent_uValue_str;
extern float appTimer_fDelta;

class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState {
  public:
    const IAIWorldLocation *pWaitLocation;
    const IAIWorldLocation *pTargetTriggerLocation;
    PathingRequestPtr spPathRequest;
    ActorHandle hActorToSpeakTo;
    float fEventWaitTimer;
    BGSTopicSubtypeUnion TopicSelection;
    BGSProcedureDialogueExecState *pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;

  protected:
    void ProcessHigh(BGSProcessContext &arContext);
};

static __forceinline void WaitForDialogue(Actor *apTarget) {
    if (apTarget->pCurrentProcess && apTarget->pCurrentProcess->ucProcessLevel <= 1)
        Actor_InitiateWaitForDialoguePackage(apTarget);
}

// src: PC_PDB_2019 0x1406ca460
void BGSProcedureDialogueActivateExecState::ProcessHigh(BGSProcessContext &arContext) {
    Actor *pActor = arContext.pData->rProcessingActor;
    if (!pActor->pCurrentProcess)
        return;
    if (pDialogueExecState) {
        BGSProcessContext activateContext(arContext.pData, pDialogueExecState);
        BGSProcedureDialogueExecState_Process(pDialogueExecState, activateContext);
        if (activateContext.bNodeSucceeded)
            BGSProcessContext_SetNodeSucceeded(&arContext);
        return;
    }
    NiPointer<Actor> sptargetActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActorToSpeakTo, sptargetActor);
    if (sptargetActor) {
        if (IsDead(sptargetActor)) {
            StopInteractingQuick(pActor);
            BGSProcessContext_SetNodeFailed(&arContext);
        } else if (sptargetActor == TESObjectREFR_pPlayerRefr) {
            PathingSolutionPtr spcurrentRequest;
            Actor_GetCurrentPathingRequest(pActor, spcurrentRequest);
            bool bArrived =
                !spPathRequest.ptr ||
                (static_cast<void *>(spPathRequest.ptr) == spcurrentRequest.ptr && Actor_IsPathingComplete(pActor));
            bool bRepath;
            if (!bArrived && !Actor_DidPathingFail(pActor)) {
                NiPoint3 delta = NiPoint3_INFINITY_POINT3;
                Actor_GetCurrentPathfindingGoal_NiPoint3(pActor, delta);
                delta -= pWaitLocation->GetPosition();
                bRepath = delta.Dot(delta) > 10000.0f;
            } else {
                bRepath = pWaitLocation && !pWaitLocation->IsRefAtLocation(pActor);
            }
            if (bRepath) {
                if (Actor_IsInSittingSleepingState(pActor, false)) {
                    StandUp(pActor);
                } else {
                    MemoryContext context(0x4a);
                    void *pMemory = operator_new(0x140);
                    PathingRequestPtr sprequest(pMemory ? BSPathingRequest_ctor(pMemory) : 0);
                    Pathing *pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
                    GoalLocation targetLoc =
                        pPathing->MakePathingLocation(pWaitLocation->GetPosition(), pWaitLocation->GetCell(),
                                                pWaitLocation->GetWorldSpace());
                    Actor_BuildRequest_BSPathingLocation(pActor, sprequest, targetLoc, pWaitLocation->GetRadius(), 0, false);
                    unsigned char &clientData = sprequest->Goal.Location.uiClientData;
                    clientData &= ~1u;
                    clientData |= 2;
                    BSPathingRequest_SetActorAvoidanceParametersIgnoreOneActor(sprequest.ptr, sptargetActor->iFormID);
                    Actor_SetPathfindingGoal_BSTSmartPointer(pActor, sprequest);
                }
            } else if (bArrived) {
                if (!pTargetTriggerLocation || pTargetTriggerLocation->IsRefAtLocation(sptargetActor)) {
                    if (bHeadTrackTarget) {
                        if (Actor_ShouldRotateToTrack(sptargetActor) && GetKnockState(sptargetActor) == 0)
                            Actor_RequestRotate_NiPoint3(sptargetActor, pActor->data.Location, 1.17549435e-38f);
                        if (Actor_ShouldRotateToTrack(pActor) && GetKnockState(pActor) == 0)
                            Actor_RequestRotate_NiPoint3(pActor, sptargetActor->data.Location, 1.17549435e-38f);
                    }
                    IProcedureTreeExecState *pState = 0;
                    Entry<ExecStateCreator> *it = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().Find(BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes);
                    if (it && it->value)
                        pState = it->value->Create();
                    pDialogueExecState = static_cast<BGSProcedureDialogueExecState *>(pState);
                    if (pDialogueExecState) {
                        ActorHandle hSpeaker;
                        pDialogueExecState->hSpeaker = *Actor_GetActorHandle(pActor, &hSpeaker);
                        pDialogueExecState->hTarget = hActorToSpeakTo;
                        pDialogueExecState->TopicSelection = TopicSelection;
                    }
                }
            }
        } else {
            BGSScene *pScene = GetCurrentScene(pActor);
            if (pScene) {
                if (!bScenePlaying) {
                    if (!pScene->TestFlag(5) || !sptargetActor->pCurrentProcess) {
                        BGSProcessContext_SetNodeFailed(&arContext);
                    } else {
                        bSceneRequested = true;
                        pScene->uiFlags |= 4;
                        float fDistance = fAIDialogueDistance_uValue_str;
                        bool bFar;
                        if (!Actor_IsPathingComplete(pActor) && !Actor_DidPathingFail(pActor)) {
                            NiPoint3 delta = NiPoint3_INFINITY_POINT3;
                            Actor_GetCurrentPathfindingGoal_NiPoint3(pActor, delta);
                            delta -= sptargetActor->data.Location;
                            bFar = delta.Dot(delta) > 10000.0f;
                        } else {
                            bFar = TESObjectREFR_GetDistanceSqFromReference(pActor, sptargetActor, false, false, true) >
                                   fDistance * fDistance;
                        }
                        if (bFar) {
                            if (Actor_IsInSittingSleepingState(pActor, false)) {
                                StandUp(pActor);
                            } else if (BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)) {
                                MemoryContext context(0x4a);
                                void *pMemory = operator_new(0x140);
                                BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spPathRequest, pMemory ? PathingRequest_ctor(pMemory) : 0);
                                GoalLocation targetLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(sptargetActor);
                                Actor_BuildRequest_BSPathingLocation(pActor, spPathRequest, targetLoc, fDistance, 0, false);
                                unsigned char &clientData = spPathRequest->Goal.Location.uiClientData;
                                clientData &= ~1u;
                                clientData |= 2;
                                BSPathingRequest_SetActorAvoidanceParametersIgnoreOneActor(spPathRequest.ptr, sptargetActor->iFormID);
                                Actor_SetPathfindingGoal_BSTSmartPointer(pActor, spPathRequest);
                            }
                        } else if (!Actor_IsPathing(pActor)) {
                            if (sptargetActor != pActor) {
                                Actor_RequestRotate_NiPoint3(sptargetActor, pActor->data.Location, 1.17549435e-38f);
                                Actor_RequestRotate_NiPoint3(pActor, sptargetActor->data.Location, 1.17549435e-38f);
                            }
                            pScene->uiFlags &= ~4;
                            bScenePlaying = true;
                            WaitForDialogue(sptargetActor);
                        }
                    }
                }
            } else if (bSceneRequested) {
                NiPointer<Actor> spactorToSpeakTo;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActorToSpeakTo, spactorToSpeakTo);
                if (spactorToSpeakTo) {
                    TESPackage *pPackage = Actor_GetCurrentPackage(spactorToSpeakTo);
                    if (pPackage && pPackage->TestFlag(5))
                        Actor_EndInterruptPackage(spactorToSpeakTo, false);
                }
                BGSProcessContext_SetNodeSucceeded(&arContext);
            } else if (fEventWaitTimer < 0.0f) {
                BGSDialogueEvent actordialogueevent;
                BGSDialogueEvent_ctor(&actordialogueevent, TESObjectREFR_GetCurrentLocation(pActor), pActor, sptargetActor);
                BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSDialogueEvent_uiIndex, &actordialogueevent);
                fEventWaitTimer = fAISocialTimerToWaitForEvent_uValue_str;
                WaitForDialogue(sptargetActor);
            } else {
                fEventWaitTimer -= appTimer_fDelta;
                if (!(fEventWaitTimer > 0.0f))
                    BGSProcessContext_SetNodeFailed(&arContext);
            }
        }
    } else {
        BGSProcessContext_SetNodeFailed(&arContext);
    }
}
