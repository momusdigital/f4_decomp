#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"

class TESObjectREFR;

// src: PDB 1.10.155 (the handle of a reference declares its own copy constructor and copy assignment, so it is
// returned and passed by value through an address)
template <> class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& aRhs) { iBits = aRhs.iBits; }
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
#include "NiExtraData.h"
#include "NiObject.h"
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
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BShkbAnimationGraph;
template<class T0> class BSScrapArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (the shared layout; slot 4 named from its use here: it fills a smart pointer to the graph manager)
class IAnimationGraphManagerHolder
{
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const { return GetAnimationGraphManagerImpl(arspManager); }
    virtual ~IAnimationGraphManagerHolder();   // slot 0 (+0x0)
protected:
    virtual bool NotifyAnimationGraphImpl(BSFixedString const & arEventName);   // slot 1 (+0x8)
private:
    virtual void ModifyInitialAnimationStateImpl(bool __formal);   // slot 2 (+0x10)
public:
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
protected:
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;   // slot 4 (+0x20)
public:
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
};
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

    TElement& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiInitialSize)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialSize, sizeof(TElement));
    }
    class iterator : public BSTArrayIteratorBase
    {
    public:
        iterator(TElement* apElement) : pElement(apElement) {}
        TElement& operator*() const { return *pElement; }
        iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        TElement* pElement;
    };
    iterator begin() { return iterator(!this->size ? 0 : static_cast<TElement*>(this->QBuffer())); }
    iterator end() { return iterator(!this->size ? 0 : static_cast<TElement*>(this->QBuffer()) + this->size); }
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
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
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
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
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
class NiAVObject;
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
class bhkNPCollisionObject;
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
    bool Get3D(BSScrapArray<NiAVObject*>& arObjects) const;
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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > AIProcess_GetTarget() const;   // GetIdleTarget
    TESPackage* AIProcess_GetPackageThatIsRunning_2() const;   // GetPackageThatIsRunning
    bool AIProcess_GetCommandState() const;   // GetCommandWorkShopState
    ActorPackage* GetActorPackageThatIsRunning();
    void SetCurrentPackage(TESPackage* apPackage, Actor* apActor);
    TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2() const;   // GetRunOncePackage
    void ComputeLastTimeProcessed();
    void ClearRunOncePackage(Actor& arActor);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abClear);
    void SavePackageToExtraData(Actor* apActor);

    bhkCharacterController* GetCharController();
    bhkNPCollisionObject* GetPoseBound() const;
    bool GetShouldWeaponsBeCulled();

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


    virtual void MoveHavok(bool abForceRec);

    bool ShouldBeRagdolled() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;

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

#include <float.h>
#include <math.h>
#include "hkPlanarPrelude.h"

class NiNode;
class hknpBSWorld;
class hclBSWorld;

// stand-in: the scene graph base object, its node test in slot 4
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

// stand-in for the scene graph object: the size of its members up to its children
class NiAVObject : public NiObjectNET
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    unsigned short GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    uint64_t unk120;
    NiPointer<NiAVObject>* m_pBase;   // 128
    unsigned short m_usMaxSize;   // 130
    unsigned short m_usSize;   // 132
};

class BSClothExtraData : public NiExtraData
{
public:
    void SetWorld(hclBSWorld* apWorld);
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC = 1,
        KEYFRAMED = 2
    };
};

enum COL_LAYER
{
    COL_LAYER_UNIDENTIFIED = 0,
    COL_LAYER_TRANSPARENT_WALL = 8,
    COL_LAYER_DEADBIP = 0x1e,
    COL_LAYER_CHARCONTROLLER = 0x21
};

// stand-in: the world's Havok worlds at 0x60 and 0x148
class bhkWorld
{
public:
    hknpBSWorld* GetWorld() const { return pWorld; }
    hclBSWorld* GetClothWorld() const { return pClothWorld; }

    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abActivate);
    static bool UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abForce);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    hknpBSWorld* pWorld;   // 60
    uint64_t unk068;
    uint64_t CharProxyManager_pDeferredReleaseColObjs;
    uint64_t CharProxyManager_ProxyControllersA_pBuffer;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t CharProxyManager_mProxyControllerIndex_pTerminator;
    uint64_t unk0b0;
    uint64_t CharProxyManager_mProxyControllerIndex_pTable;
    uint64_t CharProxyManager_DeferredCommandsA_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t CharRigidBodyManager_pDeferredReleaseColObjs;
    uint64_t CharRigidBodyManager_RigidBodyControllersA_pBuffer;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t CharRigidBodyManager_mRigidBodyControllerIndex_pTerminator;
    uint64_t unk120;
    uint64_t CharRigidBodyManager_mRigidBodyControllerIndex_pTable;
    uint64_t CharRigidBodyManager_DeferredCommandsA_pBuffer;
    uint64_t unk138;
    uint64_t unk140;
    hclBSWorld* pClothWorld;   // 148
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
    float GetExteriorWaterHeight();
};

