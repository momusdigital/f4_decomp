#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSPointerHandle.h"

class TESObjectREFR;

// src: PDB 1.10.155 (the handle of a reference declares its own copy constructor and copy assignment, so it is
// returned and passed by value through an address)
template <> class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& aRhs) { iBits = aRhs.iBits; }
    // Q14: a reference handle built from another handle of the same manager (an actor's handle or hNull)
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& aRhs) { iBits = aRhs.iBits; }
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }
};

#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "Modifiers.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSSimpleList.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "OBJ_REFR.h"
#include <intrin.h>

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_RESTRAINED = 6
};

// src: PDB layout of ActorState (size 0x10); slots 35 to 37 named from Actor's overrides
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual bool SetInIronSightsImpl(bool abSighted);
    virtual void SetReloadingImpl(bool __formal);
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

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

// src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
class BGSWorldLocation
{
public:
    BGSWorldLocation(const BGSWorldLocation& aLocation) : Point(aLocation.Point), pSpace(aLocation.pSpace) {}

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155 (Clear, DestructItems of the scrap-allocated array; its destructor frees the buffer)
template <class TElement, class TAllocator> class BSTArray;

template <class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }
};

template <class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

enum COMBAT_WEAPON_TYPE;
enum WEAPON_TYPE;
enum DEFAULT_OBJECT;
struct LOADED_REF_DATA;
class BGSInventoryList;
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, T2, T3) are ours; bytes no
// member names are gaps named by their offset)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSNavmeshInfo;
class BSPathingLocation;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatNavmeshSearch;
class CombatObject;
class CombatObjectBase;
class CombatObjectSaveLoadManager;
class CombatPathController;
class CombatSuppressiveFireBehavior;
class HandleManager;
template <class T0> class CombatFlagsT;
template <class T0, class T1> class BSTArray;

#include "NiPointer.h"
// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the class template, the constructors, the destructor, the assignment, the dereference, the
// member at its offset, the size, 0x8)
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) : pPtr(aRhs.pPtr) { T1<T0>::Acquire(aRhs.pPtr); }
    BSTSmartPointer(T0* apRhs) : pPtr(apRhs) { T1<T0>::Acquire(apRhs); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs)
    {
        T0* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            T1<T0>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer<T0, T1>& operator=(T0* apPtr)
    {
        T0* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            T1<T0>::Acquire(apPtr);
            pPtr = apPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    T0* operator->() const { return pPtr; }
    operator T0*() const { return pPtr; }

    T0* pPtr;
};
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class CFilter;
class AIProcess;
class ActiveEffectList;
class Actor;
struct ActorCPMEvent;
class ActorCause;
class ActorMagicCaster;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorMover;
class ActorValueInfo;
class AlchemyItem;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BSFixedString;
struct BSMovementDataChangedEvent;
class BSPathingLocation;
class BSPathingRequest;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class CombatGroup;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class HandleManager;
class IMovementParameters;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MovementControllerNPC;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessageUpdateRequestImmediate;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class PerkEntryVisitor;
class Perks;
class Projectile;
enum RESET_3D_FLAGS;
enum SIT_SLEEP_STATE;
class SpellItem;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFaction;
class TESForm;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem   // the PDB's BGSInventoryItem is a class: this namespace scope only names the nested type (decorated names are the same)
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CannotCastReason;
    enum CastingSource;
}
namespace Movement
{
    struct MaxSpeeds;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template <class T0> class BGSObjectInstanceT;
template <class T0, class T1> class BSPointerHandle;
template <class T0, class T1> class BSPointerHandleManagerInterface;
template <class T0> class BSPointerHandleSmartPointer;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0> class BSTEventSource;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    BGSWorldLocation GetWorldLocation() const;

    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
protected:
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
private:
    friend class Actor;
    static TESObjectREFR* pPlayerRefr;
public:

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool GetLoadedDataFlag(unsigned int auiFlag) const;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* ap3D);
    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckCrimeFaction) const;
    TESForm* GetOwner() const;
    void AddReferenceItem(TESObjectREFR* apRef, int aiCount);
    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeCombatType, WEAPON_TYPE aeType, bool abCheckAmmo, float* apfOutDamage) const;
    unsigned int GetInventoryItemStack(const BGSObjectInstance& arInstance) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned int, Actor> (the parameter names are ours), the constructors, members at their offsets, the size, 0x4)
