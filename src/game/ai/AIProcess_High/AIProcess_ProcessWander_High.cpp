#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <math.h>
#include "TESObjectREFR.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/TESDataHandler.h"
#include "types/BSPathingGoal.h"
#include "types/ActorMover.h"
#include "types/IMovementParameters.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

class BSPathingAvoidNodeArray;
class TESBoundObject : public TESForm {};
class TESObjectCELL;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};

enum SIT_SLEEP_STATE {
    SIT_SLEEP_NONE = 0,
    SIT_SLEEP_SITTING = 3,
    SIT_SLEEP_WAITING_FOR_GETUP = 7,
    SIT_SLEEP_COUNT = 9
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T *p) : pPtr(p) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    ~BSTSmartPointer() {
        T *p = pPtr;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
    T *pPtr;
};

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void BSPathingLocation_dtor(BSPathingLocation *self);

struct OwnedLocation : BSPathingLocation {
    ~OwnedLocation() { BSPathingLocation_dtor(this); }
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &arDestination) {
        unsigned char data = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, arDestination);
        Location.uiClientData = data;
    }
};



class __declspec(novtable) BSPathingRequest {
  public:
    virtual ~BSPathingRequest();
    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned __int64 Restrictions[3];
    unsigned __int64 SearchParameters[2];
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 ActorAvoidanceParameters[4];
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    unsigned __int64 OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class __declspec(novtable) PathingRequest : public BSPathingRequest {
  public:
    ~PathingRequest();
};

class IValidateGoalFunctor {
  public:
    virtual ~IValidateGoalFunctor();
    long refCount;
};

class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
  public:
    PathingRequestClosePoint();
    BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc;
    OwnedLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
};

template <class T> class BSPathfindingTemporary : public T {
  public:
    BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
    virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};

class Pathing;
class PackageLocation;

class TESObjectCELL : public TESForm {
  public:
    char pad20[0x20];
    unsigned short sCellFlags;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

// ActorState slot 36 returns the state tested against sitting and sleeping.
struct ActorStateMethods {
    void *movementAndWeaponState[36];
    SIT_SLEEP_STATE (*DoGetSitSleepState)(const void *);
};
struct ActorStateView {
    unsigned char referenceAndMagicTarget[0x128];
    ActorStateMethods *pStateMethods;
};
// Slot 249 starts the get-up package before requesting a path.
struct ActorMethods {
    void *beforeInitiateGetUpPackage[249];
    void (*InitiateGetUpPackage)(Actor *);
};
static inline SIT_SLEEP_STATE GetSitSleepState(const Actor *apActor) {
    const ActorStateView *view = reinterpret_cast<const ActorStateView *>(apActor);
    return view->pStateMethods->DoGetSitSleepState(&view->pStateMethods);
}

struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *apActor, bool abIgnoreDistance, float afExtraRadius,
                                   bool abInFurniture);
    unsigned int GetLocationRadius(Actor *apActor);
    const NiPoint3 GetLocationCoord(Actor *apActor);
    PACKAGE_DATA PackData;
    char pad2c[0xc];
    PackageLocation *pPackLoc;
    char pad40[0x80];
    int ePROCEDURE_TYPE;
};

struct MiddleHighProcessData {
    char pad000[0x3a4];
    ObjectRefHandle hCurrentFurniture; // 0x3a4
    char pad3a8[0xd0];
    unsigned int iCurrentFurnitureMarkerId; // 0x478
};

