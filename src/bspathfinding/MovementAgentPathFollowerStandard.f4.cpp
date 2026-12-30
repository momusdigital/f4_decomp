// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "IMovementInterface.h"
#include <xmmintrin.h>
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementPlayIdleResult.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementSetPathFollowing.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/MovementPlannerUpdateDataSmallDelta.h"
#include "shared/RefCountedObject.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/MovementAgent.h"
#include "shared/NoOpPreviousValueFunctor.h"

// @f4 0x142504a60  bspathfinding/MovementAgentPathFollowerStandard.cpp:497
namespace ns_MovementAgentPathFollowerStandard_UpdateSmallDelta_MovementPlannerUpdateDataSmallDelta {
// MovementAgentPathFollowerStandard::UpdateSmallDelta: per-frame path following update.
// Locks the agent, projects the actor onto the path, then steps the path follower
// state machine until the current state stays active or a terminal state is reached.

class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiPoint3A {
public:
    __m128 v;
    NiPoint3A& operator=(const NiPoint3A& o) { v = o.v; return *this; }
};

extern NiPoint3 NiPoint3_ZERO;
extern bool bShouldTurnBackToPathDuringFollowS_uValue_str;
extern float real_7f7fffff;
extern float fShortPathRadiusMult_uValue_str;
extern uint32_t uiMaxFailedUpdatesWaitingForPath_uValue_str;


class BSAutoWriteLock {
public:
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pObject;
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    void Reset()
    {
        T* p = pObject;
        if (p) {
            pObject = 0;
            if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, iFirstLoadedVirtualNodeIndex, unk90, unk98, unka0, fGoalRadius, unkb0, unkb8;
    float fSpeed;
    uint32_t ActorAttributes_fHeight;
    uint64_t unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    bool bShouldMotionCorrectStartIdle;
    bool bPathInterrupted;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t uiSegmentCount;
    uint32_t unk84;
    uint32_t iFirstLoadedVirtualNodeIndex;
    uint32_t uiCurrentSegment;
    uint64_t unk90, unk98;
    uint32_t uiNodeCount;
    uint32_t unka4;
    uint32_t fGoalRadius;
    bool bInterrupted;
    void FindClosestPointOnPathXY(const NiPoint3A& arLocation, float afStart, float& arParameter, NiPoint3A& arPoint) const;
    void FindClosestPointOnPath(const NiPoint3A& arLocation, float afStart, float& arParameter, NiPoint3A& arPoint) const;
};

typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSPathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> BSPathingSolutionPtr;

struct IMovementState {
    virtual void Unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void GetLocation(NiPoint3A& arLocation) const;
    bool IsCharacterStateGroundBased() const;
    bool CanStrafe() const;
    bool RequestedMoving() const;
};

class IMovementControllerRegisterInterface;

struct PathFollowerStateUpdateData {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    PathFollowerStateUpdateData(const BSPathingRequestPtr& arRequest, const BSPathingSolutionPtr& arPath,
        const IMovementState& arState, IMovementControllerRegisterInterface* apRegister,
        const NiPoint3A& arPointOnPath, float afParameter, float afDistanceToStoppingPoint, float afTimeDelta);
    ~PathFollowerStateUpdateData();
};

struct MovementTweenerAgentOutputData {
    NiPoint3 Translation;
    NiPoint3 Rotation;
    uint64_t unk18;
    void Reset() { Translation = NiPoint3_ZERO; Rotation = NiPoint3_ZERO; }
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
    float fTranslationWeight;
    uint32_t unk04;
    uint64_t unk08;
    NiPoint3A TranslationAngle;
};

class IPathFollowerState {
public:
    virtual void Unk00();
    virtual int Update(const PathFollowerStateUpdateData& arData, MovementPlannerAgentReturnDataSmallDelta& arRetData,
        MovementTweenerAgentOutputData& arTweenerOutput);
};

class PathFollowerStatePlayIdle : public IPathFollowerState {
public:
    uint64_t unk08, unk10;
};

class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20;
};

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20, unk28;
};

class PathFollowerStateShortcut : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20;
    bool UpdateCanShortcut(const PathFollowerStateUpdateData& arData);
};

class CheckParameterReachedFunctor {
public:
    virtual void Unk00();
    virtual bool Check(const PathFollowerStateUpdateData& arData);
    float fParameter;
};

class CheckGoalReachedFunctor {
public:
    virtual void Unk00();
    virtual bool Check(const PathFollowerStateUpdateData& arData);
    float fParameter;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    IMovementState* pState;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
    virtual void GetPlannerAgentType();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
        MovementPlannerAgentReturnDataSmallDelta& arRetData) = 0;
};

class IMovementPathManagerAgent {
public:
    virtual void Unk00();
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath();
    virtual void PathManagerUpdate();
    virtual void AddRestrictionsForRepath();
    virtual void OnPathComplete();
    virtual void ClearPath();
};

class IMovementQueryPathFollowing {
public:
    virtual void Unk00(); virtual void QLastGoalReached(); virtual void QLastPathInterrupted(); virtual void QCurrentPathParameter();
    virtual void IsPathing(); virtual void IsMoving(); virtual void GetCurrentRequest(); virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius(); virtual void GetDistanceToCurrentGoal(); virtual void HasCurrentGoalAngle(); virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection(); virtual void CalculateMaximumSpeedToFollowPath(); virtual void Unk14(); virtual void Unk15();
    virtual void FindClosestPointOnPath(); virtual void GetDistanceToParameter();
    virtual bool GetDistanceToStoppingPoint(float& arDistance) const;
};

class IMovementSetPathFollowing { public: virtual void Unk00(); };
class IMovementPlayIdleResult { public: virtual void Unk00(); };
class IMovementHandlerAgent { public: virtual void Unk00(); };
class IMovementTweenerAgent { public: virtual void Unk00(); };

class PathIdleData;
class NiNode;
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing,
    public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    enum PATH_FOLLOWER_STATE {
        kState0, kState1, kState2, kState3, kState4, kState5, kState6, kState7, kState8, kState9,
        kState10, kState11, kState12, kState13, kState14, kState15, kState16, kState17
    };
    enum CANNED_TURN_STATE { kCannedTurnNone };

    PathFollowerStatePlayIdle PlayIdleState;
    PathFollowerStateTurnToAngle TurnToAngleState;
    PathFollowerStateFollowPathToParameter FollowPathToParameterState;
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    PathFollowerStateShortcut ShortcutState;
    CheckParameterReachedFunctor ParameterReachedFunctor;
    CheckGoalReachedFunctor GoalReachedFunctor;
    uint64_t StoppedMovingFunctor;
    MovementTweenerAgentOutputData TweenerOutput;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    uint32_t MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSPathingRequestPtr spRequest;
    BSPathingSolutionPtr spPath;
    PathIdleData* spStoredIdle;
    NiNode* spPathDebugGeometry;
    NiNode* spCurrentStateDebugGeometry;
    IPathFollowerState* pCurrentState;
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    uint32_t uiNextNodeWithAction;
    uint32_t uiPathWaitForUpdateFrameCount;
    CANNED_TURN_STATE eCannedTurnState;
    bool bNextActionNormalized;

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
        MovementPlannerAgentReturnDataSmallDelta& arRetData);

