#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "types/BGSLoadGameBuffer.h"
#include "types/ActiveEffectList.h"
#include "types/ActorCause.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSDialogueBranch.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "shared/ActorStance.h"
#include "types/BGSListForm.h"

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

// A handle to a reference: its constructors make the engine pass it by address.
template <class T0> class BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : BSUntypedPointerHandle<21, 5>(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; return *this; }
};

// Adds one to a count that several threads share and returns the new value (the game keeps a copy of such a helper at 0x140022390)
inline unsigned int AtomicIncrement(unsigned int* apCount) { return _InterlockedIncrement(reinterpret_cast<long*>(apCount)); }

template <class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* apPtr)
    {
        if (apPtr)
            AtomicIncrement(&apPtr->uiRefCount);
    }
    static void Release(T0* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(aspOther.pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& aspOther) : pPtr(aspOther.pPtr) { T1<T0>::Acquire(aspOther.pPtr); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    BSTSmartPointer& operator=(T0* apPtr)
    {
        if (pPtr != apPtr)
        {
            T0* pOld = pPtr;
            T1<T0>::Acquire(apPtr);
            pPtr = apPtr;
            T1<T0>::Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aspOther)
    {
        if (aspOther.pPtr != pPtr)
        {
            T0* pOld = pPtr;
            T0* pNew = aspOther.pPtr;
            T1<T0>::Acquire(pNew);
            pPtr = pNew;
            T1<T0>::Release(pOld);
        }
        return *this;
    }
    template <class U> BSTSmartPointer& operator=(const BSTSmartPointer<U, T1>& aspOther) { return *this = aspOther.pPtr; }

    T0* operator->() const { return pPtr; }
    T0& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T0* pPtr;
};

class Actor;
class ExtraDataList;
class HandleManager;
class TESObjectCELL;
class TESWorldSpace;

enum SIT_SLEEP_STATE
{
    NORMAL = 0,
    SITTING = 3,
    SLEEPING = 7,
    SIT_SLEEP_COUNT = 9
};

// The form types this function tells apart
enum FORM_TYPE
{
    FORM_TYPE_IDLE_MARKER = 0x31,
    FORM_TYPE_ACTOR = 0x41
};

#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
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
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "Modifiers.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "NiPoint2.h"
#include "NiTransform.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_RESTRAINED = 6
};

// The flight states the actor state's nFlyState holds
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_HOVERING = 4,
    FLY_STATE_LANDING = 5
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
    unsigned short GetMoveModeForMaxSpeed(unsigned char aucMaxSpeed);   // src: PC_PDB_2019 0x140e22e60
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
template <class T0> class CombatFlagsT;
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class AIProcess;
struct ActorCPMEvent;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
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
    bool IsFurniture() const;
    bool IsSkyMarker() const;
    bool GetMarkerUsed(unsigned int auiMarkerID, bool abCheckReserved);
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreCell, bool abIgnoreWorld, bool abXYOnly) const;
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    // The low bits of the count are the references held by handles and smart pointers.
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    TESForm* GetBaseForm() const { return reinterpret_cast<TESForm*>(data.pObjectReference); }
    Actor* IsActorForm() { return cFormType == FORM_TYPE_ACTOR ? reinterpret_cast<Actor*>(this) : 0; }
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
    unsigned char ucFlags;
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

class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (the weapon form: the weapon type in its data)
class TESObjectWEAP
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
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
    bool IsPathing() const;
    bool IsPathingComplete() const;
    bool DidPathingFail() const;
    bool DoesFly() const;
    bool IsMountable() const { return ((uiFlags >> 1) & 1) != 0; }
    void EndInterruptPackage(bool abForce);
    void StopMoving(float afDelay);
    void SetHeading(float afHeading);
    void ClearPath();
    bool RequestRotate(float afHeading, float afTolerance);
    void SetRunOnceExtraPackage(TESPackage* apPackage, char acDay);
    bool IsInSittingSleepingState(bool abIncludeTransitions);
    TESBoundObject* GetBestFoodItem() const;
    float GetNormalizedAngleAcceleration() const;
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
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>(nGunState); }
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

// src: PC_PDB_2019, shared process layout with member declaration

struct HighProcessData;

class AIProcess
{
public:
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
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetGenericLocation() const;
    TESPackage* GetPackageThatIsRunning();
    ActorPackage* GetActorPackageThatIsRunning();
    bool GetPackageIdleDone() const;
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAdd);
    void SetProcedureIndexRunning(int aiIndex);
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFurniture);
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
    bool CalculateFurnitureEntryPointandAnimation(Actor& arActor, bool abInstant);
    void AlignToFurnitureAndAddPostAnimSitSleep(Actor& arActor);
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afWalkDistanceSq, float afRunDistanceSq, bool abPatrol, bool abAllowSprint);
    void SetActorsAnimation(Actor* apActor, int aiMoveMode, bool abForce);
private:
    void ProcessTravel_High(Actor* apActor, bool abNewpackage, bool abInterateindex, int aemovemode, bool abSecondLoc);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSPathingAvoidNodeArray;
class PathingRequest;
class Calendar;
class EquippedItem;
class TESFurniture;
class IMovementPlannerDirectControl;

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;              // BSUntypedPointerHandle<21,5>::hNull
extern NiPointer<PlayerCharacter> pPlayer_2;                  // the player
extern Actor* TESObjectREFR_pPlayerRefr;                             // the actor the player controls while he uses furniture
extern TESForm* pXMarker;                           // the marker object without a heading
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;                          // Calendar::pinstanceS
extern const uint64_t IMovementSetState_TypeString;                     // interface id of IMovementPlannerDirectControl
extern const float DEG_TO_RAD_AIProcess_High;                        // DEG_TO_RAD
extern const NiPoint3 DefaultRotationSpeedMultS_AIProcess_High;                     // DefaultRotationSpeedMultS
extern const NiPoint3 NiPoint3_INFINITY_POINT3;                     // the largest point
// Game settings of the travel procedure
extern float fNormalizedSpeedForPlayerToPathToFurnitureS_uValue_str;                              // speed on the way to a furniture entry
extern float fAIMarkerDestinationRadius_uValue_str;                              // goal radius at a furniture entry
extern float fAIFurnitureDestinationRadius_uValue_str;                              // goal radius at an unloaded furniture
extern float fFurnitureMarkerAngleTolerance_uValue_str;                              // angle tolerance at a furniture entry, in degrees
extern float fHeadingMarkerAngleTolerance_uValue_str;                              // angle tolerance at a heading marker, in degrees
extern float fIdleMarkerAngleTolerance_uValue_str;                              // angle tolerance at an activator, in degrees
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;                              // distance a followed actor moves before a new path is built

// Package locations keep this radius when none was given.
extern const float real_bf800000;                        // -1

template <class THandle> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int QAge() const { return uiHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return uiHandleEntryBits & 0x4000000; }

        unsigned int uiHandleEntryBits;         // 0x0
        NiPointer<BSHandleRefObject> spPointer; // 0x8
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apRef);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apRef);

    // The look-up through a handle that may not be changed.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleInterface;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleInterface;


