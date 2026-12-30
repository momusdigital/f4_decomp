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


    float GetHeight() const;
    CFilter GetCollisionFilter() const;
    ActorKnowledge* GetActorKnowledge(Actor* apTarget);
    // the map binds this address to Actor::GetActorWidthOrRefDiameter (called directly)
    float FUN_140d86590() const;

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
#include "Setting.h"
#include <math.h>
#include <algorithm>
#include <DirectXMath.h>

// src: PDB 1.10.155 (class CFilter: the member, the size, 0x4)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}

    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

// the detection data an actor's knowledge points to (members as far as this function reads them)
struct ActorKnowledgeData
{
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
    unsigned int uiFlags;   // 50
};

class ActorKnowledge
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ActorKnowledgeData* pData;   // 28
};

class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10; members iHandleEntryBits,
// spPointer; IsValid / QAge / IsInUse)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the handle manager interface, GetSmartPointer)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (members, the filter data defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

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

    const void* m_filter;                // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint8 m_levelOfDetail;             // 18
};

// Q14: Keep the reciprocal estimate in the endpoint helper and refine a copy of the direction.
// The inverse uses a signed maximum for zero lanes, then stores the direction mask in w.
static inline void RefineReciprocal(__m128& reciprocal, hkVector4fParameter direction, __m128& estimate)
{
    estimate = _mm_rcp_ps(direction.m_quad);
    const __m128 product = _mm_mul_ps(direction.m_quad, estimate);
    const __m128 correction = _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatTwo), product);
    reciprocal = _mm_mul_ps(estimate, correction);
}

static inline void SetInverse(hkVector4f& invDirection, hkVector4fParameter direction, __m128& estimate)
{
    const __m128 zeros = _mm_cmpeq_ps(direction.m_quad, _mm_setzero_ps());
    const hkVector4f input = direction;
    __m128& reciprocal = invDirection.m_quad;
    RefineReciprocal(reciprocal, input, estimate);
    const __m128 maxValue = _mm_set1_ps(3.40282e+38f);
    const __m128i signBits = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
    const __m128 signedMax = _mm_xor_ps(maxValue, _mm_castsi128_ps(signBits));
    const __m128 inverse = _mm_andnot_ps(zeros, reciprocal);
    invDirection.m_quad = _mm_or_ps(_mm_and_ps(zeros, signedMax), inverse);
}

inline void SetRayDirection(hkcdRay& arRay, hkVector4fParameter aDirection, hkSimdFloat32Parameter aFraction, __m128& estimate)
{
    hkVector4f direction;
    direction.setXYZ_W(aDirection, aFraction);
    direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), direction.m_quad), direction.m_quad);
    hkVector4f invDirection;
    SetInverse(invDirection, direction, estimate);
    invDirection.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    arRay.m_direction = direction;
    arRay.m_invDirection = invDirection;
}

inline void SetRayEndPoints(hkcdRay& arRay, hkVector4fParameter aStart, hkVector4fParameter aEnd)
{
    hkVector4f direction;
    direction.setSub(aEnd, aStart);
    __m128 estimate;
    SetRayDirection(arRay, direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), estimate);
    arRay.m_origin = aStart;
}

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}

    hkcdRay m_ray;                       // 20
    hkUint32 m_flags;                    // 50
};

class hknpShape : public hkReferencedObject
{
};

// src: PDB 1.10.155 (members, the constructor from a ray query)
class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& arRayQuery, unsigned char aucAllowMultipleHitPerCollidable);

    hkVector4f From;                       // 00
    hkVector4f To;                         // 10
    hkVector4f Vec;                        // 20
    unsigned __int64 CustomCollideLayers;  // 30
    hkRefPtr<const hknpShape> spShape;     // 38
    unsigned int uiFilter;                 // 40
    unsigned int uiFlags;                  // 44
    unsigned int uiResultIdx;              // 48
};

// src: PDB 1.10.155 (member)
struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle() {}

    bool IsValid() const { return ullData != 0xffffffffffffffffull; }
    void Invalidate() { ullData = 0xffffffffffffffffull; }

    unsigned __int64 ullData;
};

// src: PDB 1.10.155 (members)
struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : pHits(0), uiNumHits(0), eType(7) {}
    bool HasHit() const;

    void* pHits;
    unsigned int uiNumHits;
    unsigned int eType;
};