private:
    void PlayActionAtLastNode(const PathFollowerStateUpdateData& arData) { PlayActionAtNode(arData, spPath->uiNodeCount - 1); }
    void StartShortcutState() { eState = kState15; pCurrentState = &ShortcutState; }
    void SetState(PATH_FOLLOWER_STATE aeState, IPathFollowerState* apState) { eState = aeState; pCurrentState = apState; }
    bool HasActionNodeBeforeEnd() const { return spPath && uiNextNodeWithAction < spPath->uiNodeCount - 1; }
    void StartRotatingTowardsGoal();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& arData);
    void StartMovingTowardsIdlePoint(const PathFollowerStateUpdateData& arData, bool abEndIdle);
    void StartMovingTowardsGoal(const PathFollowerStateUpdateData& arData);
    void StartLoadedPathCompleteState();
    void StartWaitingForFullStopState();
    void StartPlayStartIdleState(const PathFollowerStateUpdateData& arData);
    bool EndIdleIsValid();
    void StartPlayEndIdleState(const PathFollowerStateUpdateData& arData);
    void StartRotateTowardsPathState(const PathFollowerStateUpdateData& arData);
    void StartRotateDuringPathState(const PathFollowerStateUpdateData& arData);
    void StartPathInterruptedState();
    void StartWaitForPathUpdateState();
    void StartMovingOnPathAfterRotation();
    bool PickPathEndIdle();
    bool PickPathStartIdle();
    bool ShouldRotateTowardsMovementVector(const PathFollowerStateUpdateData* apData, bool& arViaLocomotion, bool& arViaIdle) const;
    bool ShouldRotateAtGoal() const;
    float GetCurrentNormalizedSpeedAtGoal() const;
    void PrepareActionAtNode(const PathFollowerStateUpdateData& arData, unsigned int auiNode);
    void PlayActionAtNode(const PathFollowerStateUpdateData& arData, unsigned int auiNode);
    void SetNextActionParameter();
    void FlushStoredIdle();
};

