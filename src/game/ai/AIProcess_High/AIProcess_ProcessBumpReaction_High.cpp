// AIProcess::ProcessBumpReaction_High: an actor bumped by its target steps aside to a free spot, or, once it is done or
// has waited long enough, ends the bump reaction.
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"

class BGSListForm;
class CachedValues;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectstoAcquire;
class TESBoundObject;
class TESObjectREFR;

class Actor;
// src: PC_PDB_2019, the actor handle travels by value to the avoidance functor.
// Its nontrivial copy is missing from the generic shared layout.
template<>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& arOther) { iBits = arOther.iBits; }
};
// AIProcess.h layout with the private method declared as in the PC PDB.
class AIProcess
{
    void ProcessBumpReaction_High(Actor* apActor);
public:
    bool SetTargetForPackage(Actor* apActor);
    bool StopCurrentIdle(Actor& arActor, bool abArg1, bool abArg2);
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
};

#include "BSIntrusiveRefCounted.h"
// src: PC_PDB_2019 via the shared Actor layout, extended with the observed movement methods.
template<class T> class NiPointer;
class BSPathingRequest;
class IMovementParameters;
#include "f4_common.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "f4_common.h"
#include "f4_common.h"
#include "IMovementInterface.h"
struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual float DoGetMovementRadius() const;
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    bool CanStrafe() const;
};
#include "WEAPON_STATE.h"
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoGetSprinting() const;
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
protected:
    virtual void SetReloadingImpl(bool __formal);
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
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
class AIProcess;
struct ActorCPMEvent;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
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
class TESForm;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template<class T0, class T1> class BSPointerHandle;
template<class T0> class BSTEventSource;
template<class T0, int V1> class BSTSmallArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    float GetEyeLevel() const;
    bool UseScreenSpaceMovement() const;
    __declspec(align(4)) unsigned char m_uFlags[0x4];
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    AITimeStamp fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem *,1> AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    float fLastUpdate;
    unsigned int iLastSeenTime;
    float fArmorRating;
    float fArmorBaseFactorSum;
    unsigned int nVisFlags : 4;
    bool bRaceSwitchPending : 1;
    char cSoundCallBackSet;
    bool bTrespassing;
    unsigned char pad_048b[0x5];
public:
    unsigned char GetTraversalFlags() const;
    float GetHeight() const;
    float GetFloatHeight() const;
    float GetPathingRadius() const;
    void MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& arspParameters);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    void SetLookAtTarget(float afHeading, float afArg2, float afArg3, float afArg4);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool GetRequiresIdleStop() const;
    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& arMount) const;
    bool GetMoving() const;
    void StopMoving(float afSpeed);
    void ClearLookAtTarget();
    bool RequestRotate(NiPoint3 akPoint, float afTolerance);
