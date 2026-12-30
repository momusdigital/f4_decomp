#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "shared/BGSObjectInstanceT.h"
#include "types/ActiveEffectList.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSDialogueBranch.h"
#include "ActorState.h"

// src: PC_PDB_2019 0x140e9c1e0 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no member
// names are gaps named by their offset). The kit's TESObjectREFR.h and Actor.h are flag-only under Q5 and declare no
// virtuals or the methods this function calls, so private stand-ins carry the PDB's slots and members below; the
// kit's IKeywordFormBase.h, MagicTarget.h and ActorState.h are likewise flag-only and lack the members called here.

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
struct BSMovementDataChangedEvent;
class BSPathingRequest;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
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
class Projectile;
enum RESET_3D_FLAGS;
enum SIT_SLEEP_STATE;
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

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr);
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (pPtr != arspOther.pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names); the kit's BSPointerHandle.h is flag-only and declares none
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}

    bool operator==(const BSPointerHandle& ahOther) const { return this->iBits == ahOther.iBits; }
    bool operator!=(const BSPointerHandle& ahOther) const { return !(*this == ahOther); }
};

class HandleManager;

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: ObjectType, GetSmartPointer with its parameter names)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: the NiPointer base, the constructors from a handle)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    typedef typename TInterface::ObjectType ObjectType;
    typedef typename TInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class IKeywordFormBase: the destructor, the constructors, HasKeyword and CollectAllKeywords, the size, 0x8)
class IKeywordFormBase
{
public:
    IKeywordFormBase(const IKeywordFormBase&);
    IKeywordFormBase();
    IKeywordFormBase& operator=(const IKeywordFormBase&);

    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>&, const TBO_InstanceData*) const = 0;
};

// src: PDB 1.10.155 (class MagicTarget: the member, the two damage tests, the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    bool IsTakingHealthDamageFromActiveEffect();
    bool IsTakingRadDamageFromActiveEffect();

    uint8_t unknown008[0x8];
    unsigned char ucFlags;  // 0x10
    uint8_t unknown011[0x7];
};


struct LOADED_REF_DATA;
class BGSInventoryList;

// src: PDB 1.10.155 (struct OBJ_REFR: the member at its offset, the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 0x20
    uint8_t unknown028[0x8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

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
    virtual bool IsDead(bool abNotEssential) const;

    bool IsFurniture() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool HasFreeMarker(bool abIgnoreReservations);
    TESForm* GetOwner() const;
    bool IsAnOwner(const Actor* apTestOwner, bool abUseFaction, bool abRequiresOwner) const;
    bool IsCrimeToActivate();
    BGSLocation* GetCurrentLocation() const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    unsigned char unknown10c[0x4];
};

// src: PDB 1.10.155 (bases, the constructors, IsJumping and IsKnockedOut, the members used at their offsets, static
// members, the size, 0x490, gaps named by their offset; its virtual slots past TESObjectREFR's are not declared)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);

    bool IsJumping();
    bool IsKnockedOut() const;


    static bool bAllPointsVisible;
    static const unsigned int uiTypeID;

    unsigned char unknown2d0[0x30];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x134];
    unsigned int uiFlags;
    unsigned char unknown440[0x50];
};

// src: PDB 1.10.155 (class PlayerCharacter: the Actor base, byCharGenFlag at its offset, the size, 0xe10, the other
// bases and members are one gap)
class PlayerCharacter : public Actor
{
public:
    bool CanPassTime(TESObjectREFR* apBedRef, bool abShowFailureMessage, bool aAllowWaitWhileJumping);

    unsigned char unknown490[0x862];
    unsigned char byCharGenFlag;  // 0xcf2
    unsigned char unknowncf3[0x11d];
};

// src: PDB 1.10.155 (class TESObjectCELL: the TESForm base, GetCantWaitHere, sCellFlags at its offset, the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    bool GetCantWaitHere();

    unsigned char unknown020[0x20];
    unsigned short sCellFlags;  // 0x40
    unsigned char unknown042[0xae];
};

// src: PDB 1.10.155 (class BGSLocation: the TESForm base, bCleared at its offset, the size, 0x140)
class BGSLocation : public TESForm
{
public:
    unsigned char unknown020[0x114];
    bool bCleared;  // 0x134
    unsigned char unknown135[0xb];
};

// src: PDB 1.10.155 (class TESBoundObject: the TESForm base, the size, 0x68); furniture is a TESBoundObject
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PC_PDB_2019 0x1403150f0, 0x140315110; src: PDB 1.10.155 (class TESFurniture: the TESBoundObject base)
class TESFurniture : public TESBoundObject
{
public:
    bool CanSitOn();
    bool CanSleepOn();
};

