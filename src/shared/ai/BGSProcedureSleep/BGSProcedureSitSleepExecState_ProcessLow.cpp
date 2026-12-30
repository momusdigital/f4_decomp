#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BGSKeyword.h"

// src: PDB 1.10.155 for every type, member and local name below unless tagged otherwise

class TESObjectCELL;
class TESQuest;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

extern float fAIMarkerDestinationRadius_uValue_str;   // fAIMarkerDestinationRadius
// Thread-local memory context id at .tls + 0x9c0.
extern __declspec(thread) int etMemContextS;

// Sets the thread's memory context for the scope and restores it on exit.  // src: reasoned
struct MemoryContextScope
{
    int iSavedContext;
    explicit MemoryContextScope(int aiContext) : iSavedContext(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iSavedContext; }
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias on both overloads stands in for the body the game's compiler saw (the callee keeps no reference to the
    // smart pointer it fills).
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject);   // Q14: noalias
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject);   // Q14: noalias
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> REFRHandleManager;

// A NiPointer filled from a handle by its manager.
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    explicit BSPointerHandleSmartPointer(TESObjectREFRHandle& ahHandle) { Manager::GetSmartPointer(ahHandle, *this); }
    explicit BSPointerHandleSmartPointer(const TESObjectREFRHandle& ahHandle) { Manager::GetSmartPointer(ahHandle, *this); }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
    }
    const BSTSmartPointer& operator=(T* apPtr);
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCount>& arPointer)
    {
        T* pOld = pPtr;
        if (arPointer.pPtr)
            RefCount<U>::Acquire(arPointer.pPtr);
        pPtr = arPointer.pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
        return *this;
    }
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = nullptr;
            RefCount<T>::Release(pOld);
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class BSNavmeshInfo;
class BSPathingCell;

struct BSPathingLocation
{
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    // Sets and clears bits of the client data.  // src: reasoned
    void SetClientData(unsigned char auiSet, unsigned char auiClear)
    {
        uiClientData &= ~auiClear;
        uiClientData |= auiSet;
    }
};

struct BSPathingStart
{
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingGoal
{
    // Aims the goal at a heading instead of a point.  // src: reasoned
    void SetTargetAngle(float afAngle)
    {
        Location.SetClientData(4, 8);
        TargetPoint.x = afAngle;
        fTargetAngleTolerance = 0.0f;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};


class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    unsigned char Restrictions[0x18];   // 0x98
    BSPathingSearchParameters SearchParameters;   // 0xb0
    unsigned char padRest[0x84];
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSPathingRequestPtr;

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0
};

class PathingRequestFlyLand : public PathingRequest
{
public:
    PathingRequestFlyLand();

    TESObjectREFRHandle hRef;   // 0x140 (PathingRequestFly)
    unsigned char padFly[0x1c];
    TESObjectREFRHandle hLandingRef;   // 0x160
    NiPoint3 GroundLocation;   // 0x164
    LANDING_TYPE eLandingType;   // 0x170
    unsigned char padLand[0xc];
};

enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

// ActorState's virtual functions up to DoSetSitSleepState (slot 35).
class ActorStateInterface
{
public:
    virtual void Slot00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState(SIT_SLEEP_STATE aeState);
};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface
{
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class AIProcess
{
public:
    TESObjectREFRHandle GetCurrentFurniture() const;   // AIProcess::GetCurrentFurniture
};

bool TESObjectREFR_IsFurniture(const TESObjectREFR* apRef);   // TESObjectREFR::IsFurniture
bool TESObjectREFR_IsPerch(const TESObjectREFR* apRef);   // TESObjectREFR::IsPerch
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseRadius, bool abCheckWorldspace);   // TESObjectREFR::GetDistanceSqFromReference
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRef);   // TESObjectREFR::GetWorldSpace
TESObjectREFRHandle* TESObjectREFR_GetHandle(TESObjectREFR* apRef, TESObjectREFRHandle* ahResult);   // TESObjectREFR::GetHandle
bool Actor_CanFly(const Actor* apActor);   // Actor::CanFly
bool Actor_DoesFly(const Actor* apActor);   // Actor::DoesFly
bool Actor_SetFlyState(Actor* apActor, FLY_STATE aeState);   // Actor::SetFlyState
bool Actor_IsPathing(const Actor* apActor);   // Actor::IsPathing
void Actor_GetCurrentPathingRequest(const Actor* apActor, BSPathingRequestPtr& arRequest);   // Actor::GetCurrentPathingRequest
void Actor_BuildRequest_TESObjectCELL(Actor* apActor, const BSPathingRequestPtr& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell,
                   TESWorldSpace* apWorldSpace, float afRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);   // Actor::BuildRequest
bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor* apActor, const BSPathingRequestPtr& arRequest);   // Actor::SetPathfindingGoal
BGSKeyword* PowerArmor_GetFurnitureKeyword();   // PowerArmor::GetFurnitureKeyword

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
}

// Form flag 0x800 (initially disabled).  // src: reasoned
inline bool IsInitiallyDisabled(const TESForm* apForm)
{
    return (apForm->iFormFlags >> 11) & 1;
}