// src: PC_PDB_2019 0x142504a60
void MovementAgentPathFollowerStandard::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
    MovementPlannerAgentReturnDataSmallDelta& arRetData)
{
    BSAutoWriteLock guard(Lock);
    TweenerOutput.Reset();
    if (spRequest && spPath && spPath->uiNodeCount) {
        NiPoint3A location;
        pState->GetLocation(location);
        if (pState->IsCharacterStateGroundBased()) {
            spPath->FindClosestPointOnPathXY(location, fLastParameter, fLastParameter, LastPointOnPath);
        } else {
            spPath->FindClosestPointOnPath(location, fLastParameter, fLastParameter, LastPointOnPath);
        }
        float maxParameter = (float)(spPath->uiNodeCount - 1);
        if (!(maxParameter >= fLastParameter)) {
            fLastParameter = maxParameter;
        }
        float distanceToStoppingPoint = real_7f7fffff;
        GetDistanceToStoppingPoint(distanceToStoppingPoint);
        PathFollowerStateUpdateData stateUpdateData(spRequest, spPath, *pState, pRegisterInterface, LastPointOnPath,
            fLastParameter, distanceToStoppingPoint, arUpdateData.fTimeDelta);
        if (bShouldTurnBackToPathDuringFollowS_uValue_str && (eState == kState4 || eState == kState13)) {
            bool ballowRotationViaLocomotion;
            bool bunusedAllowViaIdle;
            if (ShouldRotateTowardsMovementVector(&stateUpdateData, ballowRotationViaLocomotion, bunusedAllowViaIdle)
                && distanceToStoppingPoint >= fShortPathRadiusMult_uValue_str * spRequest->fSpeed) {
                StartRotateDuringPathState(stateUpdateData);
            }
        }
        bool running = true;
        do {
            if (pCurrentState) {
                int result = pCurrentState->Update(stateUpdateData, arRetData, TweenerOutput);
                if (result == 0) {
                    if ((eState == kState4 || eState == kState13) && ShortcutState.UpdateCanShortcut(stateUpdateData)) {
                        StartShortcutState();
                    }
                    break;
                }
                if (result != 1) {
                    break;
                }
            }
            switch (eState) {
            case kState1:
                GoalReachedFunctor.fParameter = fPointOnRadiusParameter;
                if (GoalReachedFunctor.Check(stateUpdateData)) {
                    if (ShouldRotateAtGoal()) {
                        StartRotatingTowardsGoal();
                    } else {
                        StartLoadedPathCompleteState();
                    }
                } else {
                    float fdistanceToStoppingPoint = 0.0f;
                    if (pState->CanStrafe() && GetDistanceToStoppingPoint(fdistanceToStoppingPoint)
                        && !(fdistanceToStoppingPoint >= fShortPathRadiusMult_uValue_str * spRequest->fSpeed)) {
                        if (PickPathEndIdle()) {
                            StartMovingTowardsIdlePoint(stateUpdateData, true);
                        } else {
                            StartMovingTowardsGoal(stateUpdateData);
                        }
                    } else {
                        bool ballowRotationViaLocomotion = true;
                        bool ballowRotationViaIdle = true;
                        if ((!pState->RequestedMoving()
                                && ShouldRotateTowardsMovementVector(0, ballowRotationViaLocomotion, ballowRotationViaIdle))
                            || spRequest->bPathInterrupted) {
                            if ((ballowRotationViaIdle || spRequest->bPathInterrupted) && PickPathStartIdle()) {
                                if (eCannedTurnState == kCannedTurnNone) {
                                    StartPlayStartIdleState(stateUpdateData);
                                } else {
                                    SetState(kState14, 0);
                                }
                            } else if (spRequest->bPathInterrupted) {
                                eState = kState9;
                                spRequest.Reset();
                                spPath = 0;
                                fLastParameter = 0.0f;
                                FlushStoredIdle();
                            } else if (ballowRotationViaLocomotion) {
                                StartRotateTowardsPathState(stateUpdateData);
                            } else {
                                StartMovingTowardsHalfwayPoint(stateUpdateData);
                            }
                        } else {
                            StartMovingTowardsHalfwayPoint(stateUpdateData);
                        }
                    }
                }
                break;
            case kState14:
                if (eCannedTurnState != kCannedTurnNone) {
                    running = false;
                    break;
                }
                StartPlayStartIdleState(stateUpdateData);
                break;
            case kState2:
                FlushStoredIdle();
                if (spRequest->bPathInterrupted) {
                    spRequest->bPathInterrupted = false;
                    SetState(kState1, 0);
                    break;
                }
            case kState3:
                StartMovingTowardsHalfwayPoint(stateUpdateData);
                break;
            case kState4:
                PrepareActionAtNode(stateUpdateData, uiNextNodeWithAction);
                if (HasActionNodeBeforeEnd()) {
                    StartMovingTowardsIdlePoint(stateUpdateData, false);
                } else if (!PickPathEndIdle()) {
                    StartMovingTowardsGoal(stateUpdateData);
                } else {
                    StartMovingTowardsIdlePoint(stateUpdateData, true);
                }
                break;
            case kState16:
            case kState17:
                StartMovingOnPathAfterRotation();
                break;
            case kState6:
                FlushStoredIdle();
            case kState13:
            case kState15:
                if (HasActionNodeBeforeEnd()) {
                    PlayActionAtNode(stateUpdateData, uiNextNodeWithAction);
                    SetNextActionParameter();
                    StartMovingTowardsHalfwayPoint(stateUpdateData);
                } else if (EndIdleIsValid()) {
                    StartPlayEndIdleState(stateUpdateData);
                } else if (ShouldRotateAtGoal()) {
                    StartRotatingTowardsGoal();
                } else if (GetCurrentNormalizedSpeedAtGoal() > 0.0f) {
                    StartLoadedPathCompleteState();
                } else {
                    StartWaitingForFullStopState();
                }
                break;
            case kState8:
                StartLoadedPathCompleteState();
                break;
            case kState7:
                StartWaitingForFullStopState();
                break;
            case kState10:
                PlayActionAtLastNode(stateUpdateData);
                if (spPath->bInterrupted) {
                    StartPathInterruptedState();
                } else if (spPath->uiCurrentSegment == spPath->uiSegmentCount - 1) {
                    SetState(kState12, 0);
                } else {
                    StartWaitForPathUpdateState();
                }
                break;
            case kState0:
            case kState9:
            case kState11:
            case kState12:
                running = false;
                break;
            }
        } while (running);
        if (!(arRetData.fTranslationWeight <= 0.0f)) {
            LastMovementEuler = arRetData.TranslationAngle;
        }
        uiPathWaitForUpdateFrameCount = 0;
    } else if (spRequest && spPath && spPath->uiNodeCount == 0) {
        if (++uiPathWaitForUpdateFrameCount > uiMaxFailedUpdatesWaitingForPath_uValue_str) {
            uiPathWaitForUpdateFrameCount = 0;
            ClearPath();
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_UpdateSmallDelta_MovementPlannerUpdateDataSmallDelta

// @f4 0x142505860  bspathfinding/MovementAgentPathFollowerStandard.cpp:1335
namespace ns_MovementAgentPathFollowerStandard_ClearPath {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Holds a write lock for its lifetime.  src: PC_PDB_2019 (class name)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};


// src: PC_PDB_2019 (class name)
class Container {
public:
    // src: PC_PDB_2019 0x14249c4f0
    ~Container();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;
};

// An owning pointer to an intrusively reference-counted object.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

// src: PC_PDB_2019 (class name)
class MovementAgent {
public:
    virtual ~MovementAgent();

    uint64_t unk08;
    uint64_t pMovementState;
};

// src: PC_PDB_2019 (class name)
class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

// src: PC_PDB_2019 (class name)
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
    virtual void ClearPath();

private:
    void FlushStoredIdle();

public:
    uint64_t unk050;
    uint64_t PlayIdleState_spIdleData_pPtr;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t FollowPathToParameterState_pEndReachedFunctor;
    uint64_t FollowPathToParameterState_spAnimationAtEndParameter_pPtr;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t KeepLastDirectionState_pCheckEndReachedFunctor;
    uint64_t unk100;
    uint64_t ShortcutState_hCastResult_ullData;
    uint64_t ShortcutState_spCastShape_m_pntr;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t StoppedMovingFunctor;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint32_t fLastParameter;
    uint32_t MyID;
    uint64_t pRegisterInterface;
    BSReadWriteLock pathLock;
    int32_t state;
    uint32_t unk1AC;
    BSTSmartPointer<RefCountedObject> unk1B0;
    BSTSmartPointer<Container> unk1B8;
};

// src: PC_PDB_2019 0x142505860
void MovementAgentPathFollowerStandard::ClearPath()
{
    BSAutoWriteLock guard(&pathLock);
    unk1B0.reset();
    unk1B8.reset();
    fLastParameter = 0;
    switch (state) {
    case 0:
    case 5:
    case 9:
        return;
    case 2:
    case 6:
    case 13:
    case 14:
        FlushStoredIdle();
        // falls through
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 15:
    case 16:
    case 17:
        state = 9;
        break;
    case 12:
        state = 0;
        break;
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_ClearPath

// @f4 0x142505c60  bspathfinding/MovementAgentPathFollowerStandard.cpp:1508
namespace ns_MovementAgentPathFollowerStandard_GetCurrentPath {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* source, void* destination);

struct MovementAgentPathFollowerStandard {
    uint8_t unk00[0x178];
    uint8_t lock[0x18];
    uint8_t unk190[0x8];
};

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool MovementAgentPathFollowerStandard_GetCurrentPath(MovementAgentPathFollowerStandard* self, void* aspRetPath)
{
    ReadGuard guard(self->lock);
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(aspRetPath, self->unk190);
    return *(void**)self->unk190 != 0;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentPath

// @f4 0x142505cd0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1519
namespace ns_MovementAgentPathFollowerStandard_GetCurrentGoalAndRadius {
// src: PC_PDB_2019 0x142505cd0 (function name, declaration and parameters)
// src: PDB 1.10.155 (class, enumeration, member, method and parameter names and layouts of the stand-in types)

class BSFixedString;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class MovementMessage;
struct PathFollowerStateUpdateData;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the class template, from its instance, the getPtr accessor and the smart pointer member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};


// src: PDB 1.10.155 (the read-lock policy, its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor and the element access)
template <class T, class TAllocator>
class BSTArray
{
public:
    unsigned int QSize() const { return iSize; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(pBuffer)[auiIndex]; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unknown00c;
    unsigned int iSize;
    unsigned int unknown014;
};

class BSTArrayHeapAllocator;

// src: PDB 1.10.155 (the class, its members, the size)
class BSNavmeshInfo;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    uint8_t unknown00c[4];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<class BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[4];
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingNode
{
public:
    bool IsTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    uint8_t unknown044[4];
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor; the size, 0x80)
template <class T>
class BSTSmallArray
{
public:
    unsigned int QSize() const { return iSize; }

    uint8_t unknown000[0x78];
    unsigned int iSize;
    uint8_t unknown07c[4];
};

class BSVirtualPathingNode;

// src: PDB 1.10.155 (the class, its members, the size, the methods used)
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;
    float ComputeDistanceBetweenParameters(float afFirstParameter, float afSecondParameter) const;
    const BSPathingNode* GetLastNode() const
    {
        return CurrentPathingNodes.QSize() != 0 ? &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1] : 0;
    }

    uint8_t unknown000[0x8];
    BSTSmallArray<BSVirtualPathingNode> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unknown0ae[2];
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingRequest
{
public:
    uint8_t unknown000[0x48];
    BSPathingGoal Goal;
    uint8_t unknown098[0xa8];
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    uint8_t unknown008[0x10];
};

struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
};

struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing
{
public:
    struct INodeVisitor;

    virtual ~IMovementQueryPathFollowing();
    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent, float& arParameter) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const;
    virtual bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const;

    struct INodeVisitor
    {
        virtual ~INodeVisitor();
        virtual BSContainer::ForEachResult operator()(const BSPathingNode& arNode, float afParameter, float afDistance);
    };
};

struct IMovementSetPathFollowing
{
    virtual ~IMovementSetPathFollowing();
};

struct IMovementPlayIdleResult
{
    virtual ~IMovementPlayIdleResult();
};

struct IMovementHandlerAgent
{
    virtual ~IMovementHandlerAgent();
};

struct IMovementTweenerAgent
{
    virtual ~IMovementTweenerAgent();
};

// src: PC_PDB_2019 0x142506540; src: PDB 1.10.155 (the class, the enumeration, its members, the size)
class IMovementControllerRegisterInterface;
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent, public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing, public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    enum PATH_FOLLOWER_STATE
    {
        IDLE = 0,
        PATH_START = 1,
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17
    };

    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent, float& arParameter) const;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const;

    uint8_t unknown050[0x140];
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    uint8_t unknown1ac[4];
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;

    // src: reasoned (an inline check of the path and its node count; the bytes keep its pointer apart from the later use)
    bool HasPathNodes() const { return spPath.GetPtr() && spPath->CurrentPathingNodes.QSize() != 0; }
    uint8_t unknown1c0[0x40];
};

// src: PC_PDB_2019 0x142505cd0
bool MovementAgentPathFollowerStandard::GetCurrentGoalAndRadius(NiPoint3& arRetGoal, float& arfRetRadius) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    bool bResult = false;
    if ((eState == PATH_START || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
         eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
         eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
         eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
        HasPathNodes())
    {
        const BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bIncompletePath ||
                          spPath->iLastLoadedVirtualNodeIndex !=
                              static_cast<int>(spPath->VirtualPathingNodes.QSize()) - 1 ||
                          pLastNode->IsTeleportDoorNode() || spPath->bRequestGoalUnused ||
                          (spRequest->Goal.Location.uiFlags & 2u) > 0u))
        {
            arRetGoal = pLastNode->Location.Location;
            arfRetRadius = 10.0f;
        }
        else
        {
            const BSPathingRequest* pRequest = spRequest.GetPtr();
            const BSPathingSolution* pPath = spPath.GetPtr();
            arRetGoal = pRequest->Goal.Location.Location;
            arfRetRadius = pPath->fGoalRadius >= 0.0f ? pPath->fGoalRadius : pRequest->Goal.fGoalRadius;
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentGoalAndRadius

// @f4 0x142505e40  bspathfinding/MovementAgentPathFollowerStandard.cpp:1634
namespace ns_MovementAgentPathFollowerStandard_HasCurrentGoalAngle {


struct BSPathingNode {
    bool IsTeleportDoorNode() const;

    uint64_t data[9];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    const T* data() const { return static_cast<const T*>(Allocator::data); }
    const T& operator[](uint32_t index) const { return data()[index]; }
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const {
        uint32_t count = Nodes.size();
        if (count == 0) {
            return 0;
        }
        return &Nodes[count - 1];
    }

    uint64_t pad00[16];
    uint32_t uiSimplePathCount;
    uint32_t pad84;
    uint32_t pad88;
    uint32_t uiCurrentNodeIndex;
    BSTArray<BSPathingNode> Nodes;
    uint32_t padA8;
    bool bHasGoalAngle;
};

class BSPathingRequest {
public:
    bool HasGoalAngle() const {
        return (ucFlags & 0x0c) != 0;
    }

    uint8_t pad00[0x83];
    uint8_t ucFlags;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
};


class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool HasCurrentGoalAngle() const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent,
      public IMovementPlannerAgent,
      public IMovementPathManagerAgent,
      public IMovementQueryPathFollowing,
      public IMovementSetPathFollowing,
      public IMovementPlayIdleResult,
      public IMovementHandlerAgent,
      public IMovementTweenerAgent {
public:
    enum PATH_FOLLOWER_STATE {
        kState0 = 0,
        kState1 = 1,
        kState2 = 2,
        kState3 = 3,
        kState4 = 4,
        kState5 = 5,
        kState6 = 6,
        kState7 = 7,
        kState8 = 8,
        kState9 = 9,
        kState10 = 10,
        kState11 = 11,
        kState12 = 12,
        kState13 = 13,
        kState14 = 14,
        kState15 = 15,
        kState16 = 16,
        kState17 = 17
    };

    virtual bool HasCurrentGoalAngle() const;

    static bool IsFollowingPathState(PATH_FOLLOWER_STATE state) {
        return state == kState1 || state == kState2 || state == kState3 || state == kState4 ||
               state == kState6 || state == kState7 || state == kState8 || state == kState13 ||
               state == kState15 || state == kState16 || state == kState17;
    }

    bool HasCurrentPath() const {
        return IsFollowingPathState(eState) && spPath && !spPath->Nodes.empty();
    }

    uint64_t statesAndFunctors[41];
    void* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};

// src: PC_PDB_2019 0x142505e40
bool MovementAgentPathFollowerStandard::HasCurrentGoalAngle() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(Lock);

    bool bHasGoalAngle = false;
    if (HasCurrentPath()) {
        const BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bHasGoalAngle || (spPath->uiCurrentNodeIndex != spPath->uiSimplePathCount - 1 && pLastNode->IsTeleportDoorNode()))) {
            bHasGoalAngle = true;
        } else {
            bHasGoalAngle = false;
        }
    }
    if (!bHasGoalAngle && spRequest) {
        bHasGoalAngle = spRequest->HasGoalAngle();
    }
    return bHasGoalAngle;
}
}   // namespace ns_MovementAgentPathFollowerStandard_HasCurrentGoalAngle