// The smart pointer a handle resolves to
template <class TInterface> class BSPointerHandleSmartPointer;
template <class T> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(T* apObject) : NiPointer<T>(apObject) {}
    BSPointerHandleSmartPointer(const NiPointer<T>& arPtr) : NiPointer<T>(arPtr) {}
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this); }
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this); }
    BSPointerHandleSmartPointer& operator=(T* apObject) { NiPointer<T>::operator=(apObject); return *this; }
    BSPointerHandleSmartPointer& operator=(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this); return *this; }
    BSPointerHandleSmartPointer& operator=(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this); return *this; }
    operator T*() const { return NiPointer<T>::operator T*(); }
    T* operator->() const { return NiPointer<T>::operator->(); }
    BSPointerHandleSmartPointer& operator=(const NiPointer<T>& arPtr) { NiPointer<T>::operator=(arPtr); return *this; }
};
typedef BSPointerHandleSmartPointer<ObjectRefHandleInterface> ObjectRefPtr;
typedef BSPointerHandleSmartPointer<ActorHandleInterface> ActorPtr;

// A reference nobody holds any more has no handle.
inline ObjectRefHandle GetReferenceHandle(const ObjectRefPtr& aspRef)
{
    if (!aspRef->QRefCount())
        return BSUntypedPointerHandle_21_5_hNull;
    return ObjectRefHandleInterface::CreateHandle(aspRef);
}


class PlayerCharacter : public Actor
{
public:
    void SetAIControlledPackage(bool abControlled);

    uint64_t eUseItem[0x12d];
    uint32_t CharGenHUDMode;
    uint16_t unkdfc;
    uint8_t ucControlFlags;             // 0xdfe
};
static_assert(offsetof(PlayerCharacter, ucControlFlags) == 0xdfe, "player control flags");

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (ucCellFlags & 1) != 0; }

    uint64_t unk20[4];
    uint8_t ucCellFlags;                // 0x40
};
static_assert(offsetof(TESObjectCELL, ucCellFlags) == 0x40, "cell flags");

enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_EDITOR = 3
};

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};

enum PACKAGE_PROCEDURE_TYPE {};

enum PACKAGE_TYPE
{
    PACKAGE_FOLLOW = 1,
    PACKAGE_EAT = 3,
    PACKAGE_WANDER = 5,
    PACKAGE_TRAVEL = 6,
    PACKAGE_SANDBOX = 12,
    PACKAGE_DIALOGUE = 15,
    PACKAGE_TRESPASS = 21,
    PACKAGE_SEARCH_FOR_ATTACKER = 28
};

struct GuardPackageData
{
    void* unk00;
    void* pTarget;                      // 0x8
};

struct PackageSchedule
{
    uint64_t unk00;
    int iDuration;                      // 0x8
};

class PackageTarget;
class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreRadius, float afRadius, bool abUseEditorLocation);
    virtual bool IsActorAtSecondLocation(Actor* apTarget, Actor* apActor, bool abIgnoreRadius, float afRadius, bool abUseEditorLocation);

    bool GetOncePerDay();
    PackageLocation* GetPackageSecondLocation();
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    TESWorldSpace* GetSecondLocationWorld(Actor* apActor);
    TESObjectCELL* GetSecondLocationCell(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    const NiPoint3 GetSecondLocationCoord(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);
    float GetPackageRadiusActorToLocation(Actor* apActor, bool abSecondLoc);

    int GetPackageType() const { return cPackageType; }
    PackageLocation* GetPackageLocation() const { return pPackLoc; }
    PACKAGE_PROCEDURE_TYPE GetProcedureType() const { return eProcedureType; }
    bool IsMustComplete() const { return ((uiPackageFlags >> 1) & 1) != 0; }
    bool IsMaintainSpeed() const { return ((uiPackageFlags >> 2) & 1) != 0; }
    const PackageSchedule* GetSchedule() const { return &Schedule; }

    unsigned int uiPackageFlags;        // 0x20
    char cPackageType;                  // 0x24
    uint64_t unk28;
    uint64_t pPackData;
    PackageLocation* pPackLoc;          // 0x38
    PackageTarget* pPackTarget;                  // 0x40
    uint64_t pIdleCollection;
    PackageSchedule Schedule;           // 0x50
    uint64_t unk60[12];
    PACKAGE_PROCEDURE_TYPE eProcedureType;   // 0xc0
};
static_assert(offsetof(TESPackage, pPackLoc) == 0x38, "package location");
static_assert(offsetof(TESPackage, eProcedureType) == 0xc0, "package procedure type");

class Procedure
{
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE aeType);
};

// ---- movement and pathing ----

class IMovementParameters : public BSIntrusiveRefCounted
{
public:
    virtual ~IMovementParameters();
    virtual void GetMaxSpeed() const;
    virtual void GetAcceleration() const;
    virtual void GetDeceleration() const;
    virtual void GetAngleAcceleration() const;
    virtual void GetRotationSpeedMult() const;
    virtual unsigned int GetType() const;
};

class MovementParameters : public IMovementParameters
{
public:
    static unsigned int GetClassType();

    void SetSpeeds(float afSpeed, float afAcceleration, float afDeceleration, const NiPoint3& arRotationSpeedMult, float afAngleAcceleration)
    {
        fNormalizedSpeed = afSpeed;
        fNormalizedDeceleration = afDeceleration;
        fNormalizedAcceleration = afAcceleration;
        RotationSpeedMult = arRotationSpeedMult;
        fNormalizedAngleAcceleration = afAngleAcceleration;
    }

    NiPoint3 RotationSpeedMult;         // 0x10
    float fNormalizedSpeed;             // 0x1c
    float fNormalizedAcceleration;      // 0x20
    float fNormalizedDeceleration;      // 0x24
    float fNormalizedAngleAcceleration; // 0x28
};
static_assert(offsetof(MovementParameters, fNormalizedAngleAcceleration) == 0x28, "movement parameters");

class BSPathingCell;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    void SetClientData(unsigned char aucData) { uiClientData |= aucData; }
    void ClearClientData(unsigned char aucData) { uiClientData &= ~aucData; }
};

// The angles to face at the two ends of a path
struct PathingAngles
{
    void SetGoal(float afAngle, float afTolerance)
    {
        fGoal = afAngle;
        if (afTolerance != FLT_MIN)
            fGoalTolerance = afTolerance;
    }

    float fStart;
    unsigned int unk04;
    float fGoal;                        // 0x08
    unsigned int unk0c;
    unsigned int unk10;
    float fGoalTolerance;               // 0x14
};
static_assert(sizeof(PathingAngles) == 0x18, "pathing angles");

// What the search for a path may use
struct PathfindingParameters
{
    void ClearFlag(unsigned short ausFlag) { usFlags &= ~ausFlag; }
    void SetTraversalFlag(unsigned int auiFlag) { uiTraversalFlags |= auiFlag; }
    void SetAvoidance(unsigned int auiAvoidance) { uiAvoidance = auiAvoidance; }