public:
    virtual void UnknownSlot74();
    virtual void UnknownSlot75();
    virtual void UnknownSlot76();
    virtual void UnknownSlot77();
    virtual void UnknownSlot78();
    virtual void UnknownSlot79();
    virtual void UnknownSlot80();
    virtual void UnknownSlot81();
    virtual void UnknownSlot82();
    virtual void UnknownSlot83();
    virtual void UnknownSlot84();
    virtual void UnknownSlot85();
    virtual void UnknownSlot86();
    virtual void UnknownSlot87();
    virtual void UnknownSlot88();
    virtual void UnknownSlot89();
    virtual void UnknownSlot90();
    virtual void UnknownSlot91();
    virtual void UnknownSlot92();
    virtual void UnknownSlot93();
    virtual void UnknownSlot94();
    virtual void UnknownSlot95();
    virtual void UnknownSlot96();
    virtual void UnknownSlot97();
    virtual void UnknownSlot98();
    virtual void UnknownSlot99();
    virtual void UnknownSlot100();
    virtual void UnknownSlot101();
    virtual void UnknownSlot102();
    virtual void UnknownSlot103();
    virtual void UnknownSlot104();
    virtual void UnknownSlot105();
    virtual void UnknownSlot106();
    virtual void UnknownSlot107();
    virtual void UnknownSlot108();
    virtual void UnknownSlot109();
    virtual void UnknownSlot110();
    virtual void UnknownSlot111();
    virtual void UnknownSlot112();
    virtual void UnknownSlot113();
    virtual void UnknownSlot114();
    virtual void UnknownSlot115();
    virtual void UnknownSlot116();
    virtual void UnknownSlot117();
    virtual void UnknownSlot118();
    virtual void UnknownSlot119();
    virtual void UnknownSlot120();
    virtual void UnknownSlot121();
    virtual void UnknownSlot122();
    virtual void UnknownSlot123();
    virtual void UnknownSlot124();
    virtual void UnknownSlot125();
    virtual void UnknownSlot126();
    virtual void UnknownSlot127();
    virtual void UnknownSlot128();
    virtual void UnknownSlot129();
    virtual void UnknownSlot130();
    virtual void UnknownSlot131();
    virtual void UnknownSlot132();
    virtual void UnknownSlot133();
    virtual void UnknownSlot134();
    virtual void UnknownSlot135();
    virtual void UnknownSlot136();
    virtual void UnknownSlot137();
    virtual void UnknownSlot138();
    virtual void UnknownSlot139();
    virtual void UnknownSlot140();
    virtual void UnknownSlot141();
    virtual void UnknownSlot142();
    virtual void UnknownSlot143();
    virtual void UnknownSlot144();
    virtual void UnknownSlot145();
    virtual void UnknownSlot146();
    virtual void UnknownSlot147();
    virtual void UnknownSlot148();
    virtual void UnknownSlot149();
    virtual void UnknownSlot150();
    virtual void UnknownSlot151();
    virtual void UnknownSlot152();
    virtual void UnknownSlot153();
    virtual void UnknownSlot154();
    virtual void UnknownSlot155();
    virtual void UnknownSlot156();
    virtual void UnknownSlot157();
    virtual void UnknownSlot158();
    virtual void UnknownSlot159();
    virtual void UnknownSlot160();
    virtual void UnknownSlot161();
    virtual void UnknownSlot162();
    virtual void UnknownSlot163();
    virtual void UnknownSlot164();
    virtual void UnknownSlot165();
    virtual void UnknownSlot166();
    virtual void UnknownSlot167();
    virtual void UnknownSlot168();
    virtual void UnknownSlot169();
    virtual void UnknownSlot170();
    virtual void UnknownSlot171();
    virtual void UnknownSlot172();
    virtual void UnknownSlot173();
    virtual void UnknownSlot174();
    virtual void UnknownSlot175();
    virtual void UnknownSlot176();
    virtual void UnknownSlot177();
    virtual void UnknownSlot178();
    virtual void UnknownSlot179();
    virtual void UnknownSlot180();
    virtual void UnknownSlot181();
    virtual void UnknownSlot182();
    virtual void UnknownSlot183();
    virtual void UnknownSlot184();
    virtual void UnknownSlot185();
    virtual void UnknownSlot186();
    virtual void UnknownSlot187();
    virtual void UnknownSlot188();
    virtual void UnknownSlot189();
    virtual void UnknownSlot190();
    virtual void UnknownSlot191();
    virtual void UnknownSlot192();
    virtual void UnknownSlot193();
    virtual void UnknownSlot194();
    virtual void UnknownSlot195();
    virtual void UnknownSlot196();
    virtual void UnknownSlot197();
    virtual void UnknownSlot198();
    // Actor primary slot 199 returns the angle at Actor + 0xc8.
    virtual float GetHeading() const;
};
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"

class BSNavmeshInfo;
class BSPathingCell;
class TESRace;