// @f4 0x142505ff0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1706
namespace ns_MovementAgentPathFollowerStandard_CalculateAnticipatedLocationAndDirection {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void BSPathingSolution_ComputeApproxLocationForDistance(const void*, float, float, float&, void*);
bool BSPathingSolution_FindTangentOnPath(const void*, float, void*);
}


struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct IMovementState {
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float GetSpeed();
};

struct PathingData {
    uint8_t m00[0xa0];
    uint32_t sizeA0;
};

struct PathingOwner {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    PathingData* path190;
    IMovementState* GetSpeedProvider() const { return *(IMovementState* const*)((const char*)this - 0x18); }
};

// src: PC_PDB_2019 0x142505ff0
bool LocalFn(const PathingOwner* self, float afTime, void* arRetPoint, void* arRetDirection) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    bool res = false;
    uint32_t s = self->state180;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && self->path190 && self->path190->sizeA0) {
        float d = self->GetSpeedProvider()->GetSpeed() * afTime;
        float dist = self->dist168;
        BSPathingSolution_ComputeApproxLocationForDistance(self->path190, dist, d, dist, arRetPoint);
        res = BSPathingSolution_FindTangentOnPath(self->path190, dist, arRetDirection);
    }
    return res;
}
}   // namespace ns_MovementAgentPathFollowerStandard_CalculateAnticipatedLocationAndDirection

// @f4 0x142506540  bspathfinding/MovementAgentPathFollowerStandard.cpp:1764
namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath_2 {
class BSPathingRequest;


template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 0x14249df60, 0x14249e0b0
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    BSTArrayHeapAllocator CurrentPathingNodesAllocator;
    BSTArrayBase CurrentPathingNodesBase;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    uint64_t unk08;
    uint64_t pMovementState;
};

struct IMovementPlannerAgent : public IMovementInterface
{
};

struct IMovementPathManagerAgent : public IMovementInterface
{
};

class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                 float& arParameter) const;
};

struct IMovementSetPathFollowing : public IMovementInterface
{
};

class IMovementPlayIdleResult : public IMovementInterface
{
};

struct IMovementHandlerAgent : public IMovementInterface
{
};

struct IMovementTweenerAgent : public IMovementInterface
{
};

// src: PC_PDB_2019 0x142506540
class IMovementControllerRegisterInterface;
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent
{
public:
    enum PATH_FOLLOWER_STATE
    {
        IDLE = 0,
        PATH_START = 1,
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17
    };

    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                 float& arParameter) const;

    bool HasValidPath() const
    {
        return (eState == PATH_START || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
                eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
                eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
                eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
               spPath != 0 && spPath->CurrentPathingNodesBase.size != 0;
    }

    uint64_t unk050;
    uint64_t PlayIdleState_spIdleData_pPtr;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t FollowPathToParameterState_pEndReachedFunctor;
    uint64_t FollowPathToParameterState_spAnimationAtEndParameter_pPtr;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t KeepLastDirectionState_pCheckEndReachedFunctor;
    uint64_t unk100;
    uint64_t ShortcutState_hCastResult_ullData;
    uint64_t ShortcutState_spCastShape_m_pntr;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t StoppedMovingFunctor;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
};

// src: PC_PDB_2019 0x142506540
bool MovementAgentPathFollowerStandard::FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                                        float& arParameter) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    bool bResult = false;
    if (HasValidPath())
    {
        bResult = spPath->FindPointOnPath(fLastParameter, afDistance, true, arParameter, arRetPoint, 1.0f) &&
                  spPath->FindTangentOnPath(arParameter, arRetTangent);
    }
    return bResult;
}
}   // namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath_2

// @f4 0x142506640  bspathfinding/MovementAgentPathFollowerStandard.cpp:1790
namespace ns_MovementAgentPathFollowerStandard_FindClosestPointOnPath {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class IMovementState {
public:
    bool IsCharacterStateGroundBased() const;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    char agentContext[8];
    IMovementState* movementState;
};

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool FindClosestPointOnPath(const NiPoint3A& position, float& parameter,
                                        NiPoint3A& closestPoint, NiPoint3A& direction) const = 0;
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != 0; }
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

private:
    T* pointer;
};

class BSPathingNode;

class BSPathingSolution {
public:
    void FindClosestPointOnPath(const NiPoint3& position, float startParameter, float& parameter,
                       NiPoint3& closestPoint);
    void FindClosestPointOnPathXY(const NiPoint3& position, float startParameter, float& parameter,
                       NiPoint3& closestPoint);

    char pathData[0x90];
    BSTArray<BSPathingNode> detailedPath;
};