namespace bhkCollisionQuery
{
    enum ResultsState
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2,
        RESULTS_FAILED = 3
    };

    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& arRequest);
    ResultsState GetResults(const bhkCollisionQueryResultHandle& arHandle, bhkCollisionQueryResult& arResult, bhkCollisionQueryRequest* apRequest);
}

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE = 0,
    LOS_LOCATION_HEAD = 1,
    LOS_LOCATION_TORSO = 2,
    LOS_LOCATION_FEET = 3
};

extern SettingT<INISettingCollection> fMagnetismMinActorWidth;
extern SettingT<INISettingCollection> fMagnetismMaxActorDistance;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderWidth;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderHeight;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult;

extern const float DAT_143796d58;    // RAD_TO_DEG
extern const float DAT_145ac8d90;    // fBS2HkScaleSC
extern const __m128 DAT_145ac8dc0;   // vBS2HkScaleSC
extern const __m128 DAT_142c4a520;   // DirectX::g_XMInfinity

// the actor of the last line-of-sight query and the query itself
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145ac8da0;
extern bhkCollisionQueryResultHandle DAT_143797100;

// Q14: a game point to a Havok vector, scaled member by member with a zero w
inline void NiPoint3ToHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x * DAT_145ac8d90;
    arVector.m_quad.m128_f32[1] = arPoint.y * DAT_145ac8d90;
    arVector.m_quad.m128_f32[2] = arPoint.z * DAT_145ac8d90;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// Q14: a point copied into the first three lanes of a 16-byte aligned vector (the shared NiPoint3A declares no
// alignment, so its temporaries would be read unaligned)
inline void SetPoint(DirectX::XMVECTOR& arVector, const NiPoint3& arPoint)
{
    arVector.m128_f32[0] = arPoint.x;
    arVector.m128_f32[1] = arPoint.y;
    arVector.m128_f32[2] = arPoint.z;
}

inline DirectX::XMVECTOR ToVector(const NiPoint3& arPoint)
{
    DirectX::XMVECTOR kVector;
    SetPoint(kVector, arPoint);
    return kVector;
}

// Q14: the length of a SIMD point, zero when infinite
inline float LengthA(DirectX::FXMVECTOR aPoint)
{
    DirectX::XMVECTOR length = DirectX::XMVector3Length(aPoint);
    return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(length, DAT_142c4a520), length));
}

// Q14: the larger of two values, by value
template <class T> inline T NiMax(T a, T b)
{
    return a > b ? a : b;
}

// Q14: a flag bit read through an inline bit-number helper
template <class T> inline bool TestBit(T aFlags, unsigned int auiBit)
{
    return ((aFlags >> auiBit) & 1) != 0;
}

// Q14: a flag set or cleared through an inline setter
inline void SetFlag(unsigned int& aruiFlags, unsigned int auiMask, bool abSet)
{
    aruiFlags &= ~auiMask;
    if (abSet)
        aruiFlags |= auiMask;
}

inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

namespace PlayerMagnetismUtil
{
    // src: PC_PDB_2019 class layout (size 0x50)
    class ActorTargetFinder
    {
    public:
        bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor);

        NiPointer<Actor> spActorTarget;   // 00
        NiPointer<Actor> spAutoAimActor;  // 08
        NiPoint3 AimingPos;               // 10
        NiPoint3 AimingDir;               // 1c
        NiPoint3 AimingDirPerpXY;         // 28
        NiPoint3 AimingDirUp;             // 34
        float fBestTargetScore;           // 40
        float fAimingPosProjUp;           // 44
        bool bIsValid;                    // 48
    };
}

