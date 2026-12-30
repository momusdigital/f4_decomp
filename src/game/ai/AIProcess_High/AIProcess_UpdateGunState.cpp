// Draft, not a match. Measured against 0x140e49790 with /O2 /GS- /MD /GR /fp:fast and with /O2 /GS- /MD /GR:
// 1910 vs 1902 bytes, 68 differing rows of which 38 are shifted jump targets; the other 30 are one register
// decision (the y term of the end offset and the y row sum trade xmm5/xmm6, which moves the end point's y from
// xmm7 to xmm6 and the xmm7 save).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "shared/BGSEquipIndex.h"
#include "shared/ActorStance.h"
#include "types/ActiveEffectList.h"
#include "types/ActorCause.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLocation.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSListForm.h"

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
#include "NiPoint2.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"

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
enum GUN_STATE;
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
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }   // proven body, kept copy 0x1400d9fd0
    GUN_STATE QGunState() const { return static_cast<GUN_STATE>(nGunState); }   // proven body, kept copy 0x1404de8b0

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
class BGSWorldLocation;
enum COMBAT_WEAPON_TYPE;
enum WEAPON_TYPE;
enum DEFAULT_OBJECT;
struct LOADED_REF_DATA;
class BGSInventoryList;
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, T2, T3) are ours; bytes no
// member names are gaps named by their offset)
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
class AIProcess;
class Actor;
struct ActorCPMEvent;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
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
    bool IsPlayerRef() const { return this == pPlayerRefr; }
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


class PlayerCharacter;
class NiNode;
class bhkCollisionFilter;

// src: PDB 1.10.155 (the gun states the actor state's nGunState holds)
enum GUN_STATE
{
    GUN_STATE_DRAWN = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_ALERT = 2,
    GUN_STATE_FIRE_SIGHTED = 3,
    GUN_STATE_SIGHTED = 4,
    GUN_STATE_FIRE = 5
};

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};



// src: PDB 1.10.155 (the collision filter info word)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    void SetSystemGroup(unsigned int auiGroup) { uiFilter = (uiFilter & 0xffff) | (auiGroup << 16); }
    unsigned int uiFilter;
};

// src: PDB 1.10.155 (the loaded data of a reference: its flags at 0x20)
struct LOADED_REF_DATA
{
    uint64_t HandleList_pHead;
    uint64_t m_spData3D_m_pObject;
    uint64_t pCurrentWaterType;
    uint64_t unk18;
    unsigned short usFlags;
    bool GetFlag(int aiFlag) const { return (usFlags & aiFlag) != 0; }   // proven body, kept copy 0x140058c00
};

// src: PDB 1.10.155 (the instance data of a weapon, reference counted)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (an object with its instance data)
template <class T0>
class BGSObjectInstanceT
{
public:
    T0* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (the scene graph object: world transform and flags)
class NiAVObject : public NiRefObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* pParent;
    NiTransform local;
    NiTransform world;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (the weapon form: the weapon type in its data)
class TESObjectWEAP
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, m_spCollisionObject_m_pObject, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0;
    uint32_t unk2c8;
    uint16_t WeaponData_usRank;
    uint8_t WeaponData_cAccuracyBonus;
    uint8_t eType;
};

// src: PDB 1.10.155 (the Havok collision filter singleton: its layer mask)
class bhkCollisionFilter
{
public:
    uint64_t unk00, m_spData3D_m_pObject, unk10, unk18, pExtra, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, m_spCollisionObject_m_pObject, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8;
    uint64_t uiLayerMask;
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

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetInteractionHandle() const;
    bool ChangeGunState(GUN_STATE aeState);
    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    bool GetCurrentAimAngles(float& arfHeading, float& arfPitch) const;
    ActorStance GetFullStance() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, const ActorStance& arStance, const NiPoint2& arAimAngles, NiPoint3& arFireLocationOffset) const;
    NiMatrix3& GetActorOrientation(NiMatrix3& arOrientation) const;
    CFilter GetCollisionFilter() const;
    bool IsinDialogue();
    bool IsInActiveCombat() const;
    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }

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

class CachedValues;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct ObjectstoAcquire;

class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> pPlayer;

// the null handle (BSUntypedPointerHandle<21,5>::hNull)
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

extern SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset;
extern SettingT<GameSettingCollection> fGunDownCollisionRadiusDown;
extern SettingT<GameSettingCollection> fGunDownCollisionRadiusUp;
extern SettingT<GameSettingCollection> fGunDownRetryTime;
extern SettingT<GameSettingCollection> fAIDialogueGunDownTimer;
extern SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime;
extern SettingT<GameSettingCollection> fGunRelaxedWaitTime;

// the AI clock (AITimer's current time)
extern float AITimer_fTimer;
// the update times of the gun-down check, by combat state and gun-down state (pupdateTimeArraySC)
extern Setting* const pupdateTimeArraySC[2][2];
// the collision filter singleton (pinstanceS)
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
// the game to Havok scale (fBS2HkScaleSC)
extern const float fBS2HkScaleSC_AIProcess_High;
// the zero point
extern const NiPoint2 NiPoint2_ZERO;
extern unsigned __int64 uicustomLayerSC;
extern unsigned int S45_AIProcess_High;
extern unsigned __int64 uicustomCombatLayerSC;