class BSPathingRequest {
public:
    char requestData[0xc0];
    float pathRadius;
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& solution,
                                            const NiPoint3A& offsetToPath, float pathRadius,
                                            float parameter, const NiPoint3A& closestPoint,
                                            NiPoint3A& direction);
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
    bool FindClosestPointOnPath(const NiPoint3A& position, float& parameter,
                                NiPoint3A& closestPoint, NiPoint3A& direction) const override;

private:
    enum PathState {
        StartingPath = 1,
        PlayingStartIdle = 2,
        RotatingTowardsPath = 3,
        MovingTowardsHalfwayPoint = 4,
        PlayingEndIdle = 6,
        RotatingTowardsGoal = 7,
        WaitingForFullStop = 8,
        MovingTowardsGoal = 13,
        TakingShortcut = 15,
        RotatingTowardsHalfwayPoint = 16,
        RotatingDuringFinalApproach = 17
    };

    char pathFollowerStates[0x140];
    float currentPathParameter;
    char goalData[0xc];
    mutable BSReadWriteLock pathLock;
    PathState pathState;
    BSTSmartPointer<BSPathingRequest> pathRequest;
    BSTSmartPointer<BSPathingSolution> pathSolution;
};

// src: PC_PDB_2019 0x142506640
bool MovementAgentPathFollowerStandard::FindClosestPointOnPath(const NiPoint3A& arLocation,
                                                               float& arfRetPointOnPathParameter,
                                                               NiPoint3A& arRetPointOnPath,
                                                               NiPoint3A& arRetTangent) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pathLock);
    const bool followsPath =
        pathState == StartingPath || pathState == PlayingStartIdle ||
        pathState == RotatingTowardsPath || pathState == MovingTowardsHalfwayPoint ||
        pathState == PlayingEndIdle || pathState == RotatingTowardsGoal ||
        pathState == WaitingForFullStop || pathState == MovingTowardsGoal ||
        pathState == TakingShortcut || pathState == RotatingTowardsHalfwayPoint ||
        pathState == RotatingDuringFinalApproach;
    if (!followsPath || !pathSolution || !pathSolution->detailedPath.size) {
        return false;
    }

    arfRetPointOnPathParameter = currentPathParameter;
    const bool groundBased = movementState->IsCharacterStateGroundBased();
    if (groundBased) {
        pathSolution->FindClosestPointOnPathXY(arLocation, currentPathParameter, arfRetPointOnPathParameter, arRetPointOnPath);
    } else {
        pathSolution->FindClosestPointOnPath(arLocation, currentPathParameter, arfRetPointOnPathParameter, arRetPointOnPath);
    }

    NiPoint3A deltaToPath;
    _mm_store_ps(&deltaToPath.x, _mm_sub_ps(_mm_load_ps(&arRetPointOnPath.x), _mm_load_ps(&arLocation.x)));
    if (groundBased) {
        deltaToPath.z = 0.0f;
    }
    const float pathRadius = pathRequest->pathRadius;
    return PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
        *pathSolution, deltaToPath, pathRadius, arfRetPointOnPathParameter, arRetPointOnPath, arRetTangent);
}
}   // namespace ns_MovementAgentPathFollowerStandard_FindClosestPointOnPath