    unsigned int unk00;
    unsigned int uiAvoidance;           // 0x04
    unsigned short unk08;
    unsigned short usFlags;             // 0x0a
    unsigned int unk0c;
    uint64_t unk10[3];
    unsigned int uiTraversalFlags;      // 0x28
    unsigned int unk2c;
};
static_assert(sizeof(PathfindingParameters) == 0x30, "pathfinding parameters");

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    enum CLIENT_DATA
    {
        CLIENT_DATA_RUN = 1,
        CLIENT_DATA_WALK = 2,
        CLIENT_DATA_ANGLE = 4,
        CLIENT_DATA_ANGLE_RANGE = 8
    };

    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiFormID);

    void SetGoalAngleToFace(float afAngle, float afTolerance)
    {
        GoalLocation.ClearClientData(CLIENT_DATA_ANGLE_RANGE);
        GoalLocation.SetClientData(CLIENT_DATA_ANGLE);
        Angles.SetGoal(afAngle, afTolerance);
    }
    void ClearGoalAngle() { GoalLocation.ClearClientData(CLIENT_DATA_ANGLE | CLIENT_DATA_ANGLE_RANGE); }
    void SetStartAngle(float afAngle)
    {
        Angles.fStart = afAngle;
        StartLocation.ClearClientData(CLIENT_DATA_WALK);
        StartLocation.SetClientData(CLIENT_DATA_RUN);
    }
    void SetGoalExact()
    {
        GoalLocation.ClearClientData(CLIENT_DATA_WALK);
        GoalLocation.SetClientData(CLIENT_DATA_RUN);
    }
    void SetGoalLoose()
    {
        GoalLocation.ClearClientData(CLIENT_DATA_RUN);
        GoalLocation.SetClientData(CLIENT_DATA_WALK);
    }
    void ClearAllowPartialPath() { Parameters.ClearFlag(1); }
    void SetTraversalFlag(unsigned int auiFlag) { Parameters.SetTraversalFlag(auiFlag); }
    void SetAvoidance(unsigned int auiAvoidance) { Parameters.SetAvoidance(auiAvoidance); }

    BSPathingLocation StartLocation;    // 0x10
    PathingAngles Angles;               // 0x40
    BSPathingLocation GoalLocation;     // 0x58
    uint64_t unk88[5];
    PathfindingParameters Parameters;   // 0xb0
    uint64_t unke0[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spMovementParameters;   // 0x100
    uint64_t unk108[7];
};
static_assert(offsetof(BSPathingRequest, Angles) == 0x40, "angles to face");
static_assert(offsetof(BSPathingRequest, Parameters) == 0xb0, "request flags");
static_assert(offsetof(BSPathingRequest, spMovementParameters) == 0x100, "movement parameters");

class PathingRequest : public BSPathingRequest
{
public:
    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    PathingRequest();
};
static_assert(sizeof(PathingRequest) == 0x140, "pathing request");

class PathingRequestFly : public PathingRequest
{
public:
    PathingRequestFly();

    ObjectRefHandle hRef;               // 0x140
    unsigned int unk144;
    uint64_t unk148[3];
};
static_assert(sizeof(PathingRequestFly) == 0x160, "fly request");

class PathingRequestFlyLand : public PathingRequestFly
{
public:
    enum LAND_TYPE
    {
        LAND_NORMAL = 0,
        LAND_CRASH = 2
    };

    PathingRequestFlyLand();

    ObjectRefHandle hLandingMarker;     // 0x160
    unsigned int GroundLocation_x;
    uint64_t unk168;
    LAND_TYPE eLandType;                // 0x170
    uint64_t unk178;
};
static_assert(sizeof(PathingRequestFlyLand) == 0x180, "landing request");

typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSPathingRequestPtr;
typedef BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> PathingRequestPtr;
typedef BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount> PathingRequestFlyPtr;
typedef BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> PathingRequestFlyLandPtr;
typedef BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> IMovementParametersPtr;
typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> MovementControllerNPCPtr;

struct BSPathingFaceTarget
{
    enum FaceTargetType
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_POINT = 3
    };

    BSPathingFaceTarget(FaceTargetType aeType, const NiPoint3& arPoint, float afAngle, float afToleranceLeft, float afToleranceRight)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fToleranceLeft(afToleranceLeft), fToleranceRight(afToleranceRight) {}

    FaceTargetType eType;
    NiPoint3 Point;
    float fAngle;
    float fToleranceLeft;
    float fToleranceRight;
};

class IMovementPlannerDirectControl
{
public:
    virtual ~IMovementPlannerDirectControl();
    virtual void SetFaceTarget(const BSPathingFaceTarget& arTarget, float afBlendIn, float afBlendOut) = 0;
    virtual void ClearFaceTarget(const BSPathingFaceTarget& arTarget) = 0;
};

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unk10();
    virtual IMovementPlannerDirectControl* QInterface(const void* apInterfaceID);
};

// ---- followers and equipped items ----

template <class T>
struct ReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class ExtraFollower : public BSExtraData
{
public:
    struct FollowerInfo
    {
        ActorHandle hActor;
        unsigned int uiFlags;
    };

    FollowerInfo& GetFollower(unsigned int auiIndex) { return static_cast<FollowerInfo*>(Followers.data)[auiIndex]; }
    unsigned int GetFollowerCount() const { return Followers.size; }

    BSTArray<FollowerInfo, BSTArrayHeapAllocator> Followers;   // 0x18
};
static_assert(offsetof(ExtraFollower, Followers) == 0x18, "follower array");

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraFollower* GetFollowerExtra();

    uint64_t unk08[3];
    BSReadWriteLock ExtraListLock;      // 0x20
};
static_assert(offsetof(ExtraDataList, ExtraListLock) == 0x20, "extra data lock");

