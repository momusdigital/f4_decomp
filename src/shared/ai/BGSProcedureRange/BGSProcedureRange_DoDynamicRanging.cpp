#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "NiMatrix3.h"
#include "f4_common.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "TESForm.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSNavmesh.h"
#include "types/BSSubGraphActivationUpdate.h"
class Actor;
// Q14: The actor handle needs a nontrivial copy for the two by-address formation arguments.
template <> class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& other) { iBits = other.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "Modifiers.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdlib.h>
class AIProcess;
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;

// Names for inline helpers, enum values, constants, layout views and unbound calls
// are ours unless the shared declarations or debug types give them.
// Positive infinity in every lane.
extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity;
// The running time of the game, in seconds
extern float AITimer_fTimer;
static inline float QGameTime() { return AITimer_fTimer; }
// Sets a time stamp to a delay from now
static inline void SetDelay(AITimeStamp& arTime, float afSeconds) { arTime.fTimeStamp = QGameTime() + afSeconds; }
// Sets a time stamp to now
static inline void SetNow(AITimeStamp& arTime) { arTime.fTimeStamp = QGameTime(); }
// The seconds left until a time stamp, negative once it has passed
static inline float GetTimeLeft(const AITimeStamp& arTime) { return arTime.fTimeStamp - QGameTime(); }
// Whether range goals are clipped to the navmesh
extern bool bUseNavmeshRaycastRange_uValue_str;
extern float DEG_TO_RAD_BGSProcedureRange;            // DEG_TO_RAD
extern NiPoint3 DefaultRotationSpeedMultS_BGSProcedureRange;         // DefaultRotationSpeedMultS
extern SettingT<GameSettingCollection> fAIRangeLineFormationSpacing;
extern SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown;

// Q14: AlignedPoint is our aligned view. Store all four lanes on vector copies.
// GetOffset below subtracts three scalar components before the packed length calculation.
class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint() {}
    AlignedPoint(const AlignedPoint& pt) { _mm_store_ps(&x, pt); }
    AlignedPoint(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint(const __m128& kV) { _mm_store_ps(&x, kV); }
    friend AlignedPoint operator-(const NiPoint3A& a, const AlignedPoint& b) { return AlignedPoint(_mm_sub_ps(a, b)); }
    AlignedPoint Cross(const AlignedPoint& pt) const { return AlignedPoint(DirectX::XMVector3Cross(*this, pt)); }
    float Dot(const AlignedPoint& pt) const { return DirectX::XMVectorGetX(DirectX::XMVector3Dot(*this, pt)); }
    // The length, zero when it is infinite
    float Length() const
    {
        const __m128 vLength = DirectX::XMVector3Length(*this);
        return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(DirectX_g_XMInfinity, vLength), vLength));
    }
    float SqrLength() const { return Dot(*this); }
};

// The vector from one point to another
static inline AlignedPoint GetOffset(const NiPoint3& arTo, const NiPoint3& arFrom)
{
    AlignedPoint kOffset;
    NiPoint3& rOffset = kOffset;
    rOffset.x = arTo.x - arFrom.x;
    rOffset.y = arTo.y - arFrom.y;
    rOffset.z = arTo.z - arFrom.z;
    return kOffset;
}

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