struct HighProcessData {
    char pad000[0x398];
    float fDelayTimer; // 0x398
    char pad39c[0x8];
    float fEvaluateAcquireTimer; // 0x3a4
    char pad3a8[0x1c8];
    bool bGreetingFlag; // 0x570
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);                      // AIProcess::GetPackageThatIsRunning
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, Actor *apActor, int ainumb); // AIProcess::AddToProcedureIndexRunning
extern TESBoundObject *Actor_GetBestFoodItem(const Actor *self);                // Actor::GetBestFoodItem
extern void AIProcess_SetCurrentActionComplete(AIProcess *self, bool abValue);               // AIProcess::SetCurrentActionComplete
extern TESObjectREFR *PackageLocation_GetLocReference(const PackageLocation *self);       // PackageLocation::GetLocReference
extern TESObjectCELL *PackageLocation_GetAsInteriorCell(const PackageLocation *self,
                                    Actor &arActor); // PackageLocation::GetAsInteriorCell
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *self);   // AIProcess::GetRunOncePackage
extern bool Actor_RequestRotate(Actor *self, float afTargetAngle, float afAngleTolerance); // Actor::RequestRotate
extern bool Actor_IsPathingComplete(const Actor *self);                                        // Actor::IsPathingComplete
extern void AIProcess_SetActorsAnimation(AIProcess *self, Actor *apActor, int emovemode,
                          bool abCheckAlwaysRun);       // AIProcess::SetActorsAnimation
extern bool ActorMover_IsPathingComplete(const ActorMover *self);      // ActorMover::IsPathingComplete
extern void AIProcess_SetProcedureIndexRunning(AIProcess *self, int ainumb); // AIProcess::SetProcedureIndexRunning
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *self,
                           const NiPoint3 &aPt); // TESObjectREFR::GetDistanceSqFromPoint
extern void Pathing_FindClosePoint(Pathing *self, const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
                          NiPoint3 *apRetPt);                   // Pathing::FindClosePoint
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self); // TESObjectREFR::GetWorldSpace
extern TESObjectCELL *TESDataHandler_GetCellFromWorldCoord(TESDataHandler *self, float afX, float afY, TESWorldSpace *apWorldSpace,
                                    bool abCreateCell);      // TESDataHandler::GetCellFromWorldCoord
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount); // Actor::IsInSittingSleepingState
extern bool Actor_SetPathfindingGoal_NiPoint3(Actor *self, const NiPoint3 &aGoalLocation, TESObjectCELL *apCell,
                          TESWorldSpace *apWorldSpace, float afTargetRadius,
                          BSPathingAvoidNodeArray *apAvoidNodes); // Actor::SetPathfindingGoal
extern int Actor_GetActorBaseEnergyLevel(Actor *self);                            // Actor::GetActorBaseEnergyLevel
extern float AiFormulas_ComputeTimeTillNextWander(int aiEngergyLevel);                   // AiFormulas::ComputeTimeTillNextWander
extern bool TESObjectREFR_GetMarkerUsed(TESObjectREFR *self, unsigned int aiMarkerIndex,
                          bool abIgnoreReservations); // TESObjectREFR::GetMarkerUsed
extern void AIProcess_ClearFurniture(AIProcess *self, Actor &arActor,
                          SIT_SLEEP_STATE aNewState); // AIProcess::ClearFurniture

// MakePathingLocation takes the return buffer after the receiver. OwnedLocation
// releases that buffer's contents immediately after SetLocation copies them.
extern BSPathingLocation *Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(Pathing *self, BSPathingLocation *out, const NiPoint3 &arLocation,
                                        TESObjectCELL *apCell);

extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;        // Pathing singleton
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler; // TESDataHandler singleton
extern float appTimer_fDelta;           // seconds since the last frame
extern float fHeadingMarkerAngleTolerance_uValue_str;           // rotate tolerance in degrees

static inline float GetDistance(const NiPoint3 &arA, const NiPoint3 &arB) {
    float fx = arA.x - arB.x;
    float fy = arA.y - arB.y;
    float fz = arA.z - arB.z;
    return sqrtf(fy * fy + fx * fx + fz * fz);
}

static __forceinline void FindWanderPoint(TESObjectCELL *apCell, const NiPoint3 &arCenter, float afRadius,
                                          NiPoint3 &arPoint) {
    BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
    {
        OwnedLocation location;
        closePointRequest.Start.SetLocation(*Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_Pathing, &location, arCenter, apCell));
    }

    float fMinDistance = 32.0f;
    float fScaledRadius = afRadius * 0.75f;
    if (!(fScaledRadius > fMinDistance))
        fMinDistance = fScaledRadius;
    closePointRequest.fMinDistance = fMinDistance;
    closePointRequest.fMaxDistance = afRadius;
    Pathing_FindClosePoint(BSTSingletonSDMBase_pinstanceS_Pathing, BSTSmartPointer<PathingRequestClosePoint>(&closePointRequest), &arPoint);
}