class hknpShape : public hkReferencedObject
{
};

// src: PDB 1.10.155 (members)
struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle() {}
    unsigned __int64 ullData;
};

// src: PDB 1.10.155 (members)
class hknpCollisionResult;
struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : pHits(0), uiNumHits(0), eType(7) {}
    bool HasHit() const;

    hknpCollisionResult* pHits;
    unsigned int uiNumHits;
    unsigned int eType;
};

// src: PDB 1.10.155 (members, the constructor from two points)
class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hkVector4f& arFrom, const hkVector4f& arTo, float afRadius, unsigned int auiFilter, unsigned char aucAllowMultipleHitPerCollidable);

    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

namespace bhkCollisionQuery
{
    enum ResultsState
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2
    };

    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& arRequest) throw();
    ResultsState GetResults(const bhkCollisionQueryResultHandle& arHandle, bhkCollisionQueryResult& arResult, bhkCollisionQueryRequest* apRequest);
}

class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float afHeading, float afPitch, NiPoint3& arVector);
};

// src: PDB 1.10.155 (the high process data: the gun-down query and its timers)
struct HighProcessData
{
    uint64_t NonMorphChannelsInstance_pInstanceData;
    bhkCollisionQueryResultHandle hGunDownQuery;
    AITimer GunDownTimer;
    AITimeStamp GunRelaxedTimeStamp;
};

// src: PDB 1.10.155 (the members at their offsets, the size, 0xe8); a private copy because the shared header declares no methods
class AIProcess
{
public:
    void UpdateGunState(Actor& arActor);
    NiNode* GetWeaponBone(const Actor& arActor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, BGSEquipIndex aEquipIndex);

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

// Stand-in for the engine's 16-byte aligned NiPoint3A (the shared header's class carries no alignment, so its
// temporaries would be unaligned). operator+ is the SIMD add of the two points, each read with an aligned load of
// its floats (the engine's own vector accessors read their floats the same way, e.g. NiPoint4::QXMVector, kept copy
// 0x14000b0a0); neither it nor AddAlignedPt has a kept copy to check against.
class __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
public:
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    AlignedPoint3A operator+(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); }
};

inline NiPoint3 AddAlignedPt(const NiPoint3A& a, const NiPoint3& b)
{
    return static_cast<const AlignedPoint3A&>(a) + b;
}


// Q14: a game point to a Havok vector, scaled member by member with a zero w
inline void NiPoint3ToHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x * fBS2HkScaleSC_AIProcess_High;
    arVector.m_quad.m128_f32[1] = arPoint.y * fBS2HkScaleSC_AIProcess_High;
    arVector.m_quad.m128_f32[2] = arPoint.z * fBS2HkScaleSC_AIProcess_High;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// Q14: AITimer's start (the shared header keeps data members only)
inline void StartTimer(AITimer& arTimer, float afDuration)
{
    arTimer.fStartTime = AITimer_fTimer;
    arTimer.fTargetTime = afDuration;
}

// proven body, kept copy 0x14002a890 (AITimeStamp::ElapsedTime; the shared class has data members only)
inline float ElapsedTime(const AITimeStamp& arStamp)
{
    return AITimer_fTimer - arStamp.fTimeStamp;
}

// Q14: the current AI time stamp, returned by value
inline AITimeStamp GetCurrentTimeStamp()
{
    AITimeStamp kStamp;
    kStamp.fTimeStamp = AITimer_fTimer;
    return kStamp;
}

// Q14: a flag bit read through an inline bit-number helper
template <class T> inline bool TestBit(T aFlags, unsigned int auiBit)
{
    return ((aFlags >> auiBit) & 1) != 0;
}