// ---- reference counting --------------------------------------------------------------------------------------------

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { if (pPtr) RefManager<T>::Acquire(pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arPtr) : pPtr(arPtr.pPtr) { if (arPtr.pPtr) RefManager<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() { T* pOld = pPtr; if (pOld) RefManager<T>::Release(pOld); }

    const BSTSmartPointer& operator=(T* apObject);
    BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        T* pNew = arPtr.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew) RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld) RefManager<T>::Release(pOld);
        }
        return *this;
    }
    template <class U> BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& arPtr)
    {
        T* pOld = pPtr;
        U* pNew = arPtr.pPtr;
        if (pNew) RefManager<U>::Acquire(pNew);
        pPtr = pNew;
        if (pOld) RefManager<T>::Release(pOld);
        return *this;
    }
    void reset(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject) RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            if (pOld) RefManager<T>::Release(pOld);
        }
    }
    void reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            RefManager<T>::Release(pOld);
        }
    }

    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// a reference-counted object with a virtual destructor (the count follows the vtable)
class BSRefCountedObject : public BSIntrusiveRefCounted
{
public:
    virtual ~BSRefCountedObject() {}
};

// ---- pathing ---------------------------------------------------------------------------------------------------------

struct FindTriangleForLocationFilter;
class BSPathingLocation
{
public:
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSPathingCell* spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);

    unsigned char ucTraversalFlags;   // 0x8
    float fMinZ;   // 0xc
    float fMaxZ;   // 0x10
};

class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost) : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(0) {}

    NiPoint3 Point1;   // 0x0
    NiPoint3 Point2;   // 0xc
    float fRadius;   // 0x18
    float fCost;   // 0x1c
    int eType;   // 0x20
};

template <class T, class Allocator> class BSTArrayRefCounted : public BSTArray<T, Allocator>
{
public:
    BSTArrayRefCounted() : uiRefCount(0) {}
    ~BSTArrayRefCounted() { Clear(); }
    void Clear()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    void DecRefCount();
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        T* pItem = &static_cast<T*>(this->data)[uiIndex];
        if (pItem) *pItem = arItem;
        return uiIndex;
    }

    unsigned int uiRefCount;   // 0x18
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
public:
    ~BSPathingAvoidNodeArray() { Clear(); }
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <> struct BSTSmartPointerIntrusiveRefCount<BSPathingAvoidNodeArray>
{
    static void Acquire(BSPathingAvoidNodeArray* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(BSPathingAvoidNodeArray* apObject) { apObject->DecRefCount(); }
};

unsigned int BSTArray_Add_BSPathingAvoidNode_NiPoint3(BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>* apArray, const NiPoint3& arPoint, float afRadius, float afCost);   // BSTArray::Add<const NiPoint3&, float, float>

class BSPathingRequest : public BSRefCountedObject
{
public:
    BSPathingLocation StartLocation;   // 0x10
    unsigned char ucPad40[0x18];   // 0x40
    BSPathingLocation GoalLocation;   // 0x58
    unsigned char ucPad88[0x10];   // 0x88
    BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;   // 0x98
    unsigned char ucPada0[0x20];   // 0xa0
    float fRadius;   // 0xc0
    float fHeight;   // 0xc4
    float fFloatHeight;   // 0xc8
    unsigned char ucPadcc[0xc];   // 0xcc
    unsigned int uiDoorFlags : 2;   // 0xd8
    unsigned int eDoorUsage : 2;
    unsigned int uiOtherFlags : 28;
    unsigned char ucTraversalFlags;   // 0xdc
    unsigned char ucPaddd[0x23];   // 0xdd
    BSTSmartPointer<class IMovementParameters> spDefaultParameters;   // 0x100

    void SetStartLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = StartLocation.uiClientData;
        StartLocation = arLocation;
        StartLocation.uiClientData = ucClientData;
    }
    void SetGoalLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = GoalLocation.uiClientData;
        GoalLocation = arLocation;
        GoalLocation.uiClientData = ucClientData;
    }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    unsigned char ucPad108[0x38];   // 0x108
};