template <class T0, class T1>
class NiTFlags
{
public:
    NiTFlags();
    NiTFlags(const T0&);

    T0 Flags;
};


class BGSListForm;
class CachedValues;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectstoAcquire;
class ActorKnowledge;
enum FIGHT_REACTION { FIGHT_REACTION_NEUTRAL, FIGHT_REACTION_ENEMY, FIGHT_REACTION_ALLY, FIGHT_REACTION_FRIEND, FIGHT_REACTION_COUNT };

// src: PDB 1.10.155 (the members at their offsets, the size, 0xe8; GetCommandingActor, GetEndAlarm and
// CreateActorKnowledge with their parameters); a private copy because the shared header declares no methods
class AIProcess
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    bool IsRunningRunOnce() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e2a230() const;   // GetIdleTarget
    TESPackage* FUN_140e2a710() const;   // GetPackageThatIsRunning
    bool FUN_140e3b010() const;   // GetCommandWorkShopState
    ActorPackage* GetActorPackageThatIsRunning();
    void SetCurrentPackage(TESPackage* apPackage, Actor* apActor);
    TESPackage* FUN_140e72bb0() const;   // GetRunOncePackage
    void ComputeLastTimeProcessed();
    void ClearRunOncePackage(Actor& arActor);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abClear);
    void SavePackageToExtraData(Actor* apActor);
    bhkCharacterController* GetCharController();
    NiAVObject* FUN_140e78520();   // GetTorsoNode

    // Q14: the package data in use: the running actor package when one runs, else the current one when it has a package
    ActorPackage* GetCurrentActorPackage(const Actor* apActor);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

// src: PDB 1.10.155 (bases, the destructor, the constructors, virtual slots 198 to 306 (overload groups in descending slot order), the overrides declared, parameter names, members at their offsets, static members, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);

    virtual ~Actor();
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController& arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const;
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void GoToPrison(TESFaction*, bool, bool);
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction*, bool, bool);
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag);
    virtual bool GetCannibal();
    virtual void SetCannibal(bool);
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void InitiateCannibalPackage(Actor* apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const;
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    virtual void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup* GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup* apGroup);
    virtual bool CheckValidTarget(TESObjectREFR& arRef) const;
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor* SetUpTalkingActivatorActor(Actor* apTarget, Actor*& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR* apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL* apcell, TESObjectREFR* apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents();
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE);
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo*, float, TESForm*);
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction* apFaction) const;
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;
    virtual void ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor& arVisitor) const;
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual bool IsPowerAttackCoolingDown() const;
    virtual void HandleHealthDamage(Actor* apAttacker, float afDamage);
    virtual bool QSpeakingDone() const;
    virtual void SetSpeakingDone(bool abDone);
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    virtual void CreateMovementController();
    virtual bool ShouldPivotToFaceCamera() const;
    virtual BGSKeyword* GetSpeakingAnimArchType();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant);
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
public:
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason);
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLastRiddenMount() const;
    virtual bool CalculateCachedOwnerIsUndead() const;
    virtual bool CalculateCachedOwnerIsNPC() const;
    virtual bool SetSneaking(bool abSneaking);
    virtual void ResetHavokPhysics();
    virtual bool ShouldDoCharacterUpdate() const;
    virtual bool GetAnimationCanBeInterpolated() const;
    virtual const BSFixedString& GetResponseString() const;
protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);
public:
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(bhkCharacterController* apCharController);
    virtual bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData& arData, float afDelta, ActorMotionFeedbackOutput& arRetData);
    virtual bool UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput& arData);