struct AITargetContext
{
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual void* AllocateLocation(void* apContext) const;
    virtual void* GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(void* apContext, TESObjectREFR* apRef) const;
    virtual TESObjectREFRHandle GetRefOrContainer(AITargetContext& arContext) const;
    virtual void* GetObjectA(AITargetContext& arContext) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext& arContext, const TESObjectREFR* apRef) const;
};

struct BGSProcessParams
{
    Actor& rProcessingActor;
    const TESQuest* pQuest;
};


class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureActivateExecState;

class BGSProcedureSitSleepExecState
{
public:
    void ProcessLow(BGSProcessContext& arContext);

    void* vtable;
    IAITarget* pFurniture;   // 0x8
    BGSProcedureActivateExecState* pActivateExecState;   // 0x10
    BSPathingRequestPtr spPathRequest;   // 0x18
    bool bSleep;   // 0x20
    bool bIgnoreReservations;   // 0x21
};

// src: PC_PDB_2019 0x1407007c0
void BGSProcedureSitSleepExecState::ProcessLow(BGSProcessContext& arContext)
{
    Actor& rProcessingActor = arContext.rParams.rProcessingActor;
    if (pFurniture)
    {
        AITargetContext targContext;
        targContext.pQuest = arContext.rParams.pQuest;
        targContext.rUser = &rProcessingActor;
        BSPointerHandleSmartPointer<REFRHandleManager> spcurrentFurniture(rProcessingActor.pCurrentProcess->GetCurrentFurniture());
        if (!spcurrentFurniture || !pFurniture->IsValidTarget(targContext, spcurrentFurniture))
        {
            ActorState* pActorState = &rProcessingActor;
            reinterpret_cast<ActorStateInterface*>(pActorState)->DoSetSitSleepState(SIT_SLEEP_NORMAL);
            TESObjectREFRHandle hfurniture = pFurniture->GetRefOrContainer(targContext);
            BSPointerHandleSmartPointer<REFRHandleManager> spfurniture(hfurniture);
            if (spPathRequest.pPtr)
            {
                BSPathingRequestPtr spcurrentRequest;
                Actor_GetCurrentPathingRequest(&rProcessingActor, spcurrentRequest);
                if (spPathRequest.pPtr != spcurrentRequest.pPtr || !Actor_IsPathing(&rProcessingActor))
                    spPathRequest.Reset();
            }
            if (spfurniture)
            {
                if (TESObjectREFR_IsFurniture(spfurniture) && !spPathRequest.pPtr)
                {
                    float fRadius = fAIMarkerDestinationRadius_uValue_str;
                    if (TESObjectREFR_GetDistanceSqFromReference(spfurniture, &rProcessingActor, false, false, true) > fRadius * fRadius)
                    {
                        MemoryContextScope memoryContext(74);
                        if (Actor_CanFly(&rProcessingActor) && TESObjectREFR_IsPerch(spfurniture))
                        {
                            Actor_SetFlyState(&rProcessingActor, FLY_STATE_CRUISING);
                            BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> spFlyLand(new PathingRequestFlyLand);
                            TESObjectREFRHandle hactor;
                            spFlyLand->hRef = *TESObjectREFR_GetHandle(&rProcessingActor, &hactor);
                            spFlyLand->Goal.SetTargetAngle(spfurniture->data.Angle.z);
                            spFlyLand->eLandingType = LANDING_TYPE_DEFAULT;
                            TESObjectREFRHandle hlanding;
                            spFlyLand->hLandingRef = *TESObjectREFR_GetHandle(spfurniture, &hlanding);
                            spPathRequest = spFlyLand;
                        }
                        else
                        {
                            spPathRequest = new PathingRequest;
                        }
                        TESObjectCELL* pParentCell = spfurniture->pParentCell;
                        Actor_BuildRequest_TESObjectCELL(&rProcessingActor, spPathRequest, spfurniture->data.Location, pParentCell, TESObjectREFR_GetWorldSpace(spfurniture), fAIMarkerDestinationRadius_uValue_str, nullptr, false);
                        spPathRequest->Goal.Location.SetClientData(1, 2);
                        spPathRequest->SearchParameters.uiFlags &= ~1;
                        Actor_SetPathfindingGoal_BSTSmartPointer(&rProcessingActor, spPathRequest);
                    }
                    else
                    {
                        if (Actor_DoesFly(&rProcessingActor) && TESObjectREFR_IsPerch(spfurniture))
                            Actor_SetFlyState(&rProcessingActor, FLY_STATE_PERCHING);
                        if (!PowerArmor::QActorInPowerArmor(rProcessingActor) && !IsInitiallyDisabled(spfurniture))
                        {
                            BGSKeyword* pFurnitureKeyword = PowerArmor_GetFurnitureKeyword();
                            IKeywordFormBase* pKeywordForm = spfurniture;
                            if (reinterpret_cast<KeywordFormInterface*>(pKeywordForm)->HasKeyword(pFurnitureKeyword, nullptr))
                                PowerArmor::SwitchToPowerArmor(rProcessingActor, spfurniture, false);
                        }
                    }
                }
            }
        }
    }
}