// src: PC_PDB_2019 (CFilter: the collision filter word; layer in the low seven bits, system group in the high half)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    CFilter(COL_LAYER aeLayer, unsigned int auiGroup) : uiFilter((auiGroup << 16) | aeLayer) {}
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    void SetNoCollideWithCharController() { uiFilter |= 0x8000; }

    unsigned int uiFilter;
};

// stand-in: the collision object's virtual slots this function calls
class bhkNPCollisionObject : public NiRefObject
{
public:
    virtual void VSlot002();
    virtual void VSlot003();
    virtual void VSlot004();
    virtual void VSlot005();
    virtual void VSlot006();
    virtual void VSlot007();
    virtual void VSlot008();
    virtual void VSlot009();
    virtual void VSlot010();
    virtual void VSlot011();
    virtual void VSlot012();
    virtual void VSlot013();
    virtual void VSlot014();
    virtual void VSlot015();
    virtual void VSlot016();
    virtual void VSlot017();
    virtual void VSlot018();
    virtual void VSlot019();
    virtual void VSlot020();
    virtual void VSlot021();
    virtual void VSlot022();
    virtual void VSlot023();
    virtual void VSlot024();
    virtual void VSlot025();
    virtual void VSlot026();
    virtual void VSlot027();
    virtual void VSlot028();
    virtual void VSlot029();
    virtual void VSlot030();
    virtual void VSlot031();
    virtual void VSlot032();
    virtual void VSlot033();
    virtual void VSlot034();
    virtual void VSlot035();
    virtual void VSlot036();
    virtual void VSlot037();
    virtual void VSlot038();
    virtual void VSlot039();
    virtual void SetSceneObject(NiAVObject* apObject);   // slot 40 (+0x140)
    virtual void VSlot041();
    virtual void VSlot042();
    virtual void VSlot043();
    virtual void VSlot044();
    virtual void VSlot045(bhkWorld* apWorld);   // slot 45 (+0x168)
    virtual void VSlot046(bhkWorld* apWorld);   // slot 46 (+0x170)
    virtual void VSlot047();
    virtual void SetCollisionFilterInfo(CFilter aFilter);   // slot 48 (+0x180)

    CFilter GetCollisionFilterInfo() const;
};


namespace hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0
    };
}

// stand-in: the character controller's wanted state at 0x304 and its water height at 0x320
class bhkCharacterController : public bhkNPCollisionObject
{
public:
    virtual void VSlot049();
    virtual void VSlot050();
    virtual void VSlot051();
    virtual void VSlot052();
    virtual void VSlot053();
    virtual void VSlot054();
    virtual void VSlot055();
    virtual void VSlot056();
    virtual void VSlot057();
    virtual void VSlot058();
    virtual void VSlot059();
    virtual void VSlot060();
    virtual void VSlot061();
    virtual void VSlot062();
    virtual void VSlot063();
    virtual bhkWorld* GetbhkWorld() const;   // slot 64 (+0x200)

    void SetWorld(bhkWorld* apWorld);
    void ApplyRotation(const hkQuaternionf& arRotation, bool abUpdate);
    void SetPosition(const NiPoint3A& arPosition);

    uint64_t m_pkSceneObject;
    uint64_t unk018;
    uint64_t spSystem_m_pObject;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t pSinksA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t CollisionBound_m_kName_pData;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t BumperCollisionBound_m_kName_pData;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t pOrientationCtrl;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t Context_m_stateManager;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    unsigned int iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;   // 304
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    float fWaterHeight;   // 320
};

namespace RagdollSystemUtils
{
    struct SetPhysicsWorldFunctor
    {
        SetPhysicsWorldFunctor(bhkWorld* apWorld) : unk00(apWorld), unk08(false) {}
        bhkWorld* unk00;
        bool unk08;
    };

    struct RagdollInstanceCreated
    {
        RagdollInstanceCreated() : unk00(0), unk08(false) {}
        void* unk00;
        bool unk08;
    };

    struct RemoveAttachmentsFromWorldFunctor
    {
        RemoveAttachmentsFromWorldFunctor() : unk00(false) {}
        bool unk00;
    };
}