// The target of a smart pointer's conversion to bool (never called)
class BSTSmartPointerBase
{
public:
    typedef void (*UnspecifiedBoolType)();
    static void UnspecifiedBool();
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer : public BSTSmartPointerBase
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCount<T>::Acquire(apObject); }
    // Q14: Initialize before Acquire as in NiPointer. The converting copy also schedules the goal speed store.
    template<class U> BSTSmartPointer(const BSTSmartPointer<U>& arOther) : pPtr(arOther.get()) { pPtr = RefCount<T>::Acquire(arOther.get()); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { pPtr = RefCount<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        if (arOther.pPtr != pOld)
        {
            pPtr = RefCount<T>::Acquire(arOther.pPtr);
            RefCount<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld)
        {
            pPtr = RefCount<T>::Acquire(apObject);
            RefCount<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    bool operator!=(const BSTSmartPointer& arOther) const { return pPtr != arOther.pPtr; }
    bool operator!() const { return !pPtr; }
    operator UnspecifiedBoolType() const { return !pPtr ? 0 : &UnspecifiedBool; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

class PathObject
{
public:
    virtual ~PathObject();
};
class RefCountedPathObject : public PathObject, public BSIntrusiveRefCounted
{
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arNearby);
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool GetIsValid() const;
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo();
    bool IsWaterLocation(bool abResolve);
    bool GetNavMeshZRange(NiPoint2& arRange) const;
    // The use a request makes of the client data
    enum CLIENT_DATA { CD_ON_NAVMESH = 1, CD_OFF_NAVMESH = 2, CD_NAVMESH_MASK = 3, CD_HEADING = 8 };
    void SetClientData(unsigned char aucValue, unsigned char aucMask) { uiClientData = (uiClientData & ~aucMask) | aucValue; }
    void SetNavmeshUse(unsigned char aucUse) { SetClientData(aucUse, CD_NAVMESH_MASK); }
    void SetUseHeading(bool abUse) { SetClientData(abUse ? CD_HEADING : 0, CD_HEADING); }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class MovementMessage;
class BSPathingNode
{
public:
    const BSPathingLocation& QLocation() const { return kLocation; }
    const NiPoint3& QTangent() const { return kTangent; }

    BSPathingLocation kLocation;
    MovementMessage* pAction;
    NiPoint3 kTangent;
};

typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodes;
extern bool BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert(PathNodes*, unsigned int, const BSPathingNode&);  // Insert

class IMovementParameters : public RefCountedPathObject {};
class MovementParameters : public IMovementParameters
{
public:
    NiPoint3 kRotationSpeedMult;
    float fSpeed;
    float fAcceleration;
    float fDeceleration;
    float fAngularAcceleration;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;                         // 0x0
    float Tangent;                                      // 0x30
};

class MovementActorAvoidanceParameters
{
public:
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > Actors;
    unsigned int uiFlags;
};
struct Range2
{
    float x;
    float y;
};
class MeanderSettingsData
{
public:
    int eType;                                          // 0x0
    Range2 AmplitudeRange;                              // 0x4
    Range2 WavelengthRange;                             // 0xc
};

class BSPathingRequest : public RefCountedPathObject
{
public:
    enum SIDE { SIDE_ANY = 0, SIDE_LEFT = 1, SIDE_RIGHT = 2 };
    enum { MOVE_MODE_SWIMMING = 0x400 };

    virtual ~BSPathingRequest();

    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiActorID);
    BSPathingLocation& QStart() { return Start.Location; }
    const BSPathingLocation& QStart() const { return Start.Location; }
    BSPathingLocation& QGoal() { return GoalLocation; }
    const BSPathingLocation& QGoal() const { return GoalLocation; }
    void SetSpeedAtGoal(float afSpeed) { fNormalizedSpeedAtGoal = afSpeed; }
    void SetStartNavmeshUse(unsigned char aucUse) { Start.Location.SetNavmeshUse(aucUse); }
    void SetGoalOnNavmesh(bool abOnNavmesh) { GoalLocation.SetNavmeshUse(abOnNavmesh ? BSPathingLocation::CD_ON_NAVMESH : BSPathingLocation::CD_OFF_NAVMESH); }
    void SetUseStartHeading(bool abUse) { Start.Location.SetUseHeading(abUse); }
    void SetStartHeading(float afHeading)
    {
        Start.Tangent = afHeading;
        SetStartNavmeshUse(BSPathingLocation::CD_ON_NAVMESH);
    }
    void SetAllowSwimming(bool abAllow)
    {
        if (abAllow)
            SearchParameters.uiFlags |= MOVE_MODE_SWIMMING;
        else
            SearchParameters.uiFlags &= ~MOVE_MODE_SWIMMING;
    }
    void SetMovementParameters(const BSTSmartPointer<IMovementParameters>& arspParameters) { spDefaultParameters = arspParameters; }

    BSPathingStart Start;                               // 0x10
    // Q14: Declare Goal's members directly so the speed store can follow the parameter load.
    NiPoint3 TargetPoint;                               // 0x48
    float fTargetAngleTolerance;                        // 0x54
    BSPathingLocation GoalLocation;                     // 0x58
    float fZDelta;                                      // 0x88
    float fGoalRadius;                                  // 0x8c
    float fNormalizedSpeedAtGoal;                       // 0x90
    BSPathingRestrictions Restrictions;                 // 0x98
    BSPathingSearchParameters SearchParameters;         // 0xb0
    BSPathingActorAttributes ActorAttributes;           // 0xc0
    MovementActorAvoidanceParameters ActorAvoidanceParameters;// 0xe0
    BSTSmartPointer<IMovementParameters> spDefaultParameters;// 0x100
    MeanderSettingsData MeanderSettings;                // 0x108
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

class BSVirtualPathingNode;
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    bool IsValid() const;
    float ComputeDetailedPathLength() const;
    void FindClosestPointOnPath(const NiPoint3& arPoint, float afStart, float& arfPosition, NiPoint3& arClosest) const;   // FindClosestPointOnPathXY
    const BSPathingNode* GetFirstNode() const { return GetNodeCount() == 0 ? 0 : &GetNode(0); }
    // Q14: Keep the typed buffer accessor between the array and indexed node reads.
    const BSPathingNode* QBuffer() const { return static_cast<const BSPathingNode*>(CurrentPathingNodes.QBuffer()); }
    const BSPathingNode& GetNode(unsigned int auiIndex) const { return QBuffer()[auiIndex]; }
    unsigned int GetNodeCount() const { return CurrentPathingNodes.size; }
    bool InsertNode(unsigned int auiIndex, const BSPathingNode& arNode) { return BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert(&CurrentPathingNodes, auiIndex, arNode); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    PathNodes CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

typedef BSTSmartPointer<BSPathingRequest> BSPathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution> BSPathingSolutionPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue> BSActorPathingMessageQueuePtr;

class BSActorPathingMessage
{
public:
    enum RESULT { RESULT_SUCCESS = 0 };

    BSActorPathingMessage();

    RESULT eResult;
    BSPathingRequestPtr spRequest;
    BSPathingSolutionPtr spSolution;
};


class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSPathingRequestPtr& arspRequest, const BSActorPathingMessageQueuePtr& arspMessageQueue, bool abHighPriority);
};

class BSPathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;                     // BSPathing::pInstanceS
class BSPathing
{
public:
    static BSPathing* QInstance() { return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS; }
    bool ComputePathTangents(BSPathingSolution& arSolution, bool abSmooth, bool abFlat) const;
};



struct BSFastNavmeshTriangle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdge : public BSFastNavmeshTriangle
{
    int iEdge;
};
struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdge
{
    BSFastNavmeshEdgeLocation() {}
    explicit BSFastNavmeshEdgeLocation(const BSPathingLocation& loc)
    {
        pNavMesh = loc.pNavMesh->pNavMesh;
        usTriangle = loc.usTriangle;
        iEdge = -1;
        kLocation = loc.Location;
    }
    NiPoint3 kLocation;
};

struct NullEdgeTraversalFunctor {};

class BSNavmeshRaycast
{
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arGoal) : kStart(arStart), kGoal(arGoal) {}
    template <class Match, class Traversal>
    bool Cast(Match& arMatch, Traversal& arTraversal, BSFastNavmeshEdgeLocation& arHit);

private:
    const BSFastNavmeshEdgeLocation& kStart;
    const NiPoint3& kGoal;
};

class AIProcess
{
public:
    void SetIdleTimer(float afTime);
    void SetPickNewIdle(bool abPick);
    void SetProcedureHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags;
};

extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR*); // GetWorldSpace

struct IMovementState
{
    virtual ~IMovementState();
    virtual void GetDeltaPosition(NiPoint3& arDelta) const;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual float DoGetDirection() const;
    virtual float DoGetMovementSpeed() const;
    void GetPathingLocation(BSPathingLocation& arLocation) const { DoGetPathingLocation(arLocation); }
    NiPoint3 GetLocation() const
    {
        NiPoint3 kLocation;
        DoGetLocation(kLocation);
        return kLocation;
    }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    void GetDirectionVector(NiPoint3& arDirection, bool abNormalize) const;
    float GetMovementHeading() const;
    void GetCCRotation(NiMatrix3& arRotation) const;
    float NormalizeSpeed(float afSpeed) const;
    bool RequestedMoving() const;                      // CurrentlyMoving
};

class ActorState : public IMovementState
{
public:
    enum { MOVE_MODE_SWIMMING = 0x400 };
    bool IsSwimming() const { return DoGetMoveModeBits(MOVE_MODE_SWIMMING); }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;
    unsigned int nMoveMode, nWeaponState;
};

struct TESModel
{
    void* vtable;
    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class TESRace : public TESForm
{
public:
    float QAngularTolerance() const { return Data.fAngleTolerance; }
    // Inherited components, flattened in base order.
    void* fullNameVtable;
    void* strFullName;
    void* descriptionVtable;
    unsigned int uiFileOffset, uiChunkOffset;
    void* DescriptionText;
    void* spellListVtable;
    void* pSpellData;
    void* skinVtable;
    class TESObjectARMO* pFormSkin;
    void* bipedVtable;
    unsigned __int64 bipedModelData;
    void* keywordVtable;
    void* keywordBaseVtable;
    class BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
    void* attackDataVtable;
    NiPointer<class BGSAttackDataMap> spAttackDataMap;
    void* propertySheetVtable;
    void* pProperties;
    void* preloadableVtable;
    TESModel pSkeletonModel[2], pSkeletonChargenModel[2];
    struct RaceData {
        float fHeight[2];
        NiPoint3 kWeight[2];
        int iFlags;
        float fAccelerate, fDecelerate;
        int eRaceSize, eHeadObject, eHairObject, eBeardObject;
        float fInjuredHealthPercent;
        int eShieldObject, eBodyObject;
        float fAimAngleTolerance, fFlightRadius, fAngleAccelerate, fAngleTolerance;
    } Data;
};

struct ActorCPMEvent;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
// The shared Actor declaration omits the pathing methods.
class Actor : public TESObjectREFR,
    public MagicTarget,
    public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const NiPoint3A& GetLocation() const { return data.Location; }
    ActorHandle GetActorHandle();
    const NiPoint3& GetLocationOnActor() const;
    void StopMoving(float afDeceleration);
    bool SetPathfindingGoal(const BSPathingRequestPtr& arspRequest);
    bool SetPathfindingRequestAndPath(const BSPathingRequestPtr& arspRequest, BSPathingSolutionPtr& arspSolution, bool abForce);
    void GetCurrentPathingRequest(BSPathingRequestPtr& arspRequest) const;   // GetCurrentPathingRequest
    bool RequestRotate(NiPoint3 aTarget, float afTolerance);
    void BuildRequest(const BSPathingRequestPtr& arspRequest, BSPathingLocation& arGoal, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abUseActorGoal);
    void BuildRequest(const BSPathingRequestPtr& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abUseActorGoal);
    void BuildRequestForAnalysisOnly(const BSPathingRequestPtr& arspRequest, BSPathingLocation& arGoal, float afRadius, BSPathingAvoidNodeArray* apAvoid);
    float GetNormalizedAcceleration() const;                     // GetNormalizedAcceleration
    float GetNormalizedDeceleration() const;                     // GetNormalizedDeceleration
    float GetNormalizedAngleAcceleration() const;
    bool IsPathingComplete() const;
    bool IsPathing() const;
    bool IsStopping() const;                      // DidPathingFail
    bool IsVisible() const { return (nVisFlags & 1) != 0; }
    // Q14: Use the inherited race query at virtual slot 145. The shared base omits that slot.
    TESRace* GetVisualsRace() const
    {
        typedef TESRace* (*GetVisualsRaceFn)(const Actor*);
        return (*reinterpret_cast<GetVisualsRaceFn* const*>(this))[145](this);
    }

    unsigned int m_uFlags;
    float fUpdateTargetTimer;                           // 0x2d4
    NiPoint3 EditorLocCoord;                            // 0x2d8
    NiPoint3 EditorLocRot;                              // 0x2e4
    TESForm* pEditorLocForm;                            // 0x2f0
    BGSLocation* pEditorLocation;                       // 0x2f8
    AIProcess* pCurrentProcess;                         // 0x300
    ActorMover* pActorMover;                            // 0x308
    BGSKeyword* pSpeakingAnimArchType;                  // 0x310
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    TESPackage* pInitialPackage;                        // 0x320
    CombatController* pCombatController;                // 0x328
    TESFaction* pVendorFaction;                         // 0x330
    ActorValueStorage AVStorage;                        // 0x338
    BGSDialogueBranch* pExclusiveBranch;                // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;                // 0x378
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;   // 0x37c
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;   // 0x380
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;   // 0x384
    float fCheckMyDeadBodyTimer;                        // 0x388
    float fVoiceTimer;                                  // 0x38c
    float fVoiceLengthTotal;                            // 0x390
    float fUnderWaterTimer;                             // 0x394
    int iThiefCrimeStamp;                               // 0x398
    int iActionValue;                                   // 0x39c
    float fTimeronAction;                               // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;           // 0x3a4
    unsigned int iIntimidateBribeDayStamp;              // 0x3a8
    float fEquippedWeight;                              // 0x3ac
    BSTSmallArray<SpellItem *,1> AddedSpellsA;          // 0x3b0
    ActorMagicCaster* pMagicCastersA[4];                // 0x3c8
    MagicItem* pSelectedSpell[4];                       // 0x3e8
    CastPowerItem* pCastPowerItems;                     // 0x408
    TESForm* pSelectedPower;                            // 0x410
    TESRace* pRace;                                     // 0x418
    Perks* pPerks;                                      // 0x420
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;   // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene; // 0x430
    BSReadWriteLock PerkArrayLock;                      // 0x434
    unsigned int uiFlags;                               // 0x43c
    unsigned int uiMoreFlags;                           // 0x440
    Modifiers HealthModifiers;                          // 0x444
    Modifiers ActionPointsModifiers;                    // 0x450
    Modifiers StaminaModifiers;                         // 0x45c
    Modifiers RadsModifiers;                            // 0x468
    float fLastUpdate;                                  // 0x474
    unsigned int iLastSeenTime;                         // 0x478
    float fArmorRating;                                 // 0x47c
    float fArmorBaseFactorSum;                          // 0x480
    unsigned int nVisFlags : 4;                         // 0x484
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern NiPointer<Actor> pPlayer_2;               // pPlayer

namespace TESObjectREFR_Util { bool ExistInSameSpace(const TESObjectREFR* apFirst, const TESObjectREFR* apSecond, bool abCheckWorld); }
namespace BSRandom { float Float(float afMin, float afMax); float FloatTwoPi(); }
inline float RandomFloat(float afMin, float afMax) { return BSRandom::Float(afMin, afMax); }
inline float RandomFloatTwoPi() { return BSRandom::FloatTwoPi(); }

template <class T> inline T BSMin(T a, T b) { return a < b ? a : b; }
template <class T> inline void BSClamp(T& arValue, T aMin, T aMax)
{
    if (arValue > aMax)
        arValue = aMax;
    else if (arValue < aMin)
        arValue = aMin;
}

class CompanionWarpUtil
{
public:
    bool UpdateTrackerAndCheckIfReadyToRun();
    bool ProcessPathFailureWarpRequest(const Actor& arFollower, const Actor& arLeader, float afDistance, bool abForce);
    bool CheckDistancesWarpRequest(const Actor& arFollower, const Actor& arLeader, bool abForce);

    float PathToStraightLineFailRatio;
    unsigned short FailCount;
    unsigned short FailThreshold;
    unsigned short FramesToSkip;
    unsigned short FramesToWaitAfterWarp;
};

class RangeFollowerInfo
{
public:
    bool QHasOffset() const { return fAbsoluteRowSpacing != 0.0f || fNormalizedSideOffset != 1.0f; }

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;   // BGSRangeFormationsSingleton::pinstanceS
class BGSRangeFormationsSingleton
{
public:
    static BGSRangeFormationsSingleton* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton; }
    RangeFollowerInfo* QFollowerInfo(ActorHandle ahFollower);
    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiFormation, float afSpacing);
};

class IPackageData
{
public:
    virtual ~IPackageData();
    bool QBool() const { return bValue; }

    unsigned char bTemplate : 1;                        // 0x08
    unsigned char bValue : 1;
};
template <class T> class BGSPackageDataValue : public IPackageData
{
public:
    T QValue() const { return tValue; }

    T tValue;                                           // 0x10
};

class TESQuest;
class BGSProcessParams
{
public:
    float QSeconds() const { return fSeconds; }
    BGSPackageDataList& QPackageData() const { return rPackageData; }
    Actor& QActor() const { return rActor; }

    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;                   // 0x10
    void* pPackage;
    void* pVisitor;
    float fSeconds;                                     // 0x28
    int iProcessLevel;
};


class BGSProcessContext
{
public:
    void SetNodeFailed();
    IProcedureTreeExecState& QExecState() const { return rExecState; }
    float QSeconds() const { return rParams.QSeconds(); }
    BGSPackageDataList& QPackageData() const { return rParams.QPackageData(); }
    Actor& QActor() const { return rParams.QActor(); }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureRangeExecState : public IProcedureTreeExecState
{
public:
    enum RANGE_STATE
    {
        RM_UPDATE_GOAL = 0,
        RM_WAIT_FOR_PATH = 1,
        RM_WAIT_FOR_LEADER_PATH = 2,
        RM_SEEK_LEADER_SPACE = 3,
        RM_WAIT_FOR_DIALOGUE = 5
    };
    enum DESTINATION_MODE
    {
        IB_NONE = 0,
        IB_MOVE_TO_IDLE_POINT = 1,
        IB_IDLE_AT_POINT = 2,
        IB_FACE_LEADER = 3,
        IB_APPROACH_LEADER = 4,
        IB_IDLE_NEAR_LEADER = 5
    };

    bool ShouldIdle() const;

    void* sinkVtable;
    NiPointer<class NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;            // 0x18
    struct WaypointRecord;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints, InvalidWaypoints;
    struct BSNavmeshWaypoint {
        NiPoint3 Position;
        unsigned short usTriangleIndex;
        unsigned int uiFlags;
    } CurrentWaypoint;
    CompanionWarpUtil WarpUtil;                         // 0x8c
    float fLastWaypointEvalTime;
    ActorHandle hActor;
    BSPathingRequestPtr spRequest;                      // 0xa0
    BSTSmartPointer<MovementParameters> spParameters;   // 0xa8
    BSActorPathingMessageQueuePtr spMessageQueue;       // 0xb0
    BSPathingRequestPtr spRequestFromLeaderToLocation;  // 0xb8
    RANGE_STATE eState;                                 // 0xc0
    DESTINATION_MODE eDestination;                      // 0xc4
    BSPathingSolutionPtr spSolution;                    // 0xc8
    int iSpliceStartIndex;                              // 0xd0
    int iSpliceEndIndex;                                // 0xd4
    AITimeStamp MovementTimer;                          // 0xd8
    AITimeStamp GoToLeaderCooldown;                     // 0xdc
    AITimeStamp SideSwitchCooldown;                     // 0xe0
    NiPoint3 IdleWanderPoint;                           // 0xe4
    bool bDoSplice;                                     // 0xf0
    bool bPreferRightSide;                              // 0xf1
    bool RequiresDirectPathFromLeader;                  // 0xf2
    bool IsVisible;                                     // 0xf3
    NiPointer<TESObjectREFR> spLeaderRef;               // 0xf8
};

class BGSProcedureBase
{
public:
    class ParameterArray
    {
    public:
        IPackageData* GetParam(unsigned int auiIndex, BGSPackageDataList& arData) const;

        struct Parameter;
        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
    };

    virtual ~BGSProcedureBase();

    // The value of a parameter in the package's data, or null when it has none
    IPackageData* QParam(BGSProcessContext& arContext, unsigned int auiIndex) const { return Parameters.GetParam(auiIndex, arContext.QPackageData()); }
    float QFloatParam(BGSProcessContext& arContext, unsigned int auiIndex, float afDefault) const
    {
        const IPackageData* pData = QParam(arContext, auiIndex);
        return pData ? static_cast<const BGSPackageDataValue<float>*>(pData)->QValue() : afDefault;
    }
    int QIntParam(BGSProcessContext& arContext, unsigned int auiIndex, int aiDefault) const
    {
        const IPackageData* pData = QParam(arContext, auiIndex);
        return pData ? static_cast<const BGSPackageDataValue<int>*>(pData)->QValue() : aiDefault;
    }
    bool QBoolParam(BGSProcessContext& arContext, unsigned int auiIndex, bool abDefault) const
    {
        const IPackageData* pData = QParam(arContext, auiIndex);
        return pData ? pData->QBool() : abDefault;
    }

    ParameterArray Parameters;
    unsigned int uiFlags;
    class BGSPackageFlagOverrides* pFlagOverrides;
};

// Default ranges of the procedure's parameters
static const float fDefaultMinRange = 256.0f;
static const float fDefaultMaxRange = 1280.0f;
static const float fDefaultSideRange = 200.0f;
static const float fDefaultGoalRadius = 512.0f;
static const float fDefaultMinSideDistance = 384.0f;
static const float fDefaultMaxSideDistance = 768.0f;
static const float fDefaultMinTurnDistance = 16.0f;
static const float fDefaultMaxTurnDistance = 96.0f;
static const float fDefaultMinIdleRadius = 64.0f;
static const float fDefaultMaxIdleRadius = 384.0f;
// The side of the leader a follower prefers
static const float fRightSideMult = 1.0f;
static const float fLeftSideMult = -1.0f;
// Below this speed the player may be in a conversation
static const float fDialogueMaxSpeed = 5.0f;
static const float fStopDeceleration = 1.0f;
static const float fMinIdleTime = 1.0f;
static const float fMaxIdleTime = 3.0f;
static const float fPauseDelay = 60.0f;
static const float fFollowIdleTimer = 1.0f;
static const float fPathFailureWarpDistance = 500.0f;
static const float fMaxPathDistanceRatio = 1.5f;
static const float fMaxArcDistance = 1408.0f;
static const float fMinSpliceSpeed = 0.01f;
static const float fSpliceRadiusMult = 0.9f;
static const float fMinSpliceTangentDot = 0.70710678f;

class BGSProcedureRange : public BGSProcedureBase
{
public:
    enum PARAMETER
    {
        PARAM_MIN_RANGE = 0,
        PARAM_GOAL_RADIUS = 1,
        PARAM_MAX_RANGE = 2,
        PARAM_SIDE_RANGE = 3,
        PARAM_USE_ARCS = 4,
        PARAM_MIN_TURN_DISTANCE = 5,
        PARAM_MAX_TURN_DISTANCE = 6,
        PARAM_MIN_SIDE_DISTANCE = 7,
        PARAM_MAX_SIDE_DISTANCE = 8,
        PARAM_MIN_IDLE_RADIUS = 9,
        PARAM_MAX_IDLE_RADIUS = 10,
        PARAM_ALLOW_PAUSE = 12,
        PARAM_FORMATION = 13,
        PARAM_SPACING = 14
    };

    void DoDynamicRanging(BGSProcessContext& arContext) const;
    void UpdateSpeed(BGSProcessContext& arContext, const Actor& arLeader, float afSqrGoalDistance, bool abWasVisible) const;
};

extern "C" float CalculateRangingSpeed(Actor& arActor, const Actor& arLeader, float afSeconds, float afGoalDistance, bool abWasVisible);   // CalculateRangingSpeed
extern "C" bool IsPlayerInDialogue();                     // IsPlayerInDialogue

static_assert(sizeof(BSPathingLocation) == 0x30, "BSPathingLocation");
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode");
static_assert(sizeof(PathingRequest) == 0x140, "PathingRequest");
static_assert(sizeof(BGSProcedureRange) == 0x38, "BGSProcedureRange");
static_assert(offsetof(BSPathingRequest, fNormalizedSpeedAtGoal) == 0x90, "BSPathingRequest");
static_assert(offsetof(BSPathingRequest, MeanderSettings.WavelengthRange.y) == 0x118, "BSPathingRequest");
static_assert(offsetof(BSPathingRequest, SearchParameters.uiFlags) == 0xba, "BSPathingRequest");
static_assert(offsetof(BSPathingSolution, CurrentPathingNodes) == 0x90, "BSPathingSolution");
static_assert(offsetof(BGSProcedureRangeExecState, spLeaderRef) == 0xf8, "BGSProcedureRangeExecState");
static_assert(offsetof(TESRace, Data.fAngleTolerance) == 0x1d4, "TESRace");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor");
static_assert(offsetof(BSActorPathingMessage, spSolution) == 0x10, "BSActorPathingMessage");
static_assert(offsetof(BSFastNavmeshEdgeLocation, kLocation) == 0x18, "BSFastNavmeshEdgeLocation");

static inline Actor* AsActor(TESObjectREFR* pRef) { return pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0; }

// Q14: Read the two components needed for the first cross term, Z then Y.
static inline void GetUpYZ(NiPoint3& up, const NiPoint3& axis)
{
    up.z = axis.z;
    up.y = axis.y;
}

// Q14: Snapshot Y, Z, X in that order for the projection and both tangent tests.
static inline void CopyDirection(NiPoint3& to, const NiPoint3& from)
{
    to.y = from.y;
    to.z = from.z;
    to.x = from.x;
}

// Q14: Both tests normalize a private copy so the side test still sees the original tangent.
static inline float TangentAlignment(const NiPoint3& tangent, const NiPoint3& direction)
{
    NiPoint3 unitTangent(tangent);
    unitTangent.Unitize();
    return unitTangent.Dot(direction);
}

// Q14: Keep the water-height adjustment visible to the caller.
// @f4-second-body 0x14001b920
static void FixPathingLocationZ(BSPathingLocation& arLocation, float afZ, bool abUseZ)
{
    NiPoint3 kNewLocation = arLocation.Location;
    if (arLocation.IsWaterLocation(true) || abUseZ)
        kNewLocation.z = afZ;
    else
    {
        NiPoint2 kRange;
        if (arLocation.GetNavMeshZRange(kRange))
            kNewLocation.z = kRange.x;
    }
    arLocation.Location = kNewLocation;
}

// Q14: Clips a goal to the navmesh edge between it and the leader. The helper and its name are ours.
// Keep both functors and the hit as lvalues. Construct the ray and its start in the call.
static inline BSFastNavmeshEdgeLocation ClipToNavmesh(const BSPathingLocation& leaderLoc, const NiPoint3& idealLocation)
{
    FindMatchingEdgeFunctorUseHandles kMatch;
    NullEdgeTraversalFunctor kTraversal;
    BSFastNavmeshEdgeLocation kHit;
    if (!BSNavmeshRaycast(BSFastNavmeshEdgeLocation(leaderLoc), idealLocation).Cast(kMatch, kTraversal, kHit))
        kHit.pNavMesh->ComputeTriangleZForLocation(kHit.usTriangle, kHit.kLocation, kHit.kLocation.z);
    return kHit;
}

// src: PC_PDB_2019 0x140015830
void BGSProcedureRange::DoDynamicRanging(BGSProcessContext& arContext) const
{
    BGSProcedureRangeExecState& rState = static_cast<BGSProcedureRangeExecState&>(arContext.QExecState());
    // Q14: Keep the raw reference beside its lifetime guard for the null and actor tests.
    TESObjectREFR* pLeaderRef = rState.spLeaderRef;
    const NiPointer<TESObjectREFR> spLeader(pLeaderRef);
    Actor* pLeader = pLeaderRef ? AsActor(pLeaderRef) : 0;
    Actor* pActor = &arContext.QActor();

    const bool bWasVisible = rState.IsVisible;
    rState.IsVisible = pActor->IsVisible();

    if (pLeaderRef && pLeader)
    {
        ActorHandle ahleader = pLeader->GetActorHandle();
        const int iFormation = QIntParam(arContext, PARAM_FORMATION, 0);
        if (iFormation >= 0)
        {
            const float fSpacing = QFloatParam(arContext, PARAM_SPACING, fAIRangeLineFormationSpacing.Float());
            BGSRangeFormationsSingleton::QInstance()->AddFollower(pActor->GetActorHandle(), ahleader, iFormation, fSpacing);
        }

        float fMinRange = QFloatParam(arContext, PARAM_MIN_RANGE, fDefaultMinRange);
        float fMaxRange = QFloatParam(arContext, PARAM_MAX_RANGE, fDefaultMaxRange);
        const float fSideRange = QFloatParam(arContext, PARAM_SIDE_RANGE, fDefaultSideRange);
        const float fGoalRadius = QFloatParam(arContext, PARAM_GOAL_RADIUS, fDefaultGoalRadius);

        const bool bSameSpace = TESObjectREFR_Util::ExistInSameSpace(pActor, spLeader, true);
        if (!bSameSpace && rState.eState != BGSProcedureRangeExecState::RM_SEEK_LEADER_SPACE)
        {
            rState.eState = BGSProcedureRangeExecState::RM_SEEK_LEADER_SPACE;
            rState.spRequest = 0;
            rState.spSolution = 0;
        }

        float fSideMult = rState.bPreferRightSide ? fRightSideMult : fLeftSideMult;
        const RangeFollowerInfo* pInfo = BGSRangeFormationsSingleton::QInstance()->QFollowerInfo(pActor->GetActorHandle());
        const bool bInFormation = pInfo && pInfo->QHasOffset();
        if (bInFormation)
        {
            fSideMult = pInfo->fNormalizedSideOffset;
            fMinRange += pInfo->fAbsoluteRowSpacing;
            fMaxRange += pInfo->fAbsoluteRowSpacing;
        }

        const bool bInDialogue = pLeader == pPlayer_2 && pLeader->GetMovementSpeed() < fDialogueMaxSpeed && IsPlayerInDialogue();
        const bool bDialogueStarted = bInDialogue && rState.eState != BGSProcedureRangeExecState::RM_WAIT_FOR_DIALOGUE;
        if (bDialogueStarted)
            rState.eState = BGSProcedureRangeExecState::RM_WAIT_FOR_DIALOGUE;

        switch (rState.eState)
        {
        case BGSProcedureRangeExecState::RM_WAIT_FOR_DIALOGUE:
            if (bDialogueStarted)
                pActor->StopMoving(fStopDeceleration);
            if (!bInDialogue)
            {
                rState.eState = BGSProcedureRangeExecState::RM_UPDATE_GOAL;
                rState.eDestination = BGSProcedureRangeExecState::IB_NONE;
            }
            break;
        case BGSProcedureRangeExecState::RM_SEEK_LEADER_SPACE:
            if (!bSameSpace)
            {
                if (!rState.spRequest || pActor->IsPathingComplete())
                {
                    rState.spRequest = new PathingRequest;
                    rState.spSolution = 0;
                    const NiPoint3& rLocation = pLeader->GetLocationOnActor();
                    TESObjectCELL* pCell = spLeader->pParentCell;
                    TESWorldSpace* pWorld = TESObjectREFR_GetWorldSpace(spLeader);
                    pActor->BuildRequest(rState.spRequest, rLocation, pCell, pWorld, fGoalRadius, 0, false);
                    rState.spRequest->SetSpeedAtGoal(0.0f);
                    rState.spRequest->SetGoalOnNavmesh(false);
                    pActor->SetPathfindingGoal(rState.spRequest);
                }
            }
            else
            {
                rState.eState = BGSProcedureRangeExecState::RM_UPDATE_GOAL;
                rState.spRequest = 0;
                rState.spSolution = 0;
            }
            break;
        case BGSProcedureRangeExecState::RM_WAIT_FOR_PATH:
        {
            BSActorPathingMessage pathMessage;
            while (rState.spMessageQueue->TryPop(pathMessage))
            {
                if (pathMessage.spRequest == rState.spRequest)
                {
                    bool bFailed = true;
                    if (pathMessage.eResult == BSActorPathingMessage::RESULT_SUCCESS)
                    {
                        bFailed = false;
                        if (rState.bDoSplice && rState.spSolution && rState.spSolution->IsValid() && rState.spSolution->GetNodeCount() >= 2)
                        {
                            const int iLast = rState.iSpliceEndIndex - 1;
                            const int iFirst = rState.iSpliceStartIndex;
                            bool bValid = true;
                            for (int i = iLast; i >= iFirst; --i)
                            {
                                if (!rState.spSolution->GetNode(i).QLocation().GetIsValid())
                                {
                                    bValid = false;
                                    break;
                                }
                            }

                            const int iCount = pathMessage.spSolution->GetNodeCount();
                            for (int i = 0; i < iCount; ++i)
                            {
                                if (!pathMessage.spSolution->GetNode(i).QLocation().GetIsValid())
                                {
                                    bValid = false;
                                    break;
                                }
                            }

                            if (bValid)
                            {
                                for (int i = iLast; i >= iFirst; --i)
                                    pathMessage.spSolution->InsertNode(0, rState.spSolution->GetNode(i));
                                BSPathing::QInstance()->ComputePathTangents(*pathMessage.spSolution, true, false);
                            }
                        }
                        rState.spSolution = pathMessage.spSolution;
                        pActor->SetPathfindingRequestAndPath(rState.spRequest, rState.spSolution, false);
                    }

                    if (pLeader == TESObjectREFR_pPlayerRefr && rState.WarpUtil.UpdateTrackerAndCheckIfReadyToRun())
                    {
                        if (bFailed)
                        {
                            if (!rState.IsVisible && !pActor->RequestedMoving())
                                rState.WarpUtil.ProcessPathFailureWarpRequest(*pActor, *pLeader, fPathFailureWarpDistance, true);
                        }
                        else
                            rState.WarpUtil.CheckDistancesWarpRequest(*pActor, *pLeader, true);
                    }
                    rState.eState = BGSProcedureRangeExecState::RM_UPDATE_GOAL;
                    break;
                }
            }
            break;
        }
        case BGSProcedureRangeExecState::RM_UPDATE_GOAL:
        {
            NiPoint3 idealLocation;
            BSPathingLocation leaderLoc;
            pLeader->GetPathingLocation(leaderLoc);

            if (!rState.ShouldIdle())
                rState.eDestination = BGSProcedureRangeExecState::IB_NONE;
            else
            {
                bool bPickPoint = false;
                switch (rState.eDestination)
                {
                case BGSProcedureRangeExecState::IB_NONE:
                    if (QBoolParam(arContext, PARAM_ALLOW_PAUSE, true))
                    {
                        if (GetTimeLeft(rState.GoToLeaderCooldown) > 0.0f)
                            bPickPoint = true;
                        else
                        {
                            rState.eDestination = BGSProcedureRangeExecState::IB_FACE_LEADER;
                            SetDelay(rState.MovementTimer, RandomFloat(fMinIdleTime, fMaxIdleTime));
                            SetDelay(rState.GoToLeaderCooldown, fPauseDelay);
                        }
                    }
                    break;
                case BGSProcedureRangeExecState::IB_FACE_LEADER:
                    if (GetTimeLeft(rState.MovementTimer) < 0.0f)
                    {
                        rState.eDestination = BGSProcedureRangeExecState::IB_APPROACH_LEADER;
                        rState.RequiresDirectPathFromLeader = false;
                    }
                    break;
                case BGSProcedureRangeExecState::IB_APPROACH_LEADER:
                    if (pActor->IsPathingComplete() && GetTimeLeft(rState.MovementTimer) < 0.0f)
                    {
                        rState.eDestination = BGSProcedureRangeExecState::IB_IDLE_NEAR_LEADER;
                        SetDelay(rState.MovementTimer, RandomFloat(fMinIdleTime, fMaxIdleTime));
                    }
                    break;
                case BGSProcedureRangeExecState::IB_IDLE_AT_POINT:
                case BGSProcedureRangeExecState::IB_IDLE_NEAR_LEADER:
                    bPickPoint = GetTimeLeft(rState.MovementTimer) < 0.0f;
                    break;
                case BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT:
                    if (rState.spSolution && pActor->IsPathingComplete())
                    {
                        SetDelay(rState.MovementTimer, RandomFloat(fMinIdleTime, fMaxIdleTime));
                        rState.eDestination = BGSProcedureRangeExecState::IB_IDLE_AT_POINT;
                        pActor->pCurrentProcess->SetIdleTimer(0.0f);
                        pActor->pCurrentProcess->SetPickNewIdle(true);
                    }
                    break;
                }

                if (bPickPoint && (pLeader != pPlayer_2 || !IsPlayerInDialogue()))
                {
                    const float fMinRadius = QFloatParam(arContext, PARAM_MIN_IDLE_RADIUS, fDefaultMinIdleRadius);
                    const float fMaxRadius = QFloatParam(arContext, PARAM_MAX_IDLE_RADIUS, fDefaultMaxIdleRadius);
                    SetNow(rState.MovementTimer);
                    const float fAngle = RandomFloatTwoPi();
                    const float fX = cos(fAngle);
                    const float fY = sin(fAngle);
                    NiPoint3 kOffset(fX, fY, 0.0f);
                    kOffset *= RandomFloat(fMinRadius, fMaxRadius);
                    kOffset += leaderLoc.Location;
                    rState.IdleWanderPoint = kOffset;
                    rState.eDestination = BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT;
                    rState.RequiresDirectPathFromLeader = true;
                    rState.spRequest = 0;
                    rState.spSolution = 0;
                }
            }

            switch (rState.eDestination)
            {
            case BGSProcedureRangeExecState::IB_NONE:
            {
                NiMatrix3 leaderCCRotation;
                pLeader->GetCCRotation(leaderCCRotation);
                const NiPoint4::NiPoint4Struct& forward = leaderCCRotation.m_pEntry[1].v;
                NiPoint3 kForward(forward.x, forward.y, forward.z);
                const NiPoint3 kSide = kForward.Cross(NiPoint3::UNIT_Z);
                pActor->pCurrentProcess->SetIdleTimer(fFollowIdleTimer);
                pActor->pCurrentProcess->SetPickNewIdle(false);

                NiPoint3 leaderMovementDir;
                pLeader->GetDirectionVector(leaderMovementDir, true);
                const float fHeading = leaderMovementDir.Dot(kForward);
                const float fSpeed = pActor->NormalizeSpeed(pLeader->GetMovementSpeed());
                float fWeight = (fSpeed * 0.5f) * ((fHeading + 1.0f) * 0.5f);
                BSClamp(fWeight, 0.0f, 1.0f);

                float fAhead = (fMaxRange - fMinRange) * fWeight + fMinRange;
                if (bInFormation)
                    fAhead = -pInfo->fAbsoluteRowSpacing;

                if (pActor->GetParentCell() && !pActor->GetParentCell()->IsInterior())
                {
                    if (!(GetTimeLeft(rState.SideSwitchCooldown) > 0.0f))
                    {
                        // Q14: Use unnamed aligned temporaries for the side test.
                        const bool bSide = (pActor->GetLocation() - AlignedPoint(leaderLoc.Location)).Cross(AlignedPoint(kForward)).z >= 0.0f;
                        if (bSide != rState.bPreferRightSide)
                        {
                            SetDelay(rState.SideSwitchCooldown, fAIRangeSideSwitchCooldown.Float());
                            rState.bPreferRightSide = bSide;
                        }
                    }
                    if (bInFormation)
                        rState.bPreferRightSide = fSideMult > 0.0f;
                    fSideMult *= fSideRange;
                }
                else
                    fSideMult = 0.0f;

                // Q14: Accumulate the two offsets in a separate goal before updating idealLocation.
                NiPoint3 kGoal = leaderLoc.Location;
                kGoal += kForward * fAhead;
                kGoal += kSide * fSideMult;
                idealLocation = kGoal;
                break;
            }
            case BGSProcedureRangeExecState::IB_FACE_LEADER:
                idealLocation = pActor->GetLocation();
                pActor->pCurrentProcess->SetProcedureHeadTrackTarget(pActor, pLeader);
                break;
            case BGSProcedureRangeExecState::IB_APPROACH_LEADER:
            case BGSProcedureRangeExecState::IB_IDLE_NEAR_LEADER:
                idealLocation = pLeader->GetLocation();
                pActor->pCurrentProcess->SetProcedureHeadTrackTarget(pActor, pLeader);
                break;
            case BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT:
            case BGSProcedureRangeExecState::IB_IDLE_AT_POINT:
                idealLocation = rState.IdleWanderPoint;
                break;
            }

            const float fSqrGoalDistance = GetOffset(idealLocation, pActor->GetLocation()).SqrLength();
            switch (rState.eDestination)
            {
            case BGSProcedureRangeExecState::IB_NONE:
            case BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT:
            case BGSProcedureRangeExecState::IB_APPROACH_LEADER:
            {
                const float fSqrGoalRadius = fGoalRadius * fGoalRadius;
                if (fSqrGoalDistance > fSqrGoalRadius)
                {
                    if (rState.spRequest && rState.spSolution && rState.spSolution->IsValid() && rState.spSolution->GetNodeCount() >= 2)
                    {
                        const NiPoint3 kDelta = idealLocation - rState.spRequest->QGoal().Location;
                        if (kDelta.Dot(kDelta) <= fSqrGoalRadius)
                            break;
                    }

                    BSPathingLocation targetLocation(idealLocation, leaderLoc);
                    targetLocation.ResolveNavMeshInfo();
                    if (rState.RequiresDirectPathFromLeader)
                    {
                        if (bUseNavmeshRaycastRange_uValue_str && leaderLoc.HasNavMeshData())
                        {
                            targetLocation = BSPathingLocation(ClipToNavmesh(leaderLoc, idealLocation).kLocation, leaderLoc);
                            targetLocation.ResolveNavMeshInfo();
                        }
                        rState.RequiresDirectPathFromLeader = false;
                    }

                    if (rState.eDestination == BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT && targetLocation.usTriangle == 0xffff)
                    {
                        rState.eDestination = BGSProcedureRangeExecState::IB_NONE;
                        rState.spSolution = 0;
                        rState.spRequest = 0;
                    }
                    else
                    {
                        rState.CurrentTargetLocation = targetLocation;
                        rState.spRequestFromLeaderToLocation = new PathingRequest;
                        pLeader->BuildRequestForAnalysisOnly(rState.spRequestFromLeaderToLocation, rState.CurrentTargetLocation, fGoalRadius, 0);
                        if (BSPathManager::QInstance()->BuildPath(rState.spRequestFromLeaderToLocation, rState.spMessageQueue, true))
                            rState.eState = BGSProcedureRangeExecState::RM_WAIT_FOR_LEADER_PATH;
                    }
                }
                else
                {
                    BSPathingRequestPtr spcurrRequest;
                    pActor->GetCurrentPathingRequest(spcurrRequest);
                    if ((!rState.spRequest || spcurrRequest != rState.spRequest) && rState.eDestination == BGSProcedureRangeExecState::IB_MOVE_TO_IDLE_POINT)
                    {
                        SetDelay(rState.MovementTimer, RandomFloat(fMinIdleTime, fMaxIdleTime));
                        rState.eDestination = BGSProcedureRangeExecState::IB_IDLE_AT_POINT;
                    }
                }
                break;
            }
            case BGSProcedureRangeExecState::IB_FACE_LEADER:
                if (!pActor->IsPathing())
                {
                    const float fTolerance = pActor->GetVisualsRace()->QAngularTolerance();
                    pActor->RequestRotate(leaderLoc.Location, fTolerance * DEG_TO_RAD_BGSProcedureRange);
                }
                break;
            case BGSProcedureRangeExecState::IB_IDLE_AT_POINT:
            case BGSProcedureRangeExecState::IB_IDLE_NEAR_LEADER:
                if (pActor->GetMovementSpeed() > 0.0f && !pActor->IsStopping())
                    pActor->StopMoving(fStopDeceleration);
                break;
            }

            UpdateSpeed(arContext, *pLeader, fSqrGoalDistance, bWasVisible);
            break;
        }
        case BGSProcedureRangeExecState::RM_WAIT_FOR_LEADER_PATH:
        {
            BSActorPathingMessage pathFromLeaderMessage;
            while (rState.spMessageQueue->TryPop(pathFromLeaderMessage))
            {
                if (pathFromLeaderMessage.spRequest == rState.spRequestFromLeaderToLocation)
                {
                    bool bFailed = true;
                    if (pathFromLeaderMessage.eResult == BSActorPathingMessage::RESULT_SUCCESS)
                    {
                        const float fDirectDistance = GetOffset(rState.CurrentTargetLocation.Location, spLeader->data.Location).Length();
                        if (pathFromLeaderMessage.spSolution->ComputeDetailedPathLength() > fDirectDistance * fMaxPathDistanceRatio)
                            rState.RequiresDirectPathFromLeader = true;
                        else
                        {
                            // Q14: The arc cutoff and speed calculation each compute this distance in the original.
                            const float fGoalDistance = GetOffset(rState.CurrentTargetLocation.Location, pActor->GetLocation()).Length();
                            rState.spParameters->fSpeed = CalculateRangingSpeed(*pActor, *pLeader, arContext.QSeconds(),
                                GetOffset(rState.CurrentTargetLocation.Location, pActor->GetLocation()).Length(), bWasVisible);
                            rState.spParameters->kRotationSpeedMult = DefaultRotationSpeedMultS_BGSProcedureRange;
                            rState.spParameters->fAcceleration = pActor->GetNormalizedAcceleration();
                            rState.spParameters->fDeceleration = pActor->GetNormalizedDeceleration();
                            rState.spParameters->fAngularAcceleration = pActor->GetNormalizedAngleAcceleration();
                            rState.bDoSplice = false;
                            rState.RequiresDirectPathFromLeader = false;

                            rState.spRequest = new PathingRequest;
                            pActor->BuildRequest(rState.spRequest, rState.CurrentTargetLocation, fGoalRadius, 0, false);

                            const float fActorZ = pActor->GetLocationOnActor().z;
                            if (pActor->IsSwimming())
                                FixPathingLocationZ(rState.spRequest->QStart(), fActorZ, true);
                            if (pLeader->IsSwimming())
                            {
                                BSPathingLocation& rGoal = rState.spRequest->QGoal();
                                const bool bLeaderSwims = pLeader->IsSwimming();
                                FixPathingLocationZ(rGoal, fActorZ, bLeaderSwims);
                            }
                            else
                                rState.spRequest->SetAllowSwimming(true);

                            rState.spRequest->SetSpeedAtGoal(0.0f);
                            rState.spRequest->SetMovementParameters(rState.spParameters);
                            rState.spRequest->SetGoalOnNavmesh(true);
                            if (pActor->RequestedMoving())
                            {
                                rState.spRequest->SetUseStartHeading(true);
                                rState.spRequest->SetStartHeading(pActor->GetMovementHeading());
                            }
                            if (rState.eDestination == BGSProcedureRangeExecState::IB_NONE && pLeader->RequestedMoving())
                                rState.spRequest->SetActorAvoidanceParametersIgnoreOneActor(pLeader->iFormID);

                            if (fGoalDistance < fMaxArcDistance && QBoolParam(arContext, PARAM_USE_ARCS, true))
                            {
                                // Q14: Subtract in place. Name the axis and defer its X load until the second cross term.
                                NiPoint3 kToGoal = rState.spRequest->QGoal().Location;
                                kToGoal -= rState.spRequest->QStart().Location;
                                NiPoint3 up;
                                const NiPoint3& axis = NiPoint3::UNIT_Z;
                                GetUpYZ(up, axis);
                                NiPoint3 kRight;
                                kRight.x = kToGoal.y * up.z - kToGoal.z * up.y;
                                up.x = axis.x;
                                kRight.y = kToGoal.z * up.x - kToGoal.x * up.z;
                                kRight.z = kToGoal.x * up.y - kToGoal.y * up.x;
                                NiPoint3 actorMovementVector;
                                pActor->GetDirectionVector(actorMovementVector, true);
                                rState.spRequest->MeanderSettings.eType = actorMovementVector.Dot(kRight) >= 0.0f ? BSPathingRequest::SIDE_RIGHT : BSPathingRequest::SIDE_LEFT;

                                const float fMinSide = QFloatParam(arContext, PARAM_MIN_SIDE_DISTANCE, fDefaultMinSideDistance);
                                const float fMaxSide = QFloatParam(arContext, PARAM_MAX_SIDE_DISTANCE, fDefaultMaxSideDistance);
                                const float fMinTurn = QFloatParam(arContext, PARAM_MIN_TURN_DISTANCE, fDefaultMinTurnDistance);
                                const float fMaxTurn = QFloatParam(arContext, PARAM_MAX_TURN_DISTANCE, fDefaultMaxTurnDistance);
                                rState.spRequest->MeanderSettings.WavelengthRange.x = fMinSide;
                                rState.spRequest->MeanderSettings.WavelengthRange.y = fMaxSide;
                                rState.spRequest->MeanderSettings.AmplitudeRange.x = fMinTurn;
                                rState.spRequest->MeanderSettings.AmplitudeRange.y = fMaxTurn;

                                if (pActor->GetMovementSpeed() > fMinSpliceSpeed && rState.spSolution && rState.spSolution->IsValid() && rState.spSolution->GetNodeCount() >= 2)
                                {
                                    int iSide = BSPathingRequest::SIDE_ANY;
                                    const NiPoint3 kGoal = rState.spRequest->QGoal().Location;
                                    const NiPoint3 startP = rState.spSolution->GetFirstNode()->QLocation().Location;
                                    NiPoint3 lastPathDir = kGoal - startP;
                                    lastPathDir.Unitize();

                                    NiPoint3 offsetP;
                                    float foffsetT;
                                    // Q14: Pass the returned movement position directly.
                                    rState.spSolution->FindClosestPointOnPath(pActor->IMovementState::GetLocation(), 0.0f, foffsetT, offsetP);
                                    const int iStart = static_cast<int>(foffsetT);
                                    const int iCount = rState.spSolution->GetNodeCount();
                                    if (iStart < iCount)
                                    {
                                        const int iNext = iStart + 1;
                                        int iJoin = BSMin(iCount, iNext);
                                        NiPoint3 kPathDir;
                                        CopyDirection(kPathDir, lastPathDir);
                                        const NiPoint3 kPathRight = kPathDir.Cross(NiPoint3::UNIT_Z);
                                        const float fRadius = QFloatParam(arContext, PARAM_MAX_TURN_DISTANCE, fDefaultMaxTurnDistance) * fSpliceRadiusMult;
                                        const float fSqrRadius = fRadius * fRadius;
                                        for (; iJoin < iCount && iJoin < iStart + 10; ++iJoin)
                                        {
                                            const BSPathingNode& rNode = rState.spSolution->GetNode(iJoin);
                                            // Q14: Copy the node point and name the three products before summing the projection.
                                            const NiPoint3 kPoint = rNode.QLocation().Location;
                                            const NiPoint3 delta = kPoint - startP;
                                            const float alongX = kPathDir.x * delta.x;
                                            const float alongY = kPathDir.y * delta.y;
                                            const float alongZ = kPathDir.z * delta.z;
                                            const float fAlong = alongX + alongY + alongZ;
                                            const NiPoint3 kOffset = startP + kPathDir * fAlong - kPoint;
                                            if (kOffset.Dot(kOffset) < fSqrRadius)
                                            {
                                                if (TangentAlignment(rNode.QTangent(), kPathDir) > fMinSpliceTangentDot)
                                                {
                                                    iSide = kPathRight.Dot(rNode.QTangent()) >= 0.0f ? BSPathingRequest::SIDE_RIGHT : BSPathingRequest::SIDE_LEFT;
                                                    break;
                                                }
                                            }
                                        }

                                        if (iJoin >= iCount - 1)
                                        {
                                            iJoin = BSMin(iNext, iCount - 1);
                                            const BSPathingNode& rNode = rState.spSolution->GetNode(iJoin);
                                            if (TangentAlignment(rNode.QTangent(), kPathDir) > fMinSpliceTangentDot)
                                                iSide = kPathRight.Dot(rNode.QTangent()) >= 0.0f ? BSPathingRequest::SIDE_RIGHT : BSPathingRequest::SIDE_LEFT;
                                        }

                                        if (iSide != BSPathingRequest::SIDE_ANY)
                                        {
                                            rState.iSpliceEndIndex = iJoin;
                                            rState.bDoSplice = true;
                                            rState.iSpliceStartIndex = iStart;
                                            rState.spRequest->MeanderSettings.eType = iSide;

                                            BSPathingLocation& rStart = rState.spRequest->QStart();
                                            const unsigned char ucClientData = rStart.uiClientData;
                                            rStart = rState.spSolution->GetNode(rState.iSpliceEndIndex).QLocation();
                                            rStart.uiClientData = ucClientData;
                                        }
                                    }
                                }
                            }

                            if (BSPathManager::QInstance()->BuildPath(rState.spRequest, rState.spMessageQueue, true))
                            {
                                rState.eState = BGSProcedureRangeExecState::RM_WAIT_FOR_PATH;
                                bFailed = false;
                            }
                        }
                    }

                    if (bFailed)
                    {
                        rState.eState = BGSProcedureRangeExecState::RM_UPDATE_GOAL;
                        rState.spRequest = 0;
                        rState.spSolution = 0;
                    }
                    break;
                }
            }
            break;
        }
        }
    }
    else
        arContext.SetNodeFailed();
}