protected:
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
public:
    virtual void WornArmorChanged(const BGSObjectInstance& arObject);
protected:
    virtual void ProcessTracking(float afDelta, NiAVObject* ap3d);
    virtual void CreateActorMover();
    virtual void DestroyActorMover();
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const;
protected:
    virtual float CheckClampDamageModifier(const ActorValueInfo& arInfo, float afDelta);
public:
    virtual void ValidateNewPath(const MovementMessageNewPath&);
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList* GetActiveEffectList();
protected:
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterStateChangeEvent& arEventC, BSTEventSource<bhkCharacterStateChangeEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const bhkNonSupportContactEvent& arEventC, BSTEventSource<bhkNonSupportContactEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent& arEventC, BSTEventSource<bhkCharacterMoveFinishEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent& arEventC, BSTEventSource<BSTransformDeltaEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSSubGraphActivationUpdate& arEventC, BSTEventSource<BSSubGraphActivationUpdate>*);
    virtual BSEventNotifyControl ProcessEvent(const BSMovementDataChangedEvent&, BSTEventSource<BSMovementDataChangedEvent>*);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
protected:
    virtual bool SetInIronSightsImpl(bool abSighted);
public:
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arRetLocation) const;
    virtual void DoGetLocation(NiPoint3& arRetLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arRetAngles) const;
    virtual void DoGetMovementRotation(NiPoint3& arRetMovementRotation) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;
    virtual float DoGetMovementHeight() const;
public:
    virtual float DoGetMovementPitch() const;
    virtual void DoGetLookingLocation(NiPoint3& arLocation) const;
protected:
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& aspParameters) const;
public:
    virtual const IMovementParameters& DoGetDefaultMovementParameters() const;
protected:
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
public:
    virtual int DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;
    virtual unsigned int DoGetCollisionFilter() const;
protected:
    virtual bool DoCanRotate() const;
public:
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) const;
protected:
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;
public:
    virtual bool DoGetFaceTargetAllowRoll() const;
protected:
    virtual bool DoShouldDecelerateToStop(const float afCurrentSpeedC, float& arfNonDecelerateStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arMaxAngles) const;
public:
    virtual bool DoIsHovering() const;
    virtual void DoPostAnimationChannelUpdate();


    float GetVATSTargetVisible(TESObjectREFR* apTarget, float afAngle);
    // Q14: the process accessor, inline
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    // Q14: the collision filter of the actor's character controller, the empty filter without one
    CFilter GetCollisionFilter() const;
    bool IsFleeing();
    void EndInterruptPackage(bool abForce);
    bool IsInSittingSleepingState(bool abCheckWanting);
    void ClearPath();
    // Q14: the commanding actor's handle, hNull without a process
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActorHandle() const;
    // Q14: the reference the actor is looking at: its combat target while fighting, else the idle target
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLookTarget();
    // Q14: the package the process is running, none without a process
    TESPackage* GetCurrentPackage() const;

    static bool bAllPointsVisible;
    static const unsigned int uiTypeID;

    NiTFlags<unsigned int, Actor> m_uFlags;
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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;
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
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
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
};

#include "hkcdRay.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <DirectXMath.h>

// src: PDB 1.10.155 (the collision layers this function names)
enum COL_LAYER
{
    L_UNIDENTIFIED = 0,
    L_COUNT = 0x40
};

// src: PDB 1.10.155 (class CFilter: the member, the size, 0x4)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    explicit CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (struct hknpCollisionResult and its body info: members at their offsets, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: PDB 1.10.155 (class hknpCollisionQueryCollector: virtual slots, members at their offsets, the size, 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