// stand-in: the graph manager, reference counted after its vtable
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    template <class T> void ForEachAnimationGraph(T& arFunctor);
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_18 = 0x12
    };
}

namespace ActorUtils
{
    NiAVObject* GetBodyPart3D(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& areLimb, bool abFirstPerson, bool abOnlyLoaded);
    bool FixupCollisionForLandedFlyingActor(Actor& arActor);
}

namespace bhkUtilFunctions
{
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

struct ClothWorldVisitor
{
    hclBSWorld* pClothWorld;
};

struct CollisionGroupVisitor
{
    bhkWorld* pWorld;
    unsigned int uiGroup;
};

struct KeyframedVisitor
{
    bhkWorld* pWorld;
};

struct RagdollVisitor
{
    bhkWorld* pWorld;
    bool bFlag;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(NiAVObject* apObject, ClothWorldVisitor& arVisitor);   // TraverseScenegraphAVObjects
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(NiAVObject* apObject, CollisionGroupVisitor& arVisitor);   // TraverseScenegraphNPCollision
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(NiAVObject* apObject, KeyframedVisitor& arVisitor);   // TraverseScenegraphNPCollision
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(NiAVObject* apObject, RagdollVisitor& arVisitor);   // TraverseScenegraphNPCollision
hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor& arActor);   // GetCCWantState
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

extern const BSFixedString BSClothExtraData_ExtraDataStr;   // the cloth extra data's name
extern const float fBS2HkScaleSC_Actor;   // fBS2HkScale
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorldWriteLock
{
public:
    bhkWorldWriteLock(bhkWorld* apWorld)
    {
        iMode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->GetWorld();
                if (pWorld)
                    hknpBSWorld_markForWrite(pWorld);
            }
            else
            {
                pWorld = 0;
            }
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldWriteLock()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

inline CFilter GetCharControllerFilter(const Actor* apActor)
{
    bhkCharacterController* pcontroller = apActor->pCurrentProcess ? apActor->pCurrentProcess->GetCharController() : 0;
    return pcontroller ? pcontroller->GetCollisionFilterInfo() : CFilter();
}

// src: PC_PDB_2019 0x140d76e30
class NiQuaternion
{
public:
    void FromAngleAxisZ(float fAngle)
    {
        float fHalf = fAngle / 2;
        float fCos = cosf(fHalf);
        m_fZ = sinf(fHalf);
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fW = fCos;
    }

    float m_fW, m_fX, m_fY, m_fZ;
};

void Actor::MoveHavok(bool abForceRec)
{
    if (!pCurrentProcess)
        return;
    // Q14: the controller is marked as not sharing memory with the thread lock flag, so the scale read
    // is scheduled after the flag's address computation
    bhkCharacterController* __restrict pcharController = pCurrentProcess->GetCharController();
    if (!pcharController)
        return;

    const bool bragdoll = ShouldBeRagdolled();
    const bool bsitSleepNormal = GetSitSleepState() == SIT_SLEEP_STATE_NORMAL;
    TESObjectCELL* pcell = pParentCell;
    bhkWorld* pworld = pcell ? pcell->GetHavokWorld() : 0;
    const bool bworldChanged = pworld != pcharController->GetbhkWorld();
    if (bworldChanged)
    {
        hclBSWorld* pclothWorld = pworld ? pworld->GetClothWorld() : 0;
        BSScrapArray<NiAVObject*> avObjA(2);
        Get3D(avObjA);
        for (BSScrapArray<NiAVObject*>::iterator it = avObjA.begin(), end = avObjA.end(); it != end; ++it)
        {
            NiAVObject* pobject = *it;
            ClothWorldVisitor visitor = { pclothWorld };
            if (pobject)
            {
                BSClothExtraData* pclothData = static_cast<BSClothExtraData*>(pobject->GetExtraData(BSClothExtraData_ExtraDataStr));
                if (pclothData)
                    pclothData->SetWorld(visitor.pClothWorld);
                BSVisit::BSVisitControl econtrol = BSVisit::BSVISIT_CONTINUE;
                NiNode* pnode = pobject->IsNode();
                if (pnode)
                {
                    const unsigned int uicount = pnode->GetArrayCount();
                    for (unsigned int i = 0; i < uicount && econtrol != BSVisit::BSVISIT_STOP; ++i)
                        econtrol = BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(pnode->GetAt(i), visitor);
                }
            }
        }

        pcharController->eWantState = GetCCWantState(*this);
        const float fwaterHeight = pcell ? pcell->GetExteriorWaterHeight() : -FLT_MAX;
        pcharController->fWaterHeight = fwaterHeight * fBS2HkScaleSC_Actor;

        bhkWorldWriteLock lock(pworld);
        pcharController->SetWorld(!bragdoll ? pworld : 0);
        NiQuaternion nq;
        nq.FromAngleAxisZ(-data.Angle.z);
        hkQuaternionf rot;
        rot.m_vec.m_quad.m128_f32[2] = nq.m_fZ;
        rot.m_vec.m_quad.m128_f32[0] = nq.m_fX;
        rot.m_vec.m_quad.m128_f32[1] = nq.m_fY;
        rot.m_vec.m_quad.m128_f32[3] = nq.m_fW;
        pcharController->ApplyRotation(rot, true);
        pcharController->SetPosition(data.Location);
        if (!bsitSleepNormal)
        {
            CFilter filter = pcharController->GetCollisionFilterInfo();
            if (filter.GetLayer() == COL_LAYER_DEADBIP)
                filter.SetNoCollideWithCharController();
            pcharController->SetCollisionFilterInfo(filter);
        }
    }

    RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc(bsitSleepNormal ? pworld : 0);
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->ForEachAnimationGraph(setWorldFunc);
    }

    bool bmoveBodies = false;
    NiAVObject* p3D = TESObjectREFR::Get3D();
    pcharController->SetSceneObject(p3D);
    if (pCurrentProcess && pCurrentProcess->GetPoseBound())
        pCurrentProcess->GetPoseBound()->SetSceneObject(p3D);

    const bool bhasWorld = pworld != 0;
    if (bhasWorld && (bragdoll || !bsitSleepNormal))
        bmoveBodies = true;

    if (pworld)
    {
        bhkWorldWriteLock lock(pworld);
        pCurrentProcess->GetPoseBound()->VSlot045(pworld);
        const unsigned int uigroup = GetCharControllerFilter(this).GetSystemGroup();
        const CFilter poseFilter(COL_LAYER_TRANSPARENT_WALL, uigroup);
        pCurrentProcess->GetPoseBound()->SetCollisionFilterInfo(poseFilter);
        CollisionGroupVisitor groupVisitor = { pworld, uigroup };
        BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(p3D, groupVisitor);

        RagdollSystemUtils::RagdollInstanceCreated ragdollInstanceCreated;
        {
            BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
            if (GetAnimationGraphManager(spmanager))
                spmanager->ForEachAnimationGraph(ragdollInstanceCreated);
        }

        if (!bsitSleepNormal)
        {
            CFilter filter = pcharController->GetCollisionFilterInfo();
            if (filter.GetLayer() == COL_LAYER_DEADBIP)
                filter.SetNoCollideWithCharController();
            pcharController->SetCollisionFilterInfo(filter);
            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::KEYFRAMED, true, true, true);
            pCurrentProcess->GetPoseBound()->VSlot045(pworld);
            KeyframedVisitor keyframedVisitor = { pworld };
            BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(p3D, keyframedVisitor);
        }

        if (bragdoll)
        {
            const bool bflag = pCurrentProcess && pCurrentProcess->GetShouldWeaponsBeCulled();
            RagdollVisitor ragdollVisitor = { pworld, bflag };
            BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(p3D, ragdollVisitor);
        }

        if (!bmoveBodies && (!bworldChanged || !bhasWorld))
        {
            BGSBodyPartDefs::LIMB_ENUM elimb = BGSBodyPartDefs::LIMB_18;
            NiAVObject* pobject = ActorUtils::GetBodyPart3D(*this, elimb, false, false);
            if (!pobject)
                pobject = TESObjectREFR::Get3D();
            bhkWorld::UpdatePosition(pobject, true, false);
        }
        else
        {
            if (bragdoll && !IsDead(false))
            {
                RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachFunc;
                BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
                if (GetAnimationGraphManager(spmanager))
                    spmanager->ForEachAnimationGraph(removeAttachFunc);
            }
            NiPointer<Actor> spmount;
            if (GetMount(spmount))
                bhkUtilFunctions::SetLayerAndGroup(p3D, COL_LAYER_CHARCONTROLLER, GetCharControllerFilter(spmount).GetSystemGroup());
            if (!(IsDead(true) && bragdoll) && pCurrentProcess && pCurrentProcess->GetPoseBound())
                pCurrentProcess->GetPoseBound()->VSlot046(pworld);
        }
        ActorUtils::FixupCollisionForLandedFlyingActor(*this);
    }
}