// AIProcess::ProcessWander_High receives the process first. The shared class declares only fields.
// src: PC_PDB_2019 0x140e5ef50
void ProcessWander_High(AIProcess *self, Actor *apActor, const NiPoint3 *apCenter, float afRadius) {
    if (self->pHigh->bGreetingFlag)
        return;

    bool bCheckLocation = true;
    bool bInteriorCell = false;
    TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_2(self);
    float fRadius = afRadius > 0.0f ? afRadius : static_cast<float>(pPackage->GetLocationRadius(apActor));

    bool bWandering = true;
    SIT_SLEEP_STATE iSitSleepState = GetSitSleepState(apActor);
    if (pPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_EXPLORE_WANDER) {
        bWandering = false;
        switch (pPackage->PackData.cPackType) {
        case 0:
        case 17:
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                AIProcess_AddToProcedureIndexRunning(self, apActor, -2);
                return;
            }
            break;
        case 3: {
            TESBoundObject *pFood = Actor_GetBestFoodItem(apActor);
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                AIProcess_AddToProcedureIndexRunning(self, apActor, -2);
                return;
            }
            if (pFood) {
                if (iSitSleepState == SIT_SLEEP_SITTING) {
                    self->pItemBeingUsed = pFood;
                    AIProcess_SetCurrentActionComplete(self, true);
                    AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                    return;
                }
                AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                return;
            }
            if (iSitSleepState == SIT_SLEEP_SITTING)
                return;
            break;
        }
        case 4:
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                AIProcess_AddToProcedureIndexRunning(self, apActor, -2);
                return;
            }
            if (iSitSleepState == SIT_SLEEP_WAITING_FOR_GETUP) {
                AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                return;
            }
            break;
        case 12:
        case 14:
            bWandering = true;
            bCheckLocation = false;
            break;
        }
    }

    TESObjectREFR *pTarget = 0;
    NiPoint3 pPackPoint = pPackage->GetLocationCoord(apActor);
    PackageLocation *pLocation = pPackage->pPackLoc;
    NiPointer<TESObjectREFR> spgeneric;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hGenericLocation, spgeneric);
    if (pLocation) {
        pTarget = PackageLocation_GetLocReference(pLocation);
        if (!pTarget) {
            if (PackageLocation_GetAsInteriorCell(pLocation, *apActor)) {
                bInteriorCell = true;
                pPackPoint = apActor->data.Location;
            }
            pTarget = spgeneric;
        }
    }
    TESObjectREFR *pFurniture = spgeneric;
    if (pFurniture) {
        if (!AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self))
            pTarget = pFurniture;
    }
    if (apCenter)
        pPackPoint = *apCenter;

    if (fRadius < 60.0f && bWandering && !bInteriorCell && bCheckLocation) {
        if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
            AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
        } else if (pTarget && pTarget->data.pObjectReference->IsHeadingMarker()) {
            Actor_RequestRotate(apActor, pTarget->data.Angle.z,
                          fHeadingMarkerAngleTolerance_uValue_str * 0.017453292f); // Convert degrees to radians.
        }
        return;
    }
    if (!bWandering && bCheckLocation) {
        if (self->pHigh->fEvaluateAcquireTimer <= 0.0f && Actor_IsPathingComplete(apActor)) {
            AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
            self->pHigh->fEvaluateAcquireTimer = 20.0f;
            return;
        }
        self->pHigh->fEvaluateAcquireTimer -= appTimer_fDelta;
    }

    if (!Actor_IsPathingComplete(apActor)) {
        AIProcess_SetActorsAnimation(self, apActor, 0x41, true);
        return;
    }

    if (ActorMover_IsPathingComplete(apActor->pActorMover) &&
        (iSitSleepState == SIT_SLEEP_NONE || iSitSleepState == SIT_SLEEP_SITTING ||
         iSitSleepState == SIT_SLEEP_WAITING_FOR_GETUP)) {
        TESObjectCELL *pCell = apActor->pParentCell;
        NiPoint3 pointB = apActor->data.Location;
        float fDistance = GetDistance(pPackPoint, pointB);
        if (!(fDistance > 1e-06f))
            fDistance = 0.0f;
        if (fRadius + 250.0f < fDistance && bCheckLocation) {
            AIProcess_SetProcedureIndexRunning(self, 0);
            return;
        }
        if (pCell->IsInterior()) {
            if (bInteriorCell)
                fRadius = 800.0f;
            if (!(TESObjectREFR_GetDistanceSqFromPoint(apActor, pointB) > 400.0f)) {
                FindWanderPoint(pCell, pPackPoint, fRadius, pointB);
            }
        } else {
            TESDataHandler *pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
            TESObjectCELL *pCenterCell =
                TESDataHandler_GetCellFromWorldCoord(pDataHandler, pPackPoint.x, pPackPoint.y, TESObjectREFR_GetWorldSpace(apActor), false);
            if (pCenterCell) {
                FindWanderPoint(pCenterCell, pPackPoint, fRadius, pointB);
            }
        }

        if (!(TESObjectREFR_GetDistanceSqFromPoint(apActor, pointB) > 25.0f))
            self->pHigh->fDelayTimer = 0.0f;
        if (self->pHigh->fDelayTimer > 10.0f) {
            self->pHigh->fDelayTimer -= appTimer_fDelta;
            return;
        }
        if (!apActor->pParentCell->IsInterior()) {
            if ((pointB - pPackPoint).Length() > fRadius) {
                BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
                {
                    OwnedLocation location;
                    closePointRequest.Start.SetLocation(
                        *Pathing_MakePathingLocation_NiPoint3_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_Pathing, &location, pPackPoint, apActor->pParentCell));
                }
                closePointRequest.fMinDistance = fRadius * 0.5f;
                closePointRequest.fMaxDistance = fRadius;
                Pathing_FindClosePoint(BSTSingletonSDMBase_pinstanceS_Pathing, BSTSmartPointer<PathingRequestClosePoint>(&closePointRequest),
                              &pointB);
            }
            // The exterior branch goes straight to the goal for a standing actor.
            // The interior branch always checks the sitting or sleeping state.
            if (iSitSleepState == SIT_SLEEP_NONE)
                goto setGoal;
        }
        if (!Actor_IsInSittingSleepingState(apActor, false))
            return;
        (*reinterpret_cast<ActorMethods **>(apActor))->InitiateGetUpPackage(apActor);
    setGoal:
        TESObjectCELL *pGoalCell = apActor->pParentCell;
        if (Actor_SetPathfindingGoal_NiPoint3(apActor, pointB, pGoalCell, TESObjectREFR_GetWorldSpace(apActor), 50.0f, 0)) {
            if (TESObjectREFR_GetDistanceSqFromPoint(apActor, pointB) < 2500.0f)
                self->pHigh->fDelayTimer = 0.0f;
            else
                self->pHigh->fDelayTimer = AiFormulas_ComputeTimeTillNextWander(Actor_GetActorBaseEnergyLevel(apActor));
        }
        return;
    }

    if (!Actor_IsPathingComplete(apActor)) {
        NiPointer<TESObjectREFR> spcurrentFurniture;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        if (spcurrentFurniture && TESObjectREFR_GetMarkerUsed(spcurrentFurniture, self->pMiddleHigh->iCurrentFurnitureMarkerId, true)) {
            self->pHigh->fDelayTimer = 0.0f;
            AIProcess_ClearFurniture(self, *apActor, SIT_SLEEP_COUNT);
        } else {
            AIProcess_SetActorsAnimation(self, apActor, 0x41, true);
        }
    }
}