class PathingRequestFlee : public PathingRequest
{
public:
    PathingRequestFlee();
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    float fFleeDistance;   // 0x140
};

class IMovementParameters : public BSRefCountedObject
{
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    bool IsValid() const;
    float ComputeDistanceBetweenParameters(float afStart, float afEnd) const;
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class NavMeshSearchFitSphere
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();
    bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afMaxDistance, float afRadius, BSPathingLocation& arResult,
                                      BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aucTraversalFlags, bool abCheckLOS);

    unsigned char ucData[0x1a8];   // 0x8
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arPoint, TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);

    struct AddAvoidNodesForActorFunctor
    {
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& arArray, const Actor& arActor, float afDistance);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

        unsigned char ucData[0x28];   // 0x0
    };
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // the Pathing singleton

struct ProcessLists
{
    unsigned char ucPad00[0x40];   // 0x0
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandles;   // 0x40
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // the ProcessLists singleton

// the movement controller's path-following query
struct IMovementQueryPathFollowing
{
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual float GetCurrentParameter();   // +0x18
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual bool GetPathingSolution(BSTSmartPointer<BSPathingSolution>& arSolution);   // +0x38
};

class MovementControllerNPC
{
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void* QueryInterface(const void* apTypeString);   // +0x18
};

extern unsigned char IMovementQueryPathFollowing_TypeString[];   // IMovementQueryPathFollowing's type string

struct HighProcessData
{
    unsigned char ucPad000[0x2c0];   // 0x0
    AITimeStamp BumpLookTimer;   // 0x2c0
    AITimeStamp BumpWaitTimer;   // 0x2c4
    int eBumpState;   // 0x2c8
    unsigned char ucPad2cc[0x204];   // 0x2cc
    BSTSmartPointer<PathingRequest> spPathingRequest;   // 0x4d0
    unsigned char ucPad4d8[0x99];   // 0x4d8
    bool bBumpedAgain;   // 0x571
};

// Partial race layout through the observed door-usage flag.
class TESRace
{
public:
    unsigned char ucPad000[0x1a0];   // 0x0
    unsigned int uiFlags;   // 0x1a0
    bool GetFlag(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
};

extern SettingT<GameSettingCollection> fBumpReactionMinMoveDist;
extern SettingT<GameSettingCollection> fBumpReactionIdealMoveDist;
extern SettingT<GameSettingCollection> fBumpReactionMaxMoveDist;
extern SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
extern float AITimer_fTimer;   // AITimer's current time
extern float DEG_TO_RAD_AIProcess_High;   // DEG_TO_RAD
class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> pPlayer;

class HandleManager;

// Handle table lookup resolving a pointer handle into an intrusive smart pointer.
struct HandleEntry { unsigned int uiFlags; BSHandleRefObject* pObj; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        unsigned int uiBits = arHandle.iBits;
        if (!uiBits)
        {
            arspObject = (T*)0;
            return false;
        }
        unsigned int uiIdx = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIdx];
        BSHandleRefObject* pRaw = pEntry->pObj;
        T* pObj = pRaw ? static_cast<T*>(pRaw) : 0;
        arspObject = pObj;
        unsigned int uiCur = pEntry->uiFlags;
        if (!(uiCur & 0x4000000) || (uiCur & 0x3e00000) != uiAge || ((arspObject->m_uiRefCount >> 11) != uiIdx))
        {
            arHandle.iBits = 0;
            arspObject = (T*)0;
        }
        return arspObject != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<BSPathingRequest>& arspRequest);   // Actor::GetCurrentPathingSolution
bool Actor_IsPathing(Actor* apActor);   // Actor::IsPathing

static inline float GetRadius(const Actor* apActor)
{
    return apActor->DoGetMovementRadius();
}

// src: PC_PDB_2019 0x140e5bbe0
void AIProcess::ProcessBumpReaction_High(Actor* apActor)
{
    NiPointer<TESObjectREFR> sptarget;
    RefHandles::GetSmartPointer(this->hTarget, sptarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        RefHandles::GetSmartPointer(this->hTarget, sptarget);
    }

    BSTSmartPointer<BSPathingRequest> spcurrentrequest;
    Actor_GetCurrentPathingRequest(apActor, spcurrentrequest);

    bool bStop = false;
    __declspec(align(16)) NiPoint3A kOffset;
    if (sptarget && this->pHigh->spPathingRequest.get() != spcurrentrequest.get()
        && (!this->pHigh->eBumpState || this->pHigh->bBumpedAgain))
    {
        float fMinMoveDist = fBumpReactionMinMoveDist.uValue.f;
        float fIdealMoveDist = fBumpReactionIdealMoveDist.uValue.f;
        NiPoint3 kActorPos = apActor->data.Location;
        NiPoint3 kTargetPos = sptarget->data.Location;
        NiPoint3 kAway = kActorPos - kTargetPos;
        kAway.Unitize();
        kAway *= fIdealMoveDist;
        kOffset = kAway;
        __declspec(align(16)) NiPoint3A kIdealPoint(_mm_add_ps(apActor->data.Location, kOffset));
        BSPathingLocation idealLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(kIdealPoint, apActor);

        FindTriangleForLocationTraversableFilter filter(apActor->GetTraversalFlags(), 0.0f, 64.0f);
        NiPoint3 kIdealDelta;
        if (idealLocation.ResolveToClosestNavmeshAndTriangle(filter) && ((kIdealDelta = idealLocation.Location - kActorPos), kIdealDelta.Dot(kIdealDelta)) > fMinMoveDist * fMinMoveDist)
        {
            this->pHigh->spPathingRequest = new PathingRequest;
        }
        else
        {
            BSTSmartPointer<PathingRequestFlee> spflee(new PathingRequestFlee);
            this->pHigh->spPathingRequest = spflee;
            spflee->GoalLocation.uiFlags |= 2;
            spflee->fFleeDistance = fIdealMoveDist;
        }

        BSPathingAvoidNodeArray avoidNodeArray;
        Pathing::AddAvoidNodesForActorFunctor addAvoidNodes(avoidNodeArray, *apActor, fMinMoveDist);
        ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        bool bContinue = true;
        for (unsigned int i = 0; i < pLists->HighActorHandles.size && bContinue; ++i)
        {
            const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(pLists->HighActorHandles.data)[i];
            bContinue = addAvoidNodes(hActor);
        }

        float fRadius = GetRadius(apActor);
        if (pPlayer->pParentCell)
        {
            float fPlayerRadius = GetRadius(pPlayer);
            if (pPlayer->IsOnMount())
            {
                NiPointer<Actor> spmount;
                if (pPlayer->GetMount(spmount) && spmount)
                    fPlayerRadius = GetRadius(spmount);
            }
            BSTArray_Add_BSPathingAvoidNode_NiPoint3(&avoidNodeArray, (pPlayer)->data.Location, fPlayerRadius + fRadius, fPlayerRadius);
        }

        BSPathingLocation outLoc;
        NavMeshSearchFitSphere fitSphere;
        float fMaxMoveDist = fBumpReactionMaxMoveDist.uValue.f;
        if (fitSphere.FindClosestLocationForSphere(idealLocation, fMaxMoveDist - fIdealMoveDist, fRadius, outLoc, &avoidNodeArray, apActor->GetTraversalFlags(), true)
            && ((kIdealDelta = outLoc.Location - kActorPos), kIdealDelta.Dot(kIdealDelta)) > fMinMoveDist * fMinMoveDist)
        {
            idealLocation = outLoc;
        }

        this->pHigh->spPathingRequest->ucTraversalFlags = apActor->GetTraversalFlags();
        this->pHigh->spPathingRequest->SetStartLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
        this->pHigh->spPathingRequest->eDoorUsage = 2 | (apActor->pRace->GetFlag(0x100000) ? 0 : 1);
        this->pHigh->spPathingRequest->fHeight = apActor->GetHeight();
        this->pHigh->spPathingRequest->fFloatHeight = apActor->GetFloatHeight();
        float fPathingRadius = apActor->GetPathingRadius();
        this->pHigh->spPathingRequest->fRadius = fPathingRadius;

        BSTSmartPointer<BSPathingAvoidNodeArray> spavoidNodes(new BSPathingAvoidNodeArray);
        spavoidNodes->Add(BSPathingAvoidNode(sptarget->data.Location, fIdealMoveDist, fIdealMoveDist));
        this->pHigh->spPathingRequest->spAvoidNodeArray.reset(spavoidNodes.get());
        this->pHigh->spPathingRequest->SetGoalLocation(idealLocation);

        BSTSmartPointer<IMovementParameters> spparameters;
        apActor->MakeMovementParametersWalk(spparameters);
        this->pHigh->spPathingRequest->spDefaultParameters = spparameters;
        apActor->SetPathfindingGoal(this->pHigh->spPathingRequest);

        if (apActor->CanStrafe())
        {
            float fHeading = apActor->GetHeading();
            apActor->SetLookAtTarget(fHeading, 1.17549435e-38f, 1.0f, 1.0f);
        }
        AITimeStamp kNever;
        kNever.fTimeStamp = -FLT_MAX;
        this->pHigh->BumpLookTimer = kNever;
    }
    else
    {
        if (!Actor_IsPathing(apActor))
        {
            if (this->pHigh->BumpWaitTimer.fTimeStamp == -FLT_MAX)
                this->pHigh->BumpWaitTimer.fTimeStamp = AITimer_fTimer;
            else if (AITimer_fTimer - this->pHigh->BumpWaitTimer.fTimeStamp >= fBumpReactionSmallWaitTimer.uValue.f)
                bStop = true;
        }
        else
        {
            if (sptarget && this->pHigh->spPathingRequest.get() == spcurrentrequest.get())
            {
                float fMaxMoveDist = fBumpReactionMaxMoveDist.uValue.f;
                IMovementQueryPathFollowing* pPathFollowing = apActor->QMovementControllerNPC().pPtr
                    ? static_cast<IMovementQueryPathFollowing*>(apActor->QMovementControllerNPC().pPtr->QueryInterface(IMovementQueryPathFollowing_TypeString)) : 0;
                BSTSmartPointer<BSPathingSolution> sppathingSolution;
                if (pPathFollowing && pPathFollowing->GetPathingSolution(sppathingSolution) && sppathingSolution->IsValid())
                {
                    if (sppathingSolution->ComputeDistanceBetweenParameters(0.0f, pPathFollowing->GetCurrentParameter()) > fMaxMoveDist)
                        bStop = true;
                }
                else
                {
                    NiPoint3 kActorPos = apActor->data.Location;
                    NiPoint3 kDelta = kActorPos - sptarget->data.Location;
                    if (kDelta * kDelta > fMaxMoveDist * fMaxMoveDist)
                        bStop = true;
                }
            }
            if (apActor->GetRequiresIdleStop() && !apActor->GetMoving())
                StopCurrentIdle(*apActor, true, true);
        }

        if (bStop)
        {
            apActor->StopMoving(1.0f);
            apActor->ClearLookAtTarget();
            AddToProcedureIndexRunning(apActor, 1);
            if (this->pHigh)
                this->pHigh->eBumpState = -1;
            AITimeStamp kNever;
            kNever.fTimeStamp = -FLT_MAX;
            this->pHigh->BumpWaitTimer = kNever;
            this->pHigh->spPathingRequest.reset();
            if (sptarget && !apActor->CanStrafe())
                apActor->RequestRotate(sptarget->data.Location, fHeadingMarkerAngleTolerance.uValue.f * DEG_TO_RAD_AIProcess_High);
        }
    }
}