// @f4 0x142507460  bspathfinding/MovementAgentPathFollowerStandard.cpp:2485
namespace ns_MovementAgentPathFollowerStandard_LoadGame {
class BSPathingRequest;
class BSPathingSolution {
public:
  bool IsValid() const throw();
};
class IMovementPlayIdleResult {
public:
  virtual ~IMovementPlayIdleResult() throw();
  virtual void OnIdleResult();
  virtual unsigned AddRef() = 0;
  virtual unsigned Release() = 0;
};
struct PlayIdlePtr {
  IMovementPlayIdleResult *ptr;
  PlayIdlePtr(IMovementPlayIdleResult *p) : ptr(p) {
    if (p)
      p->AddRef();
  }
  ~PlayIdlePtr() throw() {
    IMovementPlayIdleResult *p = ptr;
    if (p && !p->Release())
      delete p;
  }
};
class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadInt(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUShort(unsigned short &) = 0;
  virtual void ReadChar(char &) = 0;
  virtual void ReadByte(unsigned char &) = 0;
  virtual void ReadString(void *) = 0;
  virtual void ReadBool(bool &) = 0;
  virtual void ReadLocation(void *) = 0;
  virtual void ReadNode(void *) = 0;
  virtual void ReadRequest(BSPathingRequest *&) = 0;
  virtual void ReadSolution(BSPathingSolution *&) = 0;
  virtual void ReadIdleResult(PlayIdlePtr &) = 0;
  virtual void ReadAction(void *) = 0;
  virtual void ReadSpeed(void *) = 0;
  virtual void ReadParameter(void *) = 0;
  virtual unsigned GetVersion() const = 0;
  template <class T> void ReadEnum(T &e) {
    unsigned raw;
    ReadUnsigned(raw);
    e = static_cast<T>(raw);
  }
};
struct MovementPoint {
  float x, y, z;
  void Read(BSPathingStreamRead &s) {
    s.ReadFloat(x);
    s.ReadFloat(y);
    s.ReadFloat(z);
  }
};
struct NiPoint3A : MovementPoint {
  float w;
};
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
class PathIdleData {
public:
  long refCount;
  char idleData[396];
  PathIdleData() throw();
  void Read(BSPathingStreamRead &) throw();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData *) throw();
struct StoredIdle {
  PathIdleData *ptr;
  void operator=(PathIdleData *p) {
    PathIdleData *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
    }
  }
};
struct IdleController {
  struct Methods {
    void *methods[5];
    void (*ClearIdle)(IdleController *);
  } *methods;
};
struct IMovementControllerRegisterInterface {
  struct Methods {
    void *methods[3];
    IdleController *(*GetInterface)(IMovementControllerRegisterInterface *,
                                    const void *);
  } *methods;
};
extern const char IMovementSelectIdle_TypeString[];
class BSScrapArrayAllocator {
public:
  void *pScrapHeap, *pBuffer;
  unsigned uiAllocSize;
  void Deallocate() throw();
};
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct Mapper;
extern void ICheckEndReachedFunctorMapper_dtor(Mapper *) throw();
extern const void *CheckEndReachedFunctorMapper_vftable[];
struct Mapper {
  const void **table;
  struct Mapping : BSScrapArrayAllocator, BSTArrayBase {
  } entries;
  Mapper(const void *, const void *, const void *) throw();
  ~Mapper() throw() {
    table = CheckEndReachedFunctorMapper_vftable;
    if (entries.pBuffer) {
      entries.Deallocate();
      entries.size = 0;
    }
    BSTArrayBase_dtor(&entries);
    ICheckEndReachedFunctorMapper_dtor(this);
  }
};
struct IPathFollowerState {
  struct Methods {
    void *other[3];
    void (*LoadGame)(IPathFollowerState *, BSPathingStreamRead &, Mapper &);
  } *methods;
  void LoadGame(BSPathingStreamRead &stream, Mapper &mapper) {
    methods->LoadGame(this, stream, mapper);
  }
};
template <unsigned N> struct FollowerState : IPathFollowerState {
  char stateData[N - 8];
};
struct EndFunctor {
  struct Methods {
    void *other[3];
    void (*LoadGame)(EndFunctor *, BSPathingStreamRead &);
  } *methods;
  void LoadGame(BSPathingStreamRead &stream) {
    methods->LoadGame(this, stream);
  }
};
struct MovementAgent {
  virtual void LoadGame(BSPathingStreamRead &);
  char agentData[16];
};
struct IMovementPlannerAgent {
  virtual ~IMovementPlannerAgent();
};
struct IMovementPathManagerAgent {
  virtual ~IMovementPathManagerAgent();
  virtual void path1();
  virtual void path2();
  virtual void path3();
  virtual void path4();
  virtual void path5();
  virtual void InvalidatePath() = 0;
};
struct IMovementQueryPathFollowing {
  virtual ~IMovementQueryPathFollowing();
};
struct IMovementSetPathFollowing {
  virtual ~IMovementSetPathFollowing();
};
struct IMovementHandlerAgent {
  virtual ~IMovementHandlerAgent();
};
struct IMovementTweenerAgent {
  virtual ~IMovementTweenerAgent();
};
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
  FollowerState<24> PlayIdleState;
  FollowerState<40> TurnToAngleState;
  FollowerState<64> FollowPathToParameterState;
  FollowerState<48> KeepLastDirectionState;
  FollowerState<40> ShortcutState;
  EndFunctor ParameterReachedFunctor;
  void *parameterData;
  EndFunctor GoalReachedFunctor;
  void *goalData;
  EndFunctor StoppedMovingFunctor;
  struct {
    MovementPoint movement, rotation;
    char status[8];
  } TweenerOutput;
  NiPoint3A LastMovementEuler, LastPointOnPath;
  float fLastParameter;
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  unsigned __int64 Lock;
  enum PATH_FOLLOWER_STATE : int {} eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  StoredIdle spStoredIdle;
  void *spPathDebugGeometry, *spCurrentStateDebugGeometry;
  IPathFollowerState *pCurrentState;
  float fPointOnRadiusParameter, fNextActionParameter, fNextActionSpeed;
  unsigned uiNextNodeWithAction, uiPathWaitForUpdateFrameCount;
  enum CANNED_TURN_STATE : int {} eCannedTurnState;
  bool bNextActionNormalized;
  virtual void LoadGame(BSPathingStreamRead &);
};
// src: PC_PDB_2019 0x142507460
void MovementAgentPathFollowerStandard::LoadGame(
    BSPathingStreamRead &arStream) {
  arStream.ReadEnum(eState);
  arStream.ReadRequest(spRequest);
  arStream.ReadSolution(spPath);
  LastMovementEuler.Read(arStream);
  LastPointOnPath.Read(arStream);
  arStream.ReadFloat(fLastParameter);
  PlayIdlePtr spthisAsPlayIdleResult(this);
  arStream.ReadIdleResult(spthisAsPlayIdleResult);
  arStream.ReadFloat(fPointOnRadiusParameter);
  arStream.ReadFloat(fNextActionParameter);
  arStream.ReadFloat(fNextActionSpeed);
  if (arStream.GetVersion() >= 28)
    arStream.ReadBool(bNextActionNormalized);
  else
    bNextActionNormalized = false;
  arStream.ReadUnsigned(uiNextNodeWithAction);
  arStream.ReadEnum(eCannedTurnState);
  TweenerOutput.movement.Read(arStream);
  TweenerOutput.rotation.Read(arStream);
  bool bsavedStoredIdle = false;
  if (arStream.GetVersion() >= 22) {
    arStream.ReadBool(bsavedStoredIdle);
    if (bsavedStoredIdle) {
      spStoredIdle = new PathIdleData();
      spStoredIdle.ptr->Read(arStream);
    }
  } else {
    if (pRegisterInterface) {
      IdleController *controller = pRegisterInterface->methods->GetInterface(
          pRegisterInterface, IMovementSelectIdle_TypeString);
      if (controller)
        controller->methods->ClearIdle(controller);
    }
    spStoredIdle = 0;
  }
  ParameterReachedFunctor.LoadGame(arStream);
  GoalReachedFunctor.LoadGame(arStream);
  StoppedMovingFunctor.LoadGame(arStream);
  Mapper mapper(&ParameterReachedFunctor, &GoalReachedFunctor,
                &StoppedMovingFunctor);
  PlayIdleState.LoadGame(arStream, mapper);
  FollowPathToParameterState.LoadGame(arStream, mapper);
  TurnToAngleState.LoadGame(arStream, mapper);
  KeepLastDirectionState.LoadGame(arStream, mapper);
  ShortcutState.LoadGame(arStream, mapper);
  switch (static_cast<int>(eState)) {
  case 2:
  case 6:
    pCurrentState = &PlayIdleState;
    break;
  case 3:
  case 7:
  case 16:
  case 17:
    pCurrentState = &TurnToAngleState;
    break;
  case 4:
  case 13:
    pCurrentState = &FollowPathToParameterState;
    break;
  case 8:
  case 9:
  case 10:
  case 11:
    pCurrentState = &KeepLastDirectionState;
    break;
  case 15:
    pCurrentState = &ShortcutState;
    break;
  default:
    pCurrentState = 0;
  }
  uiPathWaitForUpdateFrameCount = 0;
  if (spPath && !spPath->IsValid())
    InvalidatePath();
}
}   // namespace ns_MovementAgentPathFollowerStandard_LoadGame

// @f4 0x142507c50  bspathfinding/MovementAgentPathFollowerStandard.cpp:1004
namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsHalfwayPoint {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

struct PathFollowerStateUpdateData;

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData& data, float nodeParameter, float& approachParameter) = 0;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual unsigned int GetMessageType() const;
    virtual void GetDescription() const;
    virtual void GetDebugString() const;
    virtual void Write() const;
    virtual void Read();
    virtual IPathFollowerAction* GetPathFollowerAction();
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>& action) const;

private:
    unsigned char nodeData[0x48];
};

class BSPathingSolution {
public:
    bool IsValidNodeIndex(unsigned int index) const { return index < nodeCount.size; }
    const BSPathingNode& GetNode(unsigned int index) const {
        return static_cast<const BSPathingNode*>(nodeStorage.data)[index];
    }

private:
    unsigned char solutionData[0x90];
    BSTArrayHeapAllocator nodeStorage;
    BSTArrayBase nodeCount;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual float GetPathParameter() const = 0;
};

struct BSPathingRequest {
    unsigned char controllerData[0x100];
    const IMovementParameters* spDefaultParameters;
};

struct PathFollowerStateUpdateData {
    unsigned char updateData[0x20];
    const BSPathingRequest* movementData;
};

struct ICheckEndReachedFunctor {
    virtual ~ICheckEndReachedFunctor();
};

class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
};

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    void Init(const PathFollowerStateUpdateData& data, float startParameter, bool stopAtParameter,
        float endParameter, const ICheckEndReachedFunctor& endCheck, bool allowPassingEnd);

private:
    unsigned char stateData[0x68];
};

class PathFollowerStateShortcut {
public:
    void Init(const PathFollowerStateUpdateData& data);

private:
    unsigned char stateData[0x28];
};

class MovementAgentPathFollowerStandard {
    enum State { MovingTowardsHalfwayPoint = 4 };

    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& data);

    unsigned char baseData[0x90];
    PathFollowerStateFollowPathToParameter followPath;
    PathFollowerStateShortcut shortcut;
    ICheckEndReachedFunctor halfwayEndCheck;
    float endParameter;
    unsigned char otherStates[0x5c];
    float currentParameter;
    unsigned char pathSettings[0x14];
    State state;
    unsigned char pathRequestData[0xc];
    BSPathingSolution* solution;
    unsigned char pathData[0x18];
    IPathFollowerState* activeState;
    unsigned char idleData[4];
    float actionParameter;
    float actionStartSpeed;
    unsigned int actionNodeIndex;
};

// src: PC_PDB_2019 0x142507c50
void MovementAgentPathFollowerStandard::StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& data) {
    float fhalfwayParameter = (actionParameter + currentParameter) * 0.2f;
    if (solution->IsValidNodeIndex(actionNodeIndex)) {
        const BSPathingNode& node = solution->GetNode(actionNodeIndex);
        BSTSmartPointer<MovementMessage> message;
        if (node.GetActionAtNode(message)) {
            if (IPathFollowerAction* action = message->GetPathFollowerAction())
                action->Init(data, static_cast<float>(actionNodeIndex), fhalfwayParameter);
        }
    }

    endParameter = fhalfwayParameter;
    followPath.Init(data, data.movementData ? data.movementData->spDefaultParameters->GetPathParameter() : 0.0f,
        true, fhalfwayParameter, halfwayEndCheck, false);
    shortcut.Init(data);
    activeState = &followPath;
    state = MovingTowardsHalfwayPoint;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsHalfwayPoint

// @f4 0x14250a1c0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2244
namespace ns_MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed {
class BSPathingCell;
class BSPathingRequest;

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (uint32_t i = 0; i < 28; ++i) {
                values[i] = 0.0f;
            }
        }
        float values[28];
    };
}