// src: PDB 1.10.155 (classes TESFaction and TESNPC: the TESForm and TESActorBase bases)
class TESActorBase : public TESBoundObject
{
public:
    unsigned char unknown068[0x38];
};

class TESFaction : public TESForm
{
public:
    unsigned char unknown020[0x10];
};

class TESNPC : public TESActorBase
{
};

// src: PDB 1.10.155 (enumeration PTYPE: the enumerator this function passes)
enum PTYPE
{
    PTYPE_ALARM = 0x15
};

// src: PDB 1.10.155 (class AIProcess; GetOccupiedFurniture, the shared map has no name at this address)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture (src: PDB 1.10.155): the shared map has no name at this address.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const;
};

// src: PC_PDB_2019 0x140f06c10, 0x140f0e900, 0x140f08160, 0x140f08030; src: PDB 1.10.155 (class ProcessLists, the
// methods with their parameters)
class ProcessLists
{
public:
    bool IsActorTargetingREFinPackage(const TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh);
    bool AreHostileActorsNear(BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >* apHostileActorArray);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESFaction* apFaction, bool abDetection, bool abClosetoPlayer);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESNPC* apNpc, bool);
};

// src: PC_PDB_2019 0x140811870; src: PDB 1.10.155 (class BGSSynchronizedAnimationManager, IsReferenceInSynchronizedScene
// with its parameter)
class BGSSynchronizedAnimationManager
{
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning);
}

namespace PowerArmor
{
    // PowerArmor::GetFurnitureKeyword (src: PDB 1.10.155): the shared map has no name at this address.
    BGSKeyword* GetFurnitureKeyword();
}

// Globals whose shared-map names are placeholders, read through their addresses (src: PDB 1.10.155).
extern NiPointer<PlayerCharacter> pPlayer_2;       // pPlayer
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                    // ProcessLists' QInstancePtr pinstanceS
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
inline BGSSynchronizedAnimationManager* GetSyncMgr() { return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager; } // BGSSynchronizedAnimationManager's QInstancePtr pinstanceS
extern BGSKeyword* CantWaitKeyword_DO_pForm;                      // CantWaitKeyword_DO's keyword at +0x20
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull; // BSUntypedPointerHandle<21, 5>::hNull

// The failure messages: Setting values at their offsets (src: PDB 1.10.155), read through their placeholders.
extern const char* sNoWaitDefault_uValue_str; // sNoWaitDefault
extern const char* sNoWaitTrespass_uValue_str; // sNoWaitTrespass
extern const char* sNoWaitWarnToLeave_uValue_str; // sNoWaitWarnToLeave
extern const char* sNoWaitHostileActorsNear_uValue_str; // sNoWaitHostileActorsNear
extern const char* sNoWaitInAir_uValue_str; // sNoWaitInAir
extern const char* sNoWaitInCell_uValue_str; // sNoWaitInCell
extern const char* sNoWaitTakingHealthDamage_uValue_str; // sNoWaitTakingHealthDamage
extern const char* sNoWaitTakingRadDamage_uValue_str; // sNoWaitTakingRadDamage
extern const char* sNoWaitWhileAlarm_uValue_str; // sNoWaitWhileAlarm
extern const char* sNoSleepDefault_uValue_str; // sNoSleepDefault
extern const char* sNoSleepTrespass_uValue_str; // sNoSleepTrespass
extern const char* sNoSleepWarnToLeave_uValue_str; // sNoSleepWarnToLeave
extern const char* sNoSleepHostileActorsNear_uValue_str; // sNoSleepHostileActorsNear
extern const char* sNoSleepInAir_uValue_str; // sNoSleepInAir
extern const char* sNoSleepInCell_uValue_str; // sNoSleepInCell
extern const char* sNoSleepTakingHealthDamage_uValue_str; // sNoSleepTakingHealthDamage
extern const char* sNoSleepTakingRadDamage_uValue_str; // sNoSleepTakingRadDamage
extern const char* sNoSleepWhileAlarm_uValue_str; // sNoSleepWhileAlarm
extern const char* sNoSleepInOwnedBed_uValue_str; // sNoSleepInOwnedBed
extern const char* sObjectInUse_uValue_str; // sObjectInUse

struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned int uiBits = aHandle.iBits;
    if (uiBits)
    {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// src: PC_PDB_2019 0x140e9c1e0
bool PlayerCharacter::CanPassTime(TESObjectREFR* apBedRef, bool abShowFailureMessage, bool aAllowWaitWhileJumping)
{
    TESFurniture* pFurniture = 0;
    bool bCanPassTime;
    if (apBedRef && apBedRef->IsFurniture() && (pFurniture = static_cast<TESFurniture*>(apBedRef->data.pObjectReference), apBedRef->HasKeyword(CantWaitKeyword_DO_pForm, 0)))
    {
        bCanPassTime = false;
    }
    else
    {
        bCanPassTime = false;

    AIProcess* pProcess;
    TESForm* pOwner;
    if (pParentCell->GetCantWaitHere() || DoGetMoveModeBits(0x400) || (byCharGenFlag & 2))
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepInCell_uValue_str : sNoWaitInCell_uValue_str, "UIMenuCancel", true, true);
    }

    else if (((unsigned char)((unsigned int)uiFlags >> 12) & 1) != 0)
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepTrespass_uValue_str : sNoWaitTrespass_uValue_str, "UIMenuCancel", true, true);
    }

    else if (((unsigned char)((unsigned int)pParentCell->sCellFlags >> 9) & 1) != 0)
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepWarnToLeave_uValue_str : sNoWaitWarnToLeave_uValue_str, "UIMenuCancel", true, true);
    }

    else if (IsJumping() && aAllowWaitWhileJumping)
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepInAir_uValue_str : sNoWaitInAir_uValue_str, "UIMenuCancel", true, true);
    }

    else if (BSTSingletonSDMBase_pinstanceS_ProcessLists->IsActorTargetingREFinPackage(pPlayer_2, PTYPE_ALARM, false))
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepWhileAlarm_uValue_str : sNoWaitWhileAlarm_uValue_str, "UIMenuCancel", true, true);
    }

    else if (BSTSingletonSDMBase_pinstanceS_ProcessLists->AreHostileActorsNear(0) &&
        !(apBedRef && apBedRef->HasKeyword(PowerArmor::GetFurnitureKeyword(), 0)))
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepHostileActorsNear_uValue_str : sNoWaitHostileActorsNear_uValue_str, "UIMenuCancel", true, true);
    }

    else if (IsTakingHealthDamageFromActiveEffect())
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepTakingHealthDamage_uValue_str : sNoWaitTakingHealthDamage_uValue_str, "UIMenuCancel", true, true);
    }

    else if (IsTakingRadDamageFromActiveEffect())
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepTakingRadDamage_uValue_str : sNoWaitTakingRadDamage_uValue_str, "UIMenuCancel", true, true);
    }

    else if (IsKnockedOut() || (((unsigned char)((unsigned int)uiFlags >> 3) & 1) != 0) || GetSyncMgr()->IsReferenceInSynchronizedScene(GetHandle()))
    {
        if (abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(apBedRef ? sNoSleepDefault_uValue_str : sNoWaitDefault_uValue_str, "UIMenuCancel", true, true);
    }

    else if (!pFurniture)
        bCanPassTime = true;
    else if (!pFurniture->CanSitOn() && !pFurniture->CanSleepOn())
        ;
    else if ((pProcess = pPlayer_2->pCurrentProcess) && pProcess->GetOccupiedFurniture() == apBedRef->GetHandle())
        bCanPassTime = true;
    else if (!apBedRef->HasFreeMarker(true))
        SendHUDMessage::ShowHUDMessage(sObjectInUse_uValue_str, "UIMenuCancel", true, true);
    else if (!apBedRef->GetOwner() || apBedRef->IsAnOwner(this, true, false) || !apBedRef->IsCrimeToActivate())
        bCanPassTime = true;
    else
    {
        BGSLocation* pLocation = GetCurrentLocation();
        if (pLocation)
        {
            bCanPassTime = pLocation->bCleared;
        }
        else
        {
            pOwner = apBedRef->GetOwner();
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spact =
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
            if (pOwner->cFormType == 0xe)
            {
                spact = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(static_cast<TESFaction*>(pOwner), false, false));
                if (!spact)
                    bCanPassTime = true;
            }
            else
            {
                spact = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(static_cast<TESNPC*>(pOwner), false));
                if (spact && spact->IsDead(true))
                    bCanPassTime = true;
            }
        }
        if (!bCanPassTime && abShowFailureMessage)
            SendHUDMessage::ShowHUDMessage(sNoSleepInOwnedBed_uValue_str, "UIMenuCancel", true, true);
    }
    }
    return bCanPassTime;
}