// src: PC_PDB_2019 0x140e49790
void AIProcess::UpdateGunState(Actor& arActor)
{
    if (!pHigh || arActor.IsDead(false))
        return;

    if (AITimer_fTimer - pHigh->GunDownTimer.fStartTime >= pHigh->GunDownTimer.fTargetTime &&
        !(arActor.nStance >= STANCE_COVER_VERY_LOW && arActor.nStance <= STANCE_COVER_HIGH) &&
        !arActor.IsPlayerRef() &&
        arActor.GetInteractionHandle() == BSUntypedPointerHandle_21_5_hNull)
    {
        bool bGunDown = arActor.QGunState() == GUN_STATE_ALERT;
        bool bInCombat = arActor.IsInCombat();
        if (pHigh->hGunDownQuery.ullData != 0xffffffffffffffffui64)
        {
            bhkCollisionQueryResult collisionResult;
            bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(pHigh->hGunDownQuery, collisionResult, 0);
            if (eState != bhkCollisionQuery::RESULTS_PENDING)
            {
                if (eState == bhkCollisionQuery::RESULTS_READY && collisionResult.HasHit() != bGunDown)
                {
                    if (arActor.ChangeGunState(bGunDown ? GUN_STATE_ALERT : GUN_STATE_DRAWN))
                        bGunDown = !bGunDown;
                }
                pHigh->hGunDownQuery.ullData = 0xffffffffffffffffui64;
                StartTimer(pHigh->GunDownTimer, pupdateTimeArraySC[bInCombat][bGunDown]->Float());
            }
        }
        else
        {
            if (arActor.Get3D() && !TestBit(arActor.Get3D()->uiFlags, 39))
            {
                BGSEquipIndex weaponEquipIndex = arActor.GetRangedWeaponEquipIndex();
                TESObjectWEAP* pWeapon = arActor.GetCurrentWeapon(weaponEquipIndex).pObject;
                if (pWeapon && pWeapon->eType == 9)
                {
                    hkVector4f hkvertex1;
                    hkVector4f hkvertex2;
                    NiPoint3 verticalOffset(0.0f, 0.0f, fGunDownCollisionVerticalOffset.Float());
                    NiAVObject* pFireNode = arActor.GetFireNode(weaponEquipIndex);
                    NiNode* pWeaponBone = GetWeaponBone(arActor, arActor.GetBiped(), weaponEquipIndex);
                    NiPoint3 kStart;
                    NiPoint3 kEnd;
                    bool bQuery = true;
                    if (!bGunDown && pFireNode && pWeaponBone)
                    {
                        kStart = NiPoint3(pFireNode->world.m_Translate.x, pFireNode->world.m_Translate.y, pFireNode->world.m_Translate.z + verticalOffset.z);
                        kEnd = pWeaponBone->world.m_Translate; kEnd.z = kStart.z;
                    }
                    else
                    {
                        NiPoint2 aimAngles = NiPoint2_ZERO;
                        arActor.GetCurrentAimAngles(aimAngles.x, aimAngles.y);
                        NiPoint3 fireLocationOffset;
                        if (arActor.GetFireLocationOffset(weaponEquipIndex, arActor.GetFullStance(), aimAngles, fireLocationOffset))
                        {
                            NiMatrix3 actorOrientation;
                            kStart = AddAlignedPt(arActor.data.Location, verticalOffset) + arActor.GetActorOrientation(actorOrientation) * fireLocationOffset;
                            NiPoint3 aimVector;
                            CombatUtilities::CalculateHeadingVector(aimAngles.x, aimAngles.y, aimVector);
                            kEnd = AddAlignedPt(arActor.data.Location, verticalOffset) + actorOrientation * (fireLocationOffset - aimVector * fireLocationOffset.y);
                        }
                        else
                        {
                            bQuery = false;
                        }
                    }
                    if (bQuery)
                    {
                        if (!(S45_AIProcess_High & 1))
                        {
                            S45_AIProcess_High |= 1;
                            uicustomLayerSC = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->uiLayerMask | 0x40080000ui64;
                        }
                        if (!(S45_AIProcess_High & 2))
                        {
                            S45_AIProcess_High |= 2;
                            uicustomCombatLayerSC = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->uiLayerMask | (1ui64 << 19);
                        }
                        CFilter filter = arActor.GetCollisionFilter();
                        if (!(arActor.pLoadedData ? arActor.pLoadedData->GetFlag(1) : false))
                            filter.SetSystemGroup(6);
                        float fRadius = bGunDown ? fGunDownCollisionRadiusDown.Float() : fGunDownCollisionRadiusUp.Float();
                        NiPoint3ToHkVector(kEnd, hkvertex2);
                        NiPoint3ToHkVector(kStart, hkvertex1);
                        bhkCollisionQueryRequest request(hkvertex1, hkvertex2, fRadius * fBS2HkScaleSC_AIProcess_High, filter.uiFilter, 1);
                        request.CustomCollideLayers = bInCombat ? uicustomCombatLayerSC : uicustomLayerSC;
                        pHigh->hGunDownQuery = bhkCollisionQuery::RequestQuery(request);
                    }
                }
            }
            if (pHigh->hGunDownQuery.ullData == 0xffffffffffffffffui64)
            {
                StartTimer(pHigh->GunDownTimer, fGunDownRetryTime.Float());
            }
        }
    }

    float fRelaxDelay;
    if (pPlayer->IsinDialogue())
        fRelaxDelay = fAIDialogueGunDownTimer.Float();
    else if (arActor.IsPlayerRef())
        fRelaxDelay = fGunPlayerRelaxedWaitTime.Float();
    else
        fRelaxDelay = fGunRelaxedWaitTime.Float();

    if ((arActor.IsPlayerRef() || !arActor.IsInActiveCombat()) &&
        (arActor.QGunState() == GUN_STATE_FIRE_SIGHTED || arActor.QGunState() == GUN_STATE_FIRE) &&
        ElapsedTime(pHigh->GunRelaxedTimeStamp) > fRelaxDelay &&
        !arActor.ChangeGunState(GUN_STATE_RELAXED))
    {
        pHigh->GunRelaxedTimeStamp = GetCurrentTimeStamp();
    }
}