typedef Movement::MaxSpeeds MovementRates;

void BSPathingLocation_ctor(void*);
const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& BSPathingLocation_GetCell(const class BSPathingLocation*) throw();
void BSPathingLocation_dtor(void*);
float MovementUtils_DenormalizeSpeed(float, const Movement::MaxSpeeds&, bool);
bool MovementUtils_CanReachGoalAtCurrentSpeed(const NiPoint3&, const NiPoint3&, float, float, const MovementRates&);

class BSPathingLocation
{
public:
    BSPathingLocation() { BSPathingLocation_ctor(this); }
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
    NiPoint3 pos;
    uint8_t pad[0x1e];
    uint8_t flags;
    uint8_t pad2[0x5];
};

class IMovementState
{
public:
    virtual void F0() const;
    virtual void DoGetNumericID() const;
    virtual void GetLocation(BSPathingLocation& location) const;
    virtual void DoGetLocation() const;
    virtual void GetRotation(NiPoint3A& rotation) const;
    virtual void DoGetMovementSpeed() const;
    virtual void DoGetAnimationSpeed() const;
    virtual void DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed() const;
    virtual void DoGetMovementRotation() const;
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const;
};

class IMovementParameters
{
public:
    virtual void F0();
    virtual float GetSpeed();
};

class BSPathingCell
{
public:
    virtual void F0();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual void QAttached();
    virtual void QLoaded();
    virtual bool CanReach(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& cell);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class MovementAgentPathFollowerStandard
{
public:
    bool CanReachGoalAtRequestedSpeed(const BSPathingRequest& arRequestC) const;
};

bool MovementAgentPathFollowerStandard::CanReachGoalAtRequestedSpeed(const BSPathingRequest& arRequestC) const
{
    Movement::MaxSpeeds maxSpeeds;

    bool result = true;
    const IMovementState* state = *reinterpret_cast<const IMovementState* const*>(
        this + 0x10);

    if (state->GetMaxSpeeds(maxSpeeds)) {
        BSPathingLocation curLoc;

        state = *reinterpret_cast<const IMovementState* const*>(
            this + 0x10);
        state->GetLocation(curLoc);

        if (*reinterpret_cast<BSPathingCell* const*>(&BSPathingLocation_GetCell(&curLoc)) != 0) {
            const uint8_t* requestBytes = reinterpret_cast<const uint8_t*>(&arRequestC);
            const BSPathingLocation* requestLocation =
                reinterpret_cast<const BSPathingLocation*>(requestBytes + 0x58);

            if (static_cast<uint32_t>(requestLocation->flags & 2) <= 0u &&
                *reinterpret_cast<BSPathingCell* const*>(&BSPathingLocation_GetCell(requestLocation)) != 0 &&
                (*reinterpret_cast<BSPathingCell* const*>(&BSPathingLocation_GetCell(&curLoc)))->CanReach(BSPathingLocation_GetCell(requestLocation))) {
                IMovementParameters* speedProvider =
                    *reinterpret_cast<IMovementParameters* const*>(requestBytes + 0x100);

                if (speedProvider != 0) {
                    float speed = MovementUtils_DenormalizeSpeed(
                        speedProvider->GetSpeed(), maxSpeeds, false);

                    NiPoint3A curEuler;
                    curEuler.x = NiPoint3_ZERO;
                    curEuler.y = NiPoint3_ZERO_y;
                    curEuler.z = NiPoint3_ZERO_z;

                    state = *reinterpret_cast<const IMovementState* const*>(
                        this + 0x10);
                    state->GetRotation(curEuler);

                    result = MovementUtils_CanReachGoalAtCurrentSpeed(
                        curLoc.pos,
                        requestLocation->pos,
                        curEuler.z,
                        speed,
                        maxSpeeds);
                }
            }
        }
    }

    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed

// @f4 0x14250a7b0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2911
namespace ns_MovementAgentPathFollowerStandard_PrepareActionAtNode {
struct PathFollowerStateUpdateData;

struct PathFollowerActionPrepareData {
    float normalizedSpeed;
};

class IPathFollowerAction {
public:
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData& update, float parameter, float& actionParameter);
    virtual bool Prepare(const PathFollowerStateUpdateData& update, PathFollowerActionPrepareData& data);
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual unsigned GetMessageType() const;
    virtual void GetClassType() const;
    virtual void Write() const;
    virtual void Read();
    virtual void CopyTo() const;
    virtual IPathFollowerAction* AsPathFollowerAction();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        RefCount::Release(object);
    }
    T* operator->() const { return object; }
    T* get() const { return object; }

private:
    T* object;
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>& message) const;
    bool IsTeleportDoorNode() const;

private:
    unsigned char nodeData[0x48];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const
    {
        if (!nodes.size) {
            return 0;
        }
        return &nodes[nodes.size - 1];
    }

    unsigned char solutionData[0x80];
    unsigned int virtualNodeCount;
    unsigned char virtualPathData[8];
    unsigned int lastVirtualNode;
    BSTArray<BSPathingNode> nodes;
    unsigned char detailedPathData[4];
    bool partialPath;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual float GetNormalizedSpeed() const;
};

class BSPathingRequest {
public:
    unsigned char requestData[0x90];
    float normalizedSpeedAtGoal;
    unsigned char goalData[0x6c];
    const IMovementParameters* speedParameters;
};

class MovementAgentPathFollowerStandard {
    enum State {
        StartPath = 1,
        PlayStartIdle = 2,
        RotateTowardsPath = 3,
        MoveTowardsHalfwayPoint = 4,
        PlayEndIdle = 6,
        RotateTowardsGoal = 7,
        WaitForFullStop = 8,
        MoveTowardsGoal = 13,
        FollowDynamicPath = 15,
        RotateTowardsHalfwayPoint = 16,
        RotateDuringPath = 17
    };

    bool IsUsingDetailedPath() const
    {
        return (state == StartPath || state == PlayStartIdle || state == RotateTowardsPath ||
                state == MoveTowardsHalfwayPoint || state == PlayEndIdle || state == RotateTowardsGoal ||
                state == WaitForFullStop || state == MoveTowardsGoal || state == FollowDynamicPath ||
                state == RotateTowardsHalfwayPoint || state == RotateDuringPath) &&
            solution.get() && solution->nodes.size != 0;
    }

    void PrepareActionAtNode(const PathFollowerStateUpdateData& update, unsigned int nodeIndex);

    unsigned char followerData[0x1a8];
    State state;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    unsigned char actionData[0x28];
    float actionSpeed;
    unsigned char actionTiming[0xc];
    bool useDefaultAction;
};