template <>
class BSTArray<EquippedItem, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class ActorEquipManager
{
public:
    void UnequipItems(Actor* apActor, const BSScrapArray<EquippedItem>& arItems, bool abQueue);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;                 // ActorEquipManager::pinstanceS

// Adds the visited equipped item to an array.
struct CollectEquippedItem
{
    explicit CollectEquippedItem(BSScrapArray<EquippedItem>& arItems) : rItems(arItems) {}
    BSScrapArray<EquippedItem>& rItems;
};

// Turns the collision of a visited node off.
struct DisableNodeCollision
{
};

// ---- process data ----

struct MiddleHighProcessData
{
    uint64_t unk00[26];
    NiPoint3 MountPosition;             // 0xd0
    NiPoint3 FurnitureEntryPoint;       // 0xdc
    NiPoint3 LastFollowPosition;        // 0xe8
    unsigned int hBleedoutAttacker_iBits;
    uint64_t unkf8[85];
    unsigned int fHeadHeightOffset;
    ObjectRefHandle hCurrentFurniture;  // 0x3a4
    uint64_t unk3a8[14];
    float fFurnitureAngle;              // 0x418
    unsigned int fFurnitureEntryFootstepDeltaTarget;
    float fPackageIdleTimer;            // 0x420
    unsigned int fEquippedWeight;
    uint64_t unk428[10];
    int iFurnitureMarkerID;             // 0x478
    unsigned int iOccupiedFurnitureMarkerId;
    uint64_t unk480[2];
    unsigned int eUseItem;
    short sAnimActionSuccess;           // 0x494
    unsigned short usUpdate3DModel;
    unsigned int unk498;
    bool bClothesChanged;               // 0x49c
};
static_assert(offsetof(MiddleHighProcessData, hCurrentFurniture) == 0x3a4, "current furniture");
static_assert(offsetof(MiddleHighProcessData, bClothesChanged) == 0x49c, "clothes changed");

enum COMMAND_TYPE
{
    COMMAND_RIDE = 11
};

struct HighProcessData
{
    uint64_t unk00[111];
    float fPackageEvalTimer;            // 0x378
    unsigned int fUseItemTimer;
    uint64_t unk380[59];
    unsigned int unk558;
    COMMAND_TYPE eCommandType;          // 0x55c
    uint64_t unk560[5];
    unsigned char bProcedureDoesEquip;
    bool bForceRotate;                  // 0x589
};
static_assert(offsetof(HighProcessData, eCommandType) == 0x55c, "command type");
static_assert(offsetof(HighProcessData, bForceRotate) == 0x589, "force rotate");

inline bool IsModifiedPackageFlagSet(const ActorPackage& arPackage, int aiFlag)
{
    return ((arPackage.iModifiedPackageFlag >> aiFlag) & 1) != 0;
}

inline NiPoint3A operator+(const NiPoint3A& arLeft, const NiPoint3A& arRight)
{
    return NiPoint3A(_mm_add_ps(arLeft, arRight));
}

// The reference behind a handle
inline NiPointer<TESObjectREFR> GetReference(const ObjectRefHandle& arHandle)
{
    NiPointer<TESObjectREFR> spReference;
    ObjectRefHandleInterface::GetSmartPointer(arHandle, spReference);
    return spReference;
}

extern "C"
{
    GuardPackageData* TESPackage_GetFollowPackageData(TESPackage* apPackage);                          // TESPackage::GetGuardPackageData
    TESObjectCELL* TESPackage_GetLocationCell(TESPackage* apPackage, Actor* apActor);             // TESPackage::GetLocationCell
    TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apProcess);                                 // AIProcess::GetRunOncePackage
    unsigned int AIProcess_GetFurnitureMarkerID(AIProcess* apProcess);                                // AIProcess::GetOccupiedFurnitureMarkerID
    bool TESFurniture_ShouldPlayerPathTo(const TESObjectREFR* apFurniture);                            // TESFurniture::ShouldPlayerPathTo
    bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR* apRef);                                  // TESObjectREFR::IsDragonCrashMarker
    float Actor_GetNormalizedAcceleration(const Actor* apActor);                                       // Actor::GetNormalizedDeceleration
    float Actor_GetNormalizedDeceleration(const Actor* apActor);                                       // Actor::GetNormalizedDeceleration
    bool Actor_GetCommandState(const Actor* apActor);                                        // Actor::GetCommandWorkshopState
    unsigned char Calendar_GetDay(Calendar* apCalendar);
    unsigned char TESPackage_QMaxSpeed(const TESPackage* apPackage);                        // TESPackage::QMaxSpeed
    unsigned int PathingRequestFlyLand_GetClassType();                                                    // PathingRequestFlyLand::GetClassType
    void AIProcess_ForEachEquippedItem_lambda_953a2414(AIProcess* apProcess, unsigned char aucSlot, const CollectEquippedItem& arFunctor);   // AIProcess::ForEachEquippedItem
    void BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(NiAVObject* apObject, const DisableNodeCollision& arFunctor);  // BSVisit::TraverseScenegraphNPCollision
    const MovementControllerNPCPtr& Actor_QMovementControllerNPC(const Actor* apActor);             // Actor::QMovementControllerNPC
    void Actor_BuildRequest_TESObjectCELL(Actor* apActor, const BSPathingRequestPtr& aspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell,
        TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abIgnoreLocks);   // Actor::BuildRequest
    bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor* apActor, const BSPathingRequestPtr& aspRequest);       // Actor::SetPathfindingGoal
    bool Actor_GetCurrentPathingRequest(Actor* apActor, BSPathingRequestPtr& aspRequest);             // Actor::GetCurrentPathingSolution
    void Actor_MakeMovementParametersRun(Actor* apActor, IMovementParametersPtr& aspParameters);       // Actor::MakeMovementParametersRun
}

// The rotated point, written into the caller's vector
inline void Rotate(const NiMatrix3& arRotation, const NiPoint3& arPoint, NiPoint3& arResult)
{
    arResult.x = arRotation.m_pEntry[0].v.x * arPoint.x + arRotation.m_pEntry[1].v.x * arPoint.y + arRotation.m_pEntry[2].v.x * arPoint.z;
    arResult.y = arRotation.m_pEntry[0].v.y * arPoint.x + arRotation.m_pEntry[1].v.y * arPoint.y + arRotation.m_pEntry[2].v.y * arPoint.z;
    arResult.z = arRotation.m_pEntry[0].v.z * arPoint.x + arRotation.m_pEntry[1].v.z * arPoint.y + arRotation.m_pEntry[2].v.z * arPoint.z;
}

// The rotation about the vertical axis, written row by row.
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    const DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2.v);
}

// src: PC_PDB_2019 0x140e52110
// The player, as every caller asks for it
inline PlayerCharacter* GetPlayer() { return pPlayer_2; }

inline float SqrLength(const NiPoint3A& arVector) { return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(arVector)); }