// src: PDB 1.10.155 (class hknpAllHitsCollector: the hits in place, the size, 0x3f0)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    hknpAllHitsCollector() { reset(); }
    virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery and its filter data: members at their offsets, the size, 0x20)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_userData(0) {}

    hkUint16 m_materialId;               // 00
    hkUint32 m_collisionFilterInfo;      // 04
    hkUint64 m_userData;                 // 08
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    void* m_filter;                      // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint8 m_levelOfDetail;             // 18
};

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}

    hkcdRay m_ray;                       // 20
    hkUint32 m_flags;                    // 50
};

class hknpBSWorld : public hkReferencedObject
{
};

// src: PDB 1.10.155 (class bhkPickData: members at their offsets, the size, 0xe0; the constructor from a filter and two
// points, its kept copy 0x140de2bc0)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_ALL_HITS = 0,
        COLLECTOR_CLOSEST = 3
    };

    bhkPickData(CFilter aFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo)
        : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_CLOSEST), IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
    {
        npCastQuery.m_filterData.m_collisionFilterInfo = aFilter.uiFilter;
        SetStartEnd(arFrom, arTo);
    }

    // Q14: m_origin stored after invDirection to keep kstart/kend in the original registers
    void SetStartEnd(const NiPoint3A& arFrom, const NiPoint3A& arTo)
    {
        hkVector4f kstart;
        kstart.m_quad = _mm_and_ps(_mm_mul_ps(arFrom, DAT_145ac67d0), DirectX::g_XMMask3);
        hkVector4f kend;
        kend.m_quad = _mm_and_ps(_mm_mul_ps(arTo, DAT_145ac67d0), DirectX::g_XMMask3);
        hkcdRay& rray = npCastQuery.m_ray;
        hkVector4f kdir;
        kdir.setSub(kend, kstart);
        rray.m_direction.setXYZ_W(kdir, hkSimdReal::getConstant<HK_QUADREAL_1>());
        rray.m_direction.zeroIfTrue(rray.m_direction.equalZero());
        hkVector4f kinvDirection;
        kinvDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rray.m_direction);
        kinvDirection.setInt24W(rray.m_direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        rray.m_invDirection = kinvDirection;
        rray.m_origin = kstart;
    }

    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;
    float GetHitFraction(const hknpRayCastQueryResult& arResult) const;
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const;

    static const __m128 DAT_145ac67d0;   // vBS2HkScaleSC

    hknpRayCastQuery npCastQuery;                  // 00
    hknpRayCastQueryResult npResult;               // 60
    hkRefPtr<const hknpBSWorld> spCastWorld;       // c0
    unsigned __int64 CustomCollideLayers;          // c8
    hknpCollisionQueryCollector* pnpCollector;     // d0
    COLLECTOR_TYPE eCollectorType;                 // d8
    bool IncrementPickTime;                        // dc
    bool AllowFailedPicks;                         // dd
    bool bPickFailed;                              // de
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class bhkCollisionFilter
{
public:
    bool FindLayerByName(const BSFixedString& arName, COL_LAYER& arLayer) const;
};

// the map binds this address to bhkNPCollisionObject::GetCollisionFilterInfo (an identical body)
class bhkCharacterController
{
public:
    CFilter FUN_141d80640() const;
};

namespace
{
    void CalcCameraShotDirection(NiPoint3A& arDirection, Actor* apActor, TESObjectREFR* apTarget, float afAngle);
}

class PlayerCamera
{
    friend class Actor;
    friend void ::CalcCameraShotDirection(NiPoint3A& arDirection, Actor* apActor, TESObjectREFR* apTarget, float afAngle);
    bool QCameraEquals(unsigned int auiCamera) const;
public:
    void FUN_14124bfa0(NiPointer<TESObjectREFR>& arTarget) const;
};

class PlayerCharacter : public Actor
{
};

extern PlayerCamera* DAT_1458ceb28;            // PlayerCamera::pinstanceS
extern bhkCollisionFilter* DAT_1458e0ad8;      // bhkCollisionFilter::pinstanceS
extern COL_LAYER DAT_1437925c0;                // eFXColliderLayer
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance;
extern SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount;
extern SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset;