// src: PC_PDB_2019 0x140f00bd0
bool PlayerMagnetismUtil::ActorTargetFinder::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (bIsValid && spactor && !spactor->IsDead(false) && spactor->Get3D())
    {
        float fheight = spactor->GetHeight();
        const float fhalfHeight = fheight * 0.5f;
        float fangle = 0.0f;
        DirectX::XMVECTOR targetDir = _mm_sub_ps(spactor->data.Location, ToVector(AimingPos));
        targetDir.m128_f32[2] += fhalfHeight;
        float fforward = DirectX::XMVectorGetX(DirectX::XMVector3Dot(ToVector(AimingDir), targetDir));
        if (fforward > 0.0f &&
            DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(targetDir)) <= fMagnetismMaxActorDistance.Float() * fMagnetismMaxActorDistance.Float())
        {
            float fside = DirectX::XMVectorGetX(DirectX::XMVector3Dot(ToVector(AimingDirPerpXY), targetDir));
            float fwidth = NiMax(fMagnetismMinActorWidth.Float(), spactor->FUN_140d86590());
            float fhalfWidth = fwidth * 0.5f;

            float fdist = LengthA(_mm_load_ps(targetDir.m128_f32));
            float fclamped = fdist > fMagnetismFalloffBorderMaxRange.Float() ? fMagnetismFalloffBorderMaxRange.Float()
                : (fdist < fMagnetismFalloffBorderMinRange.Float() ? fMagnetismFalloffBorderMinRange.Float() : fdist);
            float fmult = (fclamped - fMagnetismFalloffBorderMinRange.Float()) / (fMagnetismFalloffBorderMaxRange.Float() - fMagnetismFalloffBorderMinRange.Float())
                * (fMagnetismFalloffBorderMaxMult.Float() - fMagnetismFalloffBorderMinMult.Float()) + fMagnetismFalloffBorderMinMult.Float();
            float fborderWidth = (fMagnetismFalloffBorderWidth.Float() + fhalfWidth) * fmult;
            if (fside >= -fborderWidth && fside <= fborderWidth)
            {
                float fborderHeight = fMagnetismFalloffBorderHeight.Float() * fmult;
                NiPoint3 bottom(spactor->data.Location.x, spactor->data.Location.y, spactor->data.Location.z - fborderHeight);
                float fbottom = bottom.Dot(AimingDirUp);
                bottom.z += spactor->GetHeight() + fborderHeight * 2.0f;
                if (fAimingPosProjUp >= fbottom && fAimingPosProjUp <= bottom.Dot(AimingDirUp))
                {
                    ActorKnowledge* pknowledge = pPlayer->GetActorKnowledge(spactor);
                    bool bvisible = pknowledge && pknowledge->pData && TestBit(pknowledge->pData->uiFlags, 3);
                    if (!bvisible && spactor == spAutoAimActor)
                    {
                        if (!(ahActor == DAT_145ac8da0))
                        {
                            DAT_145ac8da0 = ahActor;
                            DAT_143797100.Invalidate();
                        }
                        else if (DAT_143797100.IsValid())
                        {
                            bhkCollisionQueryResult result;
                            bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(DAT_143797100, result, 0);
                            if (eState == bhkCollisionQuery::RESULTS_READY)
                            {
                                bvisible = !result.HasHit();
                                DAT_143797100.Invalidate();
                            }
                            else if (eState == bhkCollisionQuery::RESULTS_FAILED)
                            {
                                DAT_143797100.Invalidate();
                            }
                        }

                        if (!DAT_143797100.IsValid())
                        {
                            NiPointer<NiAVObject> sptorso(spactor->pCurrentProcess ? spactor->pCurrentProcess->FUN_140e78520() : 0);
                            DirectX::XMVECTOR raycastTo;
                            if (sptorso)
                                SetPoint(raycastTo, sptorso->m_kWorld.m_Translate);
                            else
                                SetPoint(raycastTo, spactor->CalculateLOSLocation(LOS_LOCATION_FEET));

                            hkVector4f raycastOriginHK;
                            NiPoint3ToHkVector(AimingPos, raycastOriginHK);
                            hknpRayCastQuery raycastInput;
                            hkVector4f raycastToHK;
                            raycastToHK.m_quad = _mm_and_ps(_mm_mul_ps(raycastTo, DAT_145ac8dc0), DirectX::g_XMMask3);
                            SetRayEndPoints(raycastInput.m_ray, raycastOriginHK, raycastToHK);
                            raycastInput.m_filterData.m_collisionFilterInfo = spactor->GetCollisionFilter().GetSystemGroup() << 16;

                            bhkCollisionQueryRequest req(raycastInput, 1);
                            SetFlag(req.uiFlags, 0x80, true);
                            req.CustomCollideLayers = 0x28026617;
                            DAT_143797100 = bhkCollisionQuery::RequestQuery(req);
                        }
                    }

                    if (bvisible)
                    {
                        if (fdist > 0.0f)
                            fangle = NiACos(fforward / fdist) * DAT_143796d58;
                        if (fangle < fBestTargetScore)
                        {
                            fBestTargetScore = fangle;
                            spActorTarget = spactor;
                        }
                    }
                }
            }
        }
    }
    return true;
}