void AIProcess::ProcessTravel_High(Actor* apActor, bool abNewpackage, bool abInterateindex, int aemovemode, bool abSecondLoc)
{
    GetPackageThatIsRunning();
    TESPackage* pPackage = GetPackageThatIsRunning();
    bool bNotPathing;
    if (apActor == GetPlayer() && !(GetPlayer()->ucControlFlags & 2))
        bNotPathing = true;
    else
        bNotPathing = !apActor->IsPathing();
    if (pPackage)
    {
        if (apActor->DidPathingFail() && apActor != GetPlayer())
        {
            apActor->EndInterruptPackage(false);
        }
        else
        {
            const int iPackageType = pPackage->GetPackageType();
            if (GetPackageIdleDone())
                return;

            const bool bUseFurniture = iPackageType != PACKAGE_SANDBOX && iPackageType != PACKAGE_WANDER;
            bool bSecondLoc = false;
            if (iPackageType == PACKAGE_FOLLOW)
            {
                if (TESPackage_GetFollowPackageData(pPackage)->pTarget)
                {
                    bSecondLoc = true;
                    SetTarget(apActor, ObjectRefHandleInterface::GetHandle(apActor));
                }
                else
                {
                    AddToProcedureIndexRunning(apActor, 1);
                }
            }
            else if (iPackageType == PACKAGE_DIALOGUE || iPackageType == PACKAGE_SEARCH_FOR_ATTACKER)
            {
                if (!pPackage->GetPackageLocation() || (pPackage->GetLocationReference(apActor) == apActor && pPackage->GetPackageLocation()->GetLocType() != PACK_LOC_NEAR_EDITOR))
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
            }

            if (!bSecondLoc)
                bSecondLoc = abSecondLoc;

            float fDistanceSq;
            if (bSecondLoc)
                fDistanceSq = apActor->GetDistanceSqFromPoint(pPackage->GetSecondLocationCoord(apActor));
            else
                fDistanceSq = apActor->GetDistanceSqFromPoint(pPackage->GetLocationCoord(apActor));

            ObjectRefPtr pRef;
            ObjectRefPtr spgeneric(hGenericLocation);
            ObjectRefPtr sptarget(hTarget);

            if (bSecondLoc && pPackage->GetPackageSecondLocation())
                pRef = pPackage->GetPackageSecondLocation()->GetLocReference();
            else if (pPackage->GetPackageLocation())
                pRef = pPackage->GetPackageLocation()->GetLocReference();

            if (!pRef && spgeneric && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this))
                pRef = spgeneric;
            else
                hGenericLocation = BSUntypedPointerHandle_21_5_hNull;

            const float fUnspecifiedRadius = real_bf800000;
            bool bAtLocation = pPackage->IsActorAtLocation(apActor, false, fUnspecifiedRadius, false);

            ObjectRefPtr spcurrentFurniture(pMiddleHigh->hCurrentFurniture);
            const SIT_SLEEP_STATE eSitSleepState = apActor->GetSitSleepState();
            bool bDone = false;

            if (bUseFurniture)
            {
                if (pRef && pRef->IsFurniture())
                {
                    if ((spcurrentFurniture == pRef && eSitSleepState == SITTING) || eSitSleepState == SLEEPING)
                    {
                        if (pPackage->IsMustComplete() && !pPackage->pPackTarget)
                            pHigh->fPackageEvalTimer = 0.0f;
                        // Q14: each way out has its own return; writing them out separately is our choice of form
                        if (!abInterateindex)
                            return;
                        AddToProcedureIndexRunning(apActor, 1);
                        return;
                    }
                    if (eSitSleepState == NORMAL && bNotPathing && apActor != GetPlayer() && spcurrentFurniture)
                    {
                        if (spcurrentFurniture->GetMarkerUsed(AIProcess_GetFurnitureMarkerID(this), true))
                        {
                            // Q14: separate returns, as above
                            if (!abInterateindex)
                                return;
                            AddToProcedureIndexRunning(apActor, 1);
                            return;
                        }
                    }
                    if (spcurrentFurniture && pRef != spcurrentFurniture && eSitSleepState == SITTING)
                    {
                        apActor->InitiateGetUpPackage();
                        return;
                    }
                }
            }

            if (pRef && pRef->IsFurniture() && !bNotPathing && !spcurrentFurniture)
            {
                if (pMiddleHigh->iFurnitureMarkerID != -1)
                    ClearFurniture(*apActor, SIT_SLEEP_COUNT);
            }

            Actor* pRefActor = 0;
            if (pRef)
                pRefActor = pRef->IsActorForm();

            if (bNotPathing || (pRef && spcurrentFurniture != pRef && pRef->IsFurniture()))
            {
                if (pRef)
                {
                    if (pRef->IsFurniture())
                    {
                        if (!spcurrentFurniture)
                        {
                            pMiddleHigh->hCurrentFurniture = GetReferenceHandle(pRef);
                            spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                        }
                        if (pMiddleHigh->iFurnitureMarkerID == -1)
                        {
                            spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                            TESObjectCELL* pActorCell = apActor->GetParentCell();
                            if (pActorCell && (!pActorCell->IsInterior() || (spcurrentFurniture && pActorCell == spcurrentFurniture->GetParentCell())))
                            {
                                if (apActor->nWeaponState)
                                {
                                    apActor->DrawWeaponMagicHands(false);
                                    return;
                                }
                                if (spcurrentFurniture && CalculateFurnitureEntryPointandAnimation(*apActor, false))
                                {
                                    if (pMiddleHigh->FurnitureEntryPoint != NiPoint3::ZERO)
                                    {
                                        if (apActor == TESObjectREFR_pPlayerRefr && !TESFurniture_ShouldPlayerPathTo(spcurrentFurniture))
                                        {
                                            GetPlayer()->StopMoving(1.0f);
                                            bAtLocation = true;
                                            bNotPathing = true;
                                            GetPlayer()->SetPosition(pMiddleHigh->FurnitureEntryPoint, true);
                                            GetPlayer()->SetHeading(pMiddleHigh->fFurnitureAngle);
                                            BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(GetPlayer()->Get3D(false), DisableNodeCollision());
                                        }
                                        else
                                        {
                                            const float fSpeed = fNormalizedSpeedForPlayerToPathToFurnitureS_uValue_str;
                                            PathingRequestPtr spRequest(new PathingRequest());
                                            Actor_BuildRequest_TESObjectCELL(apActor, spRequest, pMiddleHigh->FurnitureEntryPoint, spcurrentFurniture->GetParentCell(),
                                                spcurrentFurniture->GetWorldSpace(), fAIMarkerDestinationRadius_uValue_str, 0, false);
                                            const float fAngleTolerance = DEG_TO_RAD_AIProcess_High * fFurnitureMarkerAngleTolerance_uValue_str;
                                            spRequest->SetGoalAngleToFace(pMiddleHigh->fFurnitureAngle, fAngleTolerance);
                                            spRequest->ClearAllowPartialPath();
                                            if (apActor == TESObjectREFR_pPlayerRefr)
                                            {
                                                spRequest->SetTraversalFlag(0x100);
                                                spRequest->SetAvoidance(0);
                                                NiPoint3 vectorToFurniture = pMiddleHigh->FurnitureEntryPoint;
                                                vectorToFurniture -= apActor->data.Location;
                                                float fHeading;
                                                if (vectorToFurniture.x == 0.0f && vectorToFurniture.y == 0.0f)
                                                    fHeading = apActor->GetHeading();
                                                else
                                                    fHeading = vectorToFurniture.GetZAngleFromVector();
                                                spRequest->SetStartAngle(fHeading);
                                                {
                                                    BSAutoLock<BSReadWriteLock, ReadLockPolicy> kLock(GetPlayer()->spExtraList->ExtraListLock);
                                                    ExtraFollower* pFollowers = GetPlayer()->spExtraList->GetFollowerExtra();
                                                    if (pFollowers)
                                                    {
                                                        for (unsigned int i = 0; i < pFollowers->GetFollowerCount(); ++i)
                                                        {
                                                            ActorPtr spactor(pFollowers->GetFollower(i).hActor);
                                                            if (spactor)
                                                                spRequest->SetActorAvoidanceParametersIgnoreOneActor(spactor->GetFormID());
                                                        }
                                                    }
                                                }
                                                spRequest->ClearGoalAngle();
                                                IMovementParametersPtr spMoveParameters(spRequest->spMovementParameters);
                                                if (spMoveParameters && spMoveParameters->GetType() == MovementParameters::GetClassType())
                                                {
                                                    MovementParameters* pParameters = static_cast<MovementParameters*>(spMoveParameters.operator->());
                                                    pParameters->SetSpeeds(fSpeed, Actor_GetNormalizedAcceleration(apActor), Actor_GetNormalizedDeceleration(apActor), DefaultRotationSpeedMultS_AIProcess_High,
                                                        apActor->GetNormalizedAngleAcceleration());
                                                }
                                            }
                                            spRequest->SetGoalExact();
                                            if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest))
                                            {
                                                bDone = true;
                                            }
                                            else
                                            {
                                                bNotPathing = false;
                                                if (apActor == TESObjectREFR_pPlayerRefr && Actor_QMovementControllerNPC(GetPlayer()).pPtr)
                                                {
                                                    GetPlayer()->SetAIControlledPackage(true);
                                                    IMovementPlannerDirectControl* pPlanner = Actor_QMovementControllerNPC(GetPlayer()).pPtr->QInterface(&IMovementSetState_TypeString);
                                                    if (pPlanner)
                                                    {
                                                        NiMatrix3 offsetMatrix;
                                                        offsetMatrix.MakeZRotation(pMiddleHigh->fFurnitureAngle);
                                                        __declspec(align(16)) NiPoint3A entryPoint;
                                                        entryPoint = pMiddleHigh->FurnitureEntryPoint;
                                                        __declspec(align(16)) NiPoint3A kOffset;
                                                        Rotate(offsetMatrix, NiPoint3(0.0f, 75.0f, 0.0f), kOffset);
                                                        __declspec(align(16)) NiPoint3A kPoint;
                                                        kPoint = entryPoint + kOffset;
                                                        BSPathingFaceTarget faceTarget(BSPathingFaceTarget::FACE_TARGET_POINT, kPoint, 0.0f, fAngleTolerance, fAngleTolerance);
                                                        pPlanner->SetFaceTarget(faceTarget, 1.0f, 1.0f);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                else if (apActor == GetPlayer())
                                {
                                    bDone = true;
                                }
                                else if (Actor_GetCommandState(apActor) && static_cast<int>(apActor->nWeaponState) < 3)
                                {
                                    AddToProcedureIndexRunning(apActor, 1);
                                    if (eSitSleepState == NORMAL)
                                        ClearFurniture(*apActor, SIT_SLEEP_COUNT);
                                    bDone = true;
                                }
                                else if (spcurrentFurniture && spcurrentFurniture->GetDistanceSqFromReference(apActor, false, false, true) > 40000.0f)
                                {
                                    PathingRequestPtr spRequest(new PathingRequest());
                                    Actor_BuildRequest_TESObjectCELL(apActor, spRequest, spcurrentFurniture->data.Location, spcurrentFurniture->GetParentCell(),
                                        spcurrentFurniture->GetWorldSpace(), 200.0f, 0, false);
                                    spRequest->SetGoalLoose();
                                    if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest))
                                        return;
                                    if (spcurrentFurniture->Get3D())
                                    {
                                        if (abInterateindex)
                                            AddToProcedureIndexRunning(apActor, 1);
                                        if (eSitSleepState == NORMAL)
                                            ClearFurniture(*apActor, SIT_SLEEP_COUNT);
                                    }
                                    bDone = true;
                                }
                                else if (static_cast<int>(apActor->nWeaponState) < 3)
                                {
                                    if (abInterateindex)
                                        AddToProcedureIndexRunning(apActor, 1);
                                    if (eSitSleepState == NORMAL)
                                        ClearFurniture(*apActor, SIT_SLEEP_COUNT);
                                    bDone = true;
                                }
                                else
                                {
                                    pMiddleHigh->hCurrentFurniture = GetReferenceHandle(pRef);
                                    spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                                }
                            }
                        }

                        if (!bDone)
                        {
                            if (eSitSleepState != NORMAL)
                            {
                                bAtLocation = true;
                            }
                            else if (pMiddleHigh->iFurnitureMarkerID != -1 && spcurrentFurniture->GetMarkerUsed(pMiddleHigh->iFurnitureMarkerID, true) &&
                                !apActor->IsPathingComplete())
                            {
                                ClearFurniture(*apActor, SIT_SLEEP_COUNT);
                                AddToProcedureIndexRunning(apActor, 1);
                                bDone = true;
                            }
                            else if (apActor->GetDistanceSqFromPoint(pMiddleHigh->FurnitureEntryPoint) <= fAIMarkerDestinationRadius_uValue_str * fAIMarkerDestinationRadius_uValue_str)
                            {
                                bAtLocation = true;
                            }
                        }
                    }
                    else if ((!Actor_GetCommandState(apActor) || (pHigh && pHigh->eCommandType == COMMAND_RIDE)) && pRefActor && pRefActor->IsMountable() &&
                        !pRefActor->IsDead(false))
                    {
                        const NiPoint3 kToMount = pMiddleHigh->MountPosition - apActor->data.Location;
                        if (apActor != GetPlayer() && kToMount.XYLength() > fAIMarkerDestinationRadius_uValue_str && !apActor->DidPathingFail())
                        {
                            PathingRequestPtr spRequest(new PathingRequest());
                            Actor_BuildRequest_TESObjectCELL(apActor, spRequest, pMiddleHigh->MountPosition, pRefActor->GetParentCell(), pRefActor->GetWorldSpace(),
                                fAIMarkerDestinationRadius_uValue_str, 0, false);
                            spRequest->SetGoalAngleToFace(pMiddleHigh->fFurnitureAngle, DEG_TO_RAD_AIProcess_High * fFurnitureMarkerAngleTolerance_uValue_str);
                            spRequest->ClearAllowPartialPath();
                            bNotPathing = false;
                            spRequest->SetGoalExact();
                            Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest);
                        }
                        else
                        {
                            apActor->StopMoving(1.0f);
                            apActor->SetPosition(pMiddleHigh->MountPosition, true);
                            apActor->SetHeading(pMiddleHigh->fFurnitureAngle);
                            SetFurniture(*apActor, pRefActor->GetHandle());
                            bAtLocation = true;
                            bNotPathing = true;
                            AddToProcedureIndexRunning(apActor, 1);
                            bDone = true;
                        }
                    }
                    else
                    {
                        bAtLocation = pPackage->IsActorAtLocation(apActor, false, fUnspecifiedRadius, false);
                    }
                }
                else
                {
                    ActorPtr spTargetActor;
                    if (sptarget)
                        spTargetActor = sptarget->IsActorForm();
                    if (bSecondLoc)
                        bAtLocation = pPackage->IsActorAtSecondLocation(spTargetActor, apActor, false, fUnspecifiedRadius, false);
                    else
                        bAtLocation = pPackage->IsActorAtLocation(apActor, false, fUnspecifiedRadius, false);
                    if (apActor->DoesFly() && apActor->nFlyState == FLY_STATE_HOVERING)
                        bAtLocation = true;
                }
            }

            if (apActor == GetPlayer() && bNotPathing && !bAtLocation && pMiddleHigh->FurnitureEntryPoint != NiPoint3::ZERO)
            {
                GetPlayer()->StopMoving(1.0f);
                bNotPathing = true;
                bAtLocation = true;
                GetPlayer()->SetPosition(pMiddleHigh->FurnitureEntryPoint, true);
                GetPlayer()->SetHeading(pMiddleHigh->fFurnitureAngle);
                GetPlayer()->SetAIControlledPackage(false);
                if (Actor_QMovementControllerNPC(apActor).pPtr)
                {
                    IMovementPlannerDirectControl* pPlanner = Actor_QMovementControllerNPC(apActor).pPtr->QInterface(&IMovementSetState_TypeString);
                    if (pPlanner)
                    {
                        BSPathingFaceTarget faceTarget(BSPathingFaceTarget::FACE_TARGET_NONE, NiPoint3_INFINITY_POINT3, 0.0f, FLT_MAX, FLT_MAX);
                        pPlanner->ClearFaceTarget(faceTarget);
                    }
                }
            }

            if (bDone)
                return;

            float fRadius = pPackage->GetPackageRadiusActorToLocation(apActor, bSecondLoc);
            if (pPackage->GetPackageType() == PACKAGE_WANDER && TESPackage_GetLocationCell(pPackage, apActor) && TESPackage_GetLocationCell(pPackage, apActor)->IsInterior())
                fRadius = 20.0f;

            if ((bAtLocation && bNotPathing) || apActor->DidPathingFail())
            {
                pMiddleHigh->fPackageIdleTimer = 0.0f;
                if (pPackage->GetPackageType() == PACKAGE_EAT && pRef && pRef->IsFurniture() && bAtLocation && !apActor->GetBestFoodItem())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
                if (apActor->DoesFly() && bAtLocation && pRef->IsSkyMarker() &&
                    (apActor->nFlyState == FLY_STATE_NONE || apActor->nFlyState == FLY_STATE_LANDING))
                {
                    apActor->InitiateGetUpPackage();
                    return;
                }
                if (bUseFurniture && pRef && pRef->IsFurniture() && bAtLocation)
                {
                    if (!spcurrentFurniture)
                    {
                        pMiddleHigh->hCurrentFurniture = GetReferenceHandle(pRef);
                        spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                    }
                    spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                    if (spcurrentFurniture)
                    {
                        TESObjectCELL* pActorCell = apActor->GetParentCell();
                        if (!pActorCell || !pActorCell->IsInterior() || pActorCell == spcurrentFurniture->GetParentCell())
                        {
                            if (eSitSleepState != SITTING && eSitSleepState != SLEEPING)
                            {
                                if (pMiddleHigh->sAnimActionSuccess == 0)
                                {
                                    AddToProcedureIndexRunning(apActor, 1);
                                    hGenericLocation = ObjectRefHandle();
                                    pMiddleHigh->sAnimActionSuccess = 1;
                                    return;
                                }
                                AlignToFurnitureAndAddPostAnimSitSleep(*apActor);
                            }
                            else
                            {
                                if (pPackage->IsMustComplete() && !pPackage->pPackTarget)
                                    pHigh->fPackageEvalTimer = 0.0f;
                                if (abInterateindex)
                                    AddToProcedureIndexRunning(apActor, 1);
                            }
                        }
                    }
                }
                else
                {
                    const bool bPathingFailed = apActor->DidPathingFail();
                    apActor->ClearPath();
                    if (!bPathingFailed)
                    {
                        if ((pRef && pRef->GetBaseForm()->IsHeadingMarker()) ||
                            (pPackage->GetPackageLocation() && pPackage->GetPackageLocation()->GetLocType() == PACK_LOC_NEAR_EDITOR))
                        {
                            if (!apActor->DidPathingFail() && eSitSleepState == NORMAL && (!pHigh || !pHigh->bForceRotate))
                            {
                                if (pRef)
                                    apActor->RequestRotate(pRef->data.Angle.z, fHeadingMarkerAngleTolerance_uValue_str * DEG_TO_RAD_AIProcess_High);
                                else
                                    apActor->RequestRotate(apActor->GetStartingAngle().z, FLT_MIN);
                            }
                        }
                    }
                    if (bPathingFailed && (pPackage->IsMustComplete() || (pPackage->IsMaintainSpeed() && pPackage->GetPackageType() == PACKAGE_TRAVEL)))
                        abNewpackage = true;
                    else if (abInterateindex)
                        AddToProcedureIndexRunning(apActor, 1);

                    if (pPackage->IsMustComplete() && !pPackage->GetOncePerDay() && !pPackage->pPackTarget)
                        pHigh->fPackageEvalTimer = 0.0f;
                    if (pPackage->GetOncePerDay() && (!pPackage->GetSchedule() || pPackage->GetSchedule()->iDuration == 0) &&
                        pPackage->GetPackageType() == PACKAGE_TRAVEL)
                    {
                        apActor->SetRunOnceExtraPackage(pPackage, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
                    }

                    ActorPackage* pActorPackage = CurrentPackage.pPackage ? &CurrentPackage : 0;
                    if (!pMiddleHigh->bClothesChanged && pActorPackage && IsModifiedPackageFlagSet(*pActorPackage, 21))
                    {
                        pMiddleHigh->bClothesChanged = true;
                        BSScrapArray<EquippedItem> itemArray;
                        AIProcess_ForEachEquippedItem_lambda_953a2414(apActor->pCurrentProcess, 0x2b, CollectEquippedItem(itemArray));
                        AIProcess_ForEachEquippedItem_lambda_953a2414(apActor->pCurrentProcess, 0x2c, CollectEquippedItem(itemArray));
                        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipItems(apActor, itemArray, false);
                    }
                }
                // Q14: separate returns, as above
                if (!apActor->DidPathingFail())
                    return;
                if (!abNewpackage)
                    return;
            }

            if (bAtLocation)
            {
                if (bNotPathing)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
            }
            else if (bNotPathing)
            {
                if (apActor->IsInSittingSleepingState(false))
                {
                    apActor->InitiateGetUpPackage();
                    return;
                }
                if (pRefActor && pRefActor->IsMountable())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
                if (pRef && pRef->IsFurniture())
                {
                    spcurrentFurniture = pMiddleHigh->hCurrentFurniture;
                    if (spcurrentFurniture && !spcurrentFurniture->Get3D())
                    {
                        PathingRequestPtr spRequest(new PathingRequest());
                        Actor_BuildRequest_TESObjectCELL(apActor, spRequest, spcurrentFurniture->data.Location, TESPackage_GetLocationCell(pPackage, apActor),
                            pPackage->GetLocationWorld(apActor), fAIFurnitureDestinationRadius_uValue_str, 0, false);
                        spRequest->SetGoalExact();
                        if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest))
                            return;
                    }
                    else if (spcurrentFurniture && spcurrentFurniture->Get3D() && CalculateFurnitureEntryPointandAnimation(*apActor, false))
                    {
                        pMiddleHigh->hCurrentFurniture = GetReferenceHandle(pRef);
                        PathingRequestPtr spRequest(new PathingRequest());
                        Actor_BuildRequest_TESObjectCELL(apActor, spRequest, pMiddleHigh->FurnitureEntryPoint, TESPackage_GetLocationCell(pPackage, apActor),
                            pPackage->GetLocationWorld(apActor), fAIMarkerDestinationRadius_uValue_str, 0, false);
                        spRequest->SetGoalAngleToFace(pMiddleHigh->fFurnitureAngle, DEG_TO_RAD_AIProcess_High * fFurnitureMarkerAngleTolerance_uValue_str);
                        spRequest->ClearAllowPartialPath();
                        spRequest->SetGoalExact();
                        if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest))
                            return;
                    }
                    else
                    {
                        SetProcedureIndexRunning(Procedure::GetProcedureCount(pPackage->GetProcedureType()) - 1);
                        return;
                    }
                }
                else if (eSitSleepState == NORMAL)
                {
                    NiPoint3 goalLocation = NiPoint3::ZERO;
                    if (bSecondLoc)
                        goalLocation = pPackage->GetSecondLocationCoord(apActor);
                    else
                        goalLocation = pPackage->GetLocationCoord(apActor);

                    PathingRequestPtr spRequest;
                    if (apActor->nFlyState != FLY_STATE_NONE && apActor->nFlyState != FLY_STATE_LANDING)
                    {
                        if (!pRef->IsSkyMarker())
                        {
                            BSPathingRequestPtr spcurRequest;
                            Actor_GetCurrentPathingRequest(apActor, spcurRequest);
                            if (spcurRequest && spcurRequest->GetType() == PathingRequestFlyLand_GetClassType())
                                return;
                            PathingRequestFlyLandPtr spLandRequest(new PathingRequestFlyLand());
                            spLandRequest->hRef = apActor->GetHandle();
                            if (pRef && pRef->GetBaseForm() != pXMarker)
                                spLandRequest->SetGoalAngleToFace(pRef->data.Angle.z, 0.0f);
                            const PathingRequestFlyLand::LAND_TYPE eLandType = pRef && TESObjectREFR_IsDragonCrashMarker(pRef) ? PathingRequestFlyLand::LAND_CRASH : PathingRequestFlyLand::LAND_NORMAL;
                            spLandRequest->eLandType = eLandType;
                            spLandRequest->hLandingMarker = pRef->GetHandle();
                            spRequest = spLandRequest;
                        }
                        else
                        {
                            PathingRequestFlyPtr spFlyRequest(new PathingRequestFly());
                            spFlyRequest->hRef = apActor->GetHandle();
                            spRequest = spFlyRequest;
                        }
                    }
                    else
                    {
                        spRequest = new PathingRequest();
                    }

                    if (bSecondLoc)
                    {
                        if (TESPackage_GetLocationCell(pPackage, apActor) || pPackage->GetLocationWorld(apActor))
                        {
                            Actor_BuildRequest_TESObjectCELL(apActor, spRequest, goalLocation, pPackage->GetSecondLocationCell(apActor),
                                pPackage->GetSecondLocationWorld(apActor), fRadius, 0, false);
                        }
                    }
                    else
                    {
                        if (TESPackage_GetLocationCell(pPackage, apActor) || pPackage->GetLocationWorld(apActor))
                        {
                            Actor_BuildRequest_TESObjectCELL(apActor, spRequest, goalLocation, TESPackage_GetLocationCell(pPackage, apActor),
                                pPackage->GetLocationWorld(apActor), fRadius, 0, false);
                        }
                    }

                    if (pRef && pRef->GetBaseForm())
                    {
                        TESForm* pBaseForm = pRef->GetBaseForm();
                        if (pBaseForm->IsHeadingMarker())
                            spRequest->SetGoalAngleToFace(pRef->data.Angle.z, FLT_MIN);
                        else if (pBaseForm->cFormType == FORM_TYPE_IDLE_MARKER)
                            spRequest->SetGoalAngleToFace(pRef->data.Angle.z, fIdleMarkerAngleTolerance_uValue_str * DEG_TO_RAD_AIProcess_High);
                    }
                    spRequest->SetGoalLoose();

                    ActorPackage* pActorPackage = GetActorPackageThatIsRunning();
                    if (pActorPackage && IsModifiedPackageFlagSet(*pActorPackage, 13))
                    {
                        IMovementParametersPtr spparameters;
                        Actor_MakeMovementParametersRun(apActor, spparameters);
                        spRequest->spMovementParameters = spparameters;
                    }
                    if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest))
                        return;
                }
            }

            // Q14: separate returns, as above
            if (!TESPackage_GetLocationCell(pPackage, apActor) && !pPackage->GetLocationWorld(apActor))
            {
                SetProcedureIndexRunning(Procedure::GetProcedureCount(pPackage->GetProcedureType()) - 1);
                return;
            }
            if (apActor->DidPathingFail() && !pPackage->IsMustComplete() && !pPackage->IsMaintainSpeed())
            {
                SetProcedureIndexRunning(Procedure::GetProcedureCount(pPackage->GetProcedureType()) - 1);
                return;
            }

            if (!bAtLocation)
            {
                if (eSitSleepState == NORMAL && !apActor->IsPathing())
                {
                    NiPointer<Actor> splocactor;
                    if (pPackage->GetPackageLocation())
                    {
                        ObjectRefPtr spLocRef(pPackage->GetPackageLocation()->GetLocReference());
                        ObjectRefPtr spgeneric2(GetGenericLocation());
                        if (!spLocRef && spgeneric2)
                            spLocRef = spgeneric2;
                        if (spLocRef)
                            splocactor = spLocRef->IsActorForm();
                    }

                    if (splocactor && (!splocactor->IsMountable() || Actor_GetCommandState(apActor)))
                    {
                        const NiPoint3& rTargetLocation = splocactor->data.Location;
                        __declspec(align(16)) NiPoint3A kMoved;
                        kMoved.x = pMiddleHigh->LastFollowPosition.x - rTargetLocation.x;
                        kMoved.y = pMiddleHigh->LastFollowPosition.y - rTargetLocation.y;
                        kMoved.z = pMiddleHigh->LastFollowPosition.z - rTargetLocation.z;
                        if (SqrLength(kMoved) > fAIMoveDistanceToRecalcFollowPath_uValue_str * fAIMoveDistanceToRecalcFollowPath_uValue_str ||
                            (fDistanceSq > fRadius * fRadius && bNotPathing))
                        {
                            PathingRequestPtr spRequest(new PathingRequest());
                            Actor_BuildRequest_TESObjectCELL(apActor, spRequest, rTargetLocation, splocactor->GetParentCell(), splocactor->GetWorldSpace(), fRadius, 0, false);
                            spRequest->SetGoalLoose();
                            bNotPathing = !Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest);
                            if (bNotPathing)
                                return;
                            pMiddleHigh->LastFollowPosition = rTargetLocation;
                        }
                    }

                    if (apActor != GetPlayer())
                    {
                        int iMoveMode;
                        ActorPackage* pActorPackage = GetActorPackageThatIsRunning();
                        if (pActorPackage && IsModifiedPackageFlagSet(*pActorPackage, 13))
                        {
                            const unsigned char ucPreferredSpeed = pActorPackage->ucPreferredSpeed;
                            const unsigned char ucMaxSpeed = TESPackage_QMaxSpeed(pPackage);
                            iMoveMode = apActor->GetMoveModeForMaxSpeed(ucPreferredSpeed < ucMaxSpeed ? ucMaxSpeed : ucPreferredSpeed);
                        }
                        else if (aemovemode == -1)
                        {
                            bool bPatrol = false;
                            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetPackageType() == PACKAGE_TRESPASS)
                                bPatrol = true;
                            const float fRadiusSq = fRadius * fRadius;
                            iMoveMode = CalculateMoveMode(apActor, fDistanceSq, fRadiusSq, fRadiusSq * 4.0f, bPatrol, true);
                        }
                        else
                        {
                            iMoveMode = aemovemode;
                        }
                        SetActorsAnimation(apActor, iMoveMode, false);
                        // The place the actor walks to; on furniture that is its entry point
                        // Q14: nothing in this function reads it afterwards
                        NiPoint3 goalLocation = pPackage->GetLocationCoord(apActor);
                        if (pRef && pRef->IsFurniture())
                            goalLocation = pMiddleHigh->FurnitureEntryPoint;
                    }
                    else if (!pRef || !pRef->IsFurniture())
                    {
                        if (apActor->IsInSittingSleepingState(false))
                            apActor->InitiateGetUpPackage();
                    }
                }
                // Q14: separate returns, as above
                if (!apActor->IsInSittingSleepingState(false))
                    return;
                apActor->InitiateGetUpPackage();
                return;
            }
            if (apActor->IsPathing())
                return;
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
    }
}