// stand-in: the singleton whose reference at 0x38 is the camera's target outside the VATS camera
class CameraTargetOwner
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    TESObjectREFR* pTarget;   // 38
};
extern CameraTargetOwner* DAT_1459d9850;

// src: PC_PDB_2019 0x140187f70 (NiMatrix3::MakeZRotation, inline in the game)
void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    *reinterpret_cast<DirectX::XMVECTOR*>(&m_pEntry[0]) = kRotation.r[0];
    *reinterpret_cast<DirectX::XMVECTOR*>(&m_pEntry[1]) = kRotation.r[1];
    *reinterpret_cast<DirectX::XMVECTOR*>(&m_pEntry[2]) = kRotation.r[2];
}

namespace
{
    // src: PC_PDB_2019 0x140dca9d0
    // Q14: the same-unit callee's body ahead of the caller, so the caller knows the direction is only written
    void CalcCameraShotDirection(NiPoint3A& arDirection, Actor* apActor, TESObjectREFR* apTarget, float afAngle)
    {
        if (!apActor)
        {
            arDirection = NiPoint3::ZERO;
            return;
        }
        NiPointer<TESObjectREFR> spcameraTarget;
        if (DAT_1458ceb28->QCameraEquals(12))
            DAT_1458ceb28->FUN_14124bfa0(spcameraTarget);
        else
            spcameraTarget = DAT_1459d9850->pTarget;
        float fheading;
        if (spcameraTarget == apActor && apTarget && apActor != apTarget)
            fheading = (apTarget->data.Location - apActor->data.Location).GetZAngleFromVector() + afAngle;
        else if (apTarget && spcameraTarget == apTarget && apActor != apTarget)
            fheading = (apTarget->data.Location - apActor->data.Location).GetZAngleFromVector() - afAngle;
        else
            fheading = apActor->GetHeading() + afAngle;
        NiMatrix3 krotation;
        krotation.MakeZRotation(fheading);
        arDirection = *reinterpret_cast<const __m128*>(&krotation.m_pEntry[1]);
    }
}

inline CFilter Actor::GetCollisionFilter() const
{
    bhkCharacterController* pcontroller;
    return pCurrentProcess && (pcontroller = pCurrentProcess->GetCharController()) != 0 ? pcontroller->FUN_141d80640() : CFilter();
}

// Q14: the engine's SIMD point arithmetic
inline NiPoint3A operator*(const NiPoint3A& arPoint, float afScale)
{
    __declspec(align(16)) NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_mul_ps(_mm_set_ps1(afScale), _mm_load_ps(&arPoint.x)));
    return kResult;
}

inline NiPoint3A operator+(const NiPoint3A& arA, const NiPoint3A& arB)
{
    __declspec(align(16)) NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_add_ps(arA, arB));
    return NiPoint3A(_mm_load_ps(&kResult.x));
}

extern const __m128 DAT_142c4a520;   // DirectX::g_XMInfinity

// Q14: the length of a SIMD point, zero when infinite
inline float LengthA(const NiPoint3A& arPoint)
{
    DirectX::XMVECTOR length = DirectX::XMVector3Length(arPoint);
    return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(length, DAT_142c4a520), length));
}

inline NiPoint3A SubtractPoints(const NiPoint3A& arA, const NiPoint3A& arB)
{
    __declspec(align(16)) NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_sub_ps(arA, arB));
    return kResult;
}