// src: reasoned name, confirmed by the registered symbol
void MovementAgentPathFollowerStandard::PrepareActionAtNode(const PathFollowerStateUpdateData& arUpdateData, unsigned int nodeIndex)
{
    const BSPathingSolution& path = *solution.get();
    useDefaultAction = true;
    BSTSmartPointer<MovementMessage> spactionAtNode;
    if (nodeIndex < path.nodes.size) {
        const BSPathingNode* pathNodes = static_cast<const BSPathingNode*>(path.nodes.data);
        if (pathNodes[nodeIndex].GetActionAtNode(spactionAtNode)) {
            IPathFollowerAction* action = spactionAtNode->AsPathFollowerAction();
            PathFollowerActionPrepareData data = { 0.0f };
            if (action && action->Prepare(arUpdateData, data)) {
                const float speed = data.normalizedSpeed;
                useDefaultAction = false;
                actionSpeed = speed;
                return;
            }
            actionSpeed = request->speedParameters->GetNormalizedSpeed();
            return;
        }
    }

    float speed = 0.0f;
    if (IsUsingDetailedPath()) {
        const BSPathingNode* lastNode = solution->GetLastNode();
        if (!lastNode || (!solution->partialPath && solution->lastVirtualNode == solution->virtualNodeCount - 1 && !lastNode->IsTeleportDoorNode())) {
            speed = request->normalizedSpeedAtGoal;
        }
    }
    actionSpeed = speed;
}
}   // namespace ns_MovementAgentPathFollowerStandard_PrepareActionAtNode

// @f4 0x14250b590  bspathfinding/PathFollowerStatePlayIdle.h:51
namespace ns_PathIdleData_ctor {
struct BSIntrusiveRefCounted
{
    uint32_t refCount;
    BSIntrusiveRefCounted() : refCount(0) {}
};

struct MovementCorrection
{
    MovementCorrection();
    ~MovementCorrection();
    uint8_t correctionData[156];
};

struct IdleMovementData
{
    IdleMovementData();
    ~IdleMovementData();
    uint8_t movementData[208];
};

struct BSFixedString
{
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

struct IdleResultMovementData : IdleMovementData
{
    BSFixedString idleName;
    uint32_t idleFlags;
    IdleResultMovementData() : idleFlags(0) {}
};

class PathIdleData : public BSIntrusiveRefCounted
{
public:
    PathIdleData();

    MovementCorrection Correction;
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle;
    bool StrafingIdle;
};

// src: PC_PDB_2019 0x14250b590
PathIdleData::PathIdleData()
    : StrafingZAngle(0.0f), UsingGoalAngle(false), StrafingIdle(false)
{
}
}   // namespace ns_PathIdleData_ctor

// @f4 0x142b3ae40  bspathfinding/MovementAgentPathFollowerStandard.cpp:280
namespace ns_init_autoRegisterMovementAgentPathFollowerStandard {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};


extern "C" {
extern uint32_t S7_MovementAgentPathFollowerStandard;
extern BSFixedString typeString_MovementAgentPathFollowerStandard;
extern void* autoRegisterMovementAgentPathFollowerStandard;
extern const void* AutoRegisterFactory_vftable_MovementAgentPathFollowerStandard;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementAgentPathFollowerStandard;
void atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString();
void atexit_autoRegisterMovementAgentPathFollowerStandard();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>.
// src: PC_PDB_2019 0x142b3ae40
int InitMovementAgentPathFollowerStandardCreator() {
    {
        if ((S7_MovementAgentPathFollowerStandard & 1) == 0) {
            S7_MovementAgentPathFollowerStandard |= 1;
            new (&typeString_MovementAgentPathFollowerStandard) BSFixedString("Path Follower");
            atexit(atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString);
        }
        autoRegisterMovementAgentPathFollowerStandard = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementAgentPathFollowerStandard));
        void* creator = &autoRegisterMovementAgentPathFollowerStandard;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementAgentPathFollowerStandard, creator);
        autoRegisterMovementAgentPathFollowerStandard = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementAgentPathFollowerStandard));
        MovementAgent::RegisterSaveType(13, typeString_MovementAgentPathFollowerStandard);
    }
    return atexit(atexit_autoRegisterMovementAgentPathFollowerStandard);
}
}   // namespace ns_init_autoRegisterMovementAgentPathFollowerStandard

// @f4 0x142b3b0b0  bspathfinding/MovementAgentPathFollowerStandard.cpp:65
namespace ns_init_fMaxDistFromPathRadiusMult {
// src: PC_PDB_2019 0x142b3b0b0: fMaxDistFromPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b0b0 and its atexit
// destructor 0x142c02910.
SettingT<INISettingCollection> fMaxDistFromPathRadiusMult("fMaxDistFromPathRadiusMult:Pathfinding", 5.0f);
}   // namespace ns_init_fMaxDistFromPathRadiusMult

// @f4 0x142b3b190  bspathfinding/MovementAgentPathFollowerStandard.cpp:64
namespace ns_init_fRotateTowardsPathThreshold {
// src: PC_PDB_2019 0x142b3b190: fRotateTowardsPathThreshold. One definition, two functions: its dynamic initializer 0x142b3b190 and its atexit
// destructor 0x142c02990.
SettingT<INISettingCollection> fRotateTowardsPathThreshold("fRotateTowardsPathThreshold:Pathfinding", 5.0f);
}   // namespace ns_init_fRotateTowardsPathThreshold

// @f4 0x142b3b200  bspathfinding/MovementAgentPathFollowerStandard.cpp:63
namespace ns_init_fShortPathRadiusMult {
// src: PC_PDB_2019 0x142b3b200: fShortPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b200 and its atexit
// destructor 0x142c029d0.
SettingT<INISettingCollection> fShortPathRadiusMult("fShortPathRadiusMult:Pathfinding", 2.0f);
}   // namespace ns_init_fShortPathRadiusMult

// @f4 0x142b3b320  bspathfinding/MovementAgentPathFollowerStandard.cpp:67
// src: PC_PDB_2019 0x142b3b320: uiMaxFailedUpdatesWaitingForPath. One definition, two functions: its dynamic initializer 0x142b3b320 and its atexit
// destructor 0x142c02a60.
SettingT<INISettingCollection> uiMaxFailedUpdatesWaitingForPath("uiMaxFailedUpdatesWaitingForPath:Pathfinding", 60u);

// @f4 0x142c02910
namespace ns_atexit_fMaxDistFromPathRadiusMult {
// src: PC_PDB_2019 0x142b3b0b0: fMaxDistFromPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b0b0 and its atexit
// destructor 0x142c02910.
SettingT<INISettingCollection> fMaxDistFromPathRadiusMult("fMaxDistFromPathRadiusMult:Pathfinding", 5.0f);
}   // namespace ns_atexit_fMaxDistFromPathRadiusMult

// @f4 0x142c02990
namespace ns_atexit_fRotateTowardsPathThreshold {
// src: PC_PDB_2019 0x142b3b190: fRotateTowardsPathThreshold. One definition, two functions: its dynamic initializer 0x142b3b190 and its atexit
// destructor 0x142c02990.
SettingT<INISettingCollection> fRotateTowardsPathThreshold("fRotateTowardsPathThreshold:Pathfinding", 5.0f);
}   // namespace ns_atexit_fRotateTowardsPathThreshold

// @f4 0x142c029d0
namespace ns_atexit_fShortPathRadiusMult {
// src: PC_PDB_2019 0x142b3b200: fShortPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b200 and its atexit
// destructor 0x142c029d0.
SettingT<INISettingCollection> fShortPathRadiusMult("fShortPathRadiusMult:Pathfinding", 2.0f);
}   // namespace ns_atexit_fShortPathRadiusMult

// @f4 0x142c02a10
// src: PC_PDB_2019 0x142b3b2b0: fTeleportNodeAngleToleranceSC. One definition, two functions: its dynamic initializer 0x142b3b2b0 and its atexit
// destructor 0x142c02a10.
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);

// @f4 0x142c02a60
namespace ns_atexit_uiMaxFailedUpdatesWaitingForPath {
// src: PC_PDB_2019 0x142b3b320: uiMaxFailedUpdatesWaitingForPath. One definition, two functions: its dynamic initializer 0x142b3b320 and its atexit
// destructor 0x142c02a60.
SettingT<INISettingCollection> uiMaxFailedUpdatesWaitingForPath("uiMaxFailedUpdatesWaitingForPath:Pathfinding", 60u);
}   // namespace ns_atexit_uiMaxFailedUpdatesWaitingForPath