// Q14: aligned SIMD point copy through stack temporary matching the game's NiPoint3A assignment
inline NiPoint3A StoreAndLoad(const __m128& v)
{
    __declspec(align(16)) NiPoint3A kResult;
    _mm_store_ps(&kResult.x, v);
    return NiPoint3A(_mm_load_ps(&kResult.x));
}
// src: PC_PDB_2019 0x140da7b00
float Actor::GetVATSTargetVisible(TESObjectREFR* apTarget, float afAngle)
{
    if (!apTarget || !apTarget->Get3D())
        return 0.0f;

    __declspec(align(16)) NiPoint3A cameraPosBase = GetLookingAtLocation();
    cameraPosBase.z += fDialogueSmartCameraCheckHeightOffset.uValue.f;
    __declspec(align(16)) NiPoint3A offset;
    CalcCameraShotDirection(offset, this, apTarget, afAngle);

    Actor* ptargetActor = apTarget->cFormType == 0x41 ? static_cast<Actor*>(apTarget) : 0;
    AIProcess* ptargetProcess = ptargetActor ? ptargetActor->GetCurrentProcess() : 0;
    NiAVObject* ptorso = ptargetProcess ? ptargetProcess->FUN_140e78520() : 0;
    const __declspec(align(16)) NiPoint3A targetPos = ptorso ? ptorso->m_kWorld.m_Translate : apTarget->Get3D()->m_kWorldBound.m_kCenter;

    bool bblocked = false;
    float fvisible = 0.0f;
    for (int i = 0; !bblocked && i < fVATSSmartCameraCheckStepCount.uValue.f; ++i)
    {
        float fdistance = fVATSSmartCameraCheckStepDistance.uValue.f * (i + 1);
        const __declspec(align(16)) NiPoint3A fromPos = offset * fdistance + cameraPosBase;
        CFilter filter((GetLoadedDataFlag(1) ? GetCollisionFilter().GetSystemGroup() : 6) << 16);
        unsigned int uicount = DAT_1458ceb28->QCameraEquals(12) ? 1 : 2;
        for (unsigned int j = 0; j < uicount; ++j)
        {
            __declspec(align(16)) NiPoint3A toPos = StoreAndLoad(j == 0 ? _mm_load_ps(&targetPos.x) : _mm_add_ps(offset * fdistance, _mm_load_ps(&targetPos.x)));
            bhkPickData pd(filter, fromPos, toPos);
            pd.npCastQuery.m_flags = 4;
            hknpAllHitsCollector collector;
            pd.pnpCollector = &collector;
            pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;
            if (DAT_1437925c0 == L_COUNT)
            {
                // Q14: the filter singleton read before the name is built
                const bhkCollisionFilter* pcollisionFilter = DAT_1458e0ad8;
                if (!pcollisionFilter->FindLayerByName(BSFixedString("L_FXCOLLIDER"), DAT_1437925c0))
                    DAT_1437925c0 = L_UNIDENTIFIED;
            }
            pd.CustomCollideLayers = (1ull << DAT_1437925c0) | 0x1027413631full;
            TESObjectCELL* pcell = pPlayer->pParentCell;
            pcell->GetbhkWorld()->PickObject(pd);

            for (int k = 0; !bblocked && k < collector.m_hits.getSize(); ++k)
            {
                const hknpRayCastQueryResult& rhit = static_cast<const hknpRayCastQueryResult&>(collector.m_hits[k]);
                NiAVObject* phit3D = pd.GetNiAVObject(rhit);
                NiPointer<TESObjectREFR> sphitRef(TESObjectREFR::FindReferenceFor3D(phit3D));
                if (phit3D && !pd.IsHitTriggerVolume(rhit) && sphitRef != apTarget)
                {
                    bblocked = true;
                    if (!DAT_1458ceb28->QCameraEquals(12))
                    {
                        float fhitFraction = pd.GetHitFraction(rhit);
                        if (fhitFraction > 0.85f)
                            bblocked = false;
                        Actor* phitActor = sphitRef ? (sphitRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sphitRef)) : 0) : 0;
                        if (phitActor && LengthA(SubtractPoints(toPos, fromPos)) * fhitFraction > 256.0f)
                            bblocked = false;
                    }
                }
            }

            if (!bblocked)
                j = uicount;
            else if (j == 0 && uicount > 1)
                bblocked = false;
        }

        if (!bblocked)
            fvisible = fVATSSmartCameraCheckStepDistance.uValue.f * (i + 1);
    }

    return fvisible;
}
