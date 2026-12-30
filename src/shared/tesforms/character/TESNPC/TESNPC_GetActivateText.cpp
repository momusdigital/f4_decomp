#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSStaticStringT.h"
#include "shared/BGSEquipIndex.h"
#include "shared/HandleManager.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSForcedLocRefType.h"

// src: PC_PDB_2019 0x1405b6fe0 (function name, parameter names and the locals)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; template parameter
// names are ours; ranges no member names are gaps named by their offset)
// Private stand-ins of the flag-only kit classes TESObjectREFR and Actor, which the kit ships without their virtual
// lists: the virtual calls below need the slots the PDB numbers.

class Actor;
class ActorValueInfo;
class BGSLocation;
class BGSOutfit;
class BSAnimationUpdateData;
class BSFaceGenNiNode;
class BipedAnim;
class BSTransformDeltaEvent;
class DialogueResponse;
class Explosion;
class MagicCaster;
class NiAVObject;
class NiNode;
class Projectile;
class TargetEntry;
class TESActorBase;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TrapData;
class TrapEntry;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct bhkCharacterMoveFinishEvent;
struct bhkCharacterStateChangeEvent;
struct bhkNonSupportContactEvent;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
struct MenuOpenCloseEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
enum BIPED_OBJECT
{
};
enum IO_TASK_PRIORITY
{
};
enum RESET_3D_FLAGS
{
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)


// src: PDB 1.10.155 (class template, the dereference)
template <class T> class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	NiPointer(T* apObject) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};


// src: PC_PDB_2019 0x14000ac90; src: PDB 1.10.155 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, the const-reference overload)
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry: members, IsValid, IsInUse and QAge)
template <class Handle> class BSPointerHandleManager
{
public:
	class Entry
	{
	public:
		bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries, read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90; src: PDB 1.10.155 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer with its parameters, the const-reference overload)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
	if (aHandle.iBits)
	{
		const unsigned int uiIndex = aHandle.iBits & 0x1fffff;
		const unsigned int uiAge = aHandle.iBits & 0x3e00000;
		const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
		if (!rEntry.IsValid(uiAge) || spSmartPointerOut->m_uiRefCount >> 11 != uiIndex)
			spSmartPointerOut = 0;
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T,Manager>>: base and constructor from a handle)
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
	BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
	{
		BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
	}
};


template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;

// src: PDB 1.10.155 (members, GetDroppedWeapon with its parameters, GetDroppedShieldTorchStaff with its parameter;
// the size, 0x28)
class ExtraDataList
{
public:
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& aspDropped, const TESBoundObject* apForm);
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDropped);

    uint8_t unknown000[0x28];
};

class BGSInventoryItem
{
public:
    class Stack;
};

// src: PDB 1.10.155 (class template, members, SPrintF with its parameters; the size, 0x10)
template <class T, int Index, template <class, int> class TAllocator>
class BSStringT
{
public:
    int SPrintF(const char* apFormat, ...);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
template <class T, int I>
class DynamicMemoryManagementPol;

// src: PC_PDB_2019 0x141b42020 (operator==)
// src: PDB 1.10.155 (the member)
bool operator==(const BSFixedString& arString, const char* apString);

namespace FixedStrings
{
    // FixedStrings::strEnglish, a .data global with no name in the shared map.
    extern BSFixedString FixedStrings_strEnglish;
}

// src: PDB 1.10.155 (class, the member, the destructor)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (class template, members, the handle type)



// src: PDB 1.10.155 (flags template: the member, GetBit with its parameter)
template <class T, class U>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return (Flags >> auiBit) & 1; }

    unsigned int Flags;
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};

// src: PDB 1.10.155 (base, the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject
{
public:
    uint8_t unknown068[0x148];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESRaceForm : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base, the size, 0x38)
class BGSOverridePackCollection : public BaseFormComponent
{
public:
    uint8_t unknown008[0x30];
};


// src: PDB 1.10.155 (base, the size, 0x10)
class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

namespace BGSCharacterMorph
{
    struct Transform;
}

// src: PC_PDB_2019 0x1405b4ad0 (CalcFacialBoneTransform), 0x1405b6f40 (GetActivateOverrideText), 0x1405c09b0
// (MorphFaceBone); src: PDB 1.10.155 (bases, the size, 0x308, gaps named by their offset)
class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType,
               public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated,
                                 BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString);
    bool GetActivateOverrideText(BGSLocalizedString& arOutString) const;
    void CalcFacialBoneTransform(BGSCharacterMorph::Transform& arTransform, const BSFixedString& arcBone) const;

private:
    void MorphFaceBone(NiAVObject* apObj, bool aUpdate3D) const;

public:
    uint8_t unknown220[0xe8];
};

// src: PDB 1.10.155 (class, the enumeration, members, QPlayerDialogueScene and QFlagIsSet with their parameters,
// the size, 0xe8)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    enum Flag
    {
        BeginOnQuestStart = 0,
        StopQuestOnEnd = 1,
        ShowAllTextInEditor = 2,
        Repeats = 3,
        Interruptible = 4,
        PlayerDialogue = 5,
        NoPlayerExitDialogue = 6,
        PlayerRadioStation = 7,
        BroadCastScene = 8,
        PauseActorsCurrentSceneinDialogue = 9,
        LookAhead = 10,
        AllowDialogueCamera = 11,
        NoFollowerIdleChatter = 12
    };

    bool QFlagIsSet(Flag aeFlag) const { return (uiFlags >> aeFlag) & 1; }
    bool QPlayerDialogueScene() const
    {
        return pTemplateScene ? pTemplateScene->BGSScene_QPlayerDialogueScene() : QFlagIsSet(PlayerDialogue);
    }

    // BGSScene::QPlayerDialogueScene (no name in the shared map at this address).
    bool BGSScene_QPlayerDialogueScene() const;

    uint8_t unknown028[0x88];
    BGSScene* pTemplateScene;  // b0
    unsigned int uiFlags;      // b8
    uint8_t unknown0bc[0x2c];
};

// src: PC_PDB_2019 0x14040b760 (GetDisplayFullName), 0x140410140 (IsCrimeToActivate), 0x1403fb4e0
// (GetInventoryCount); src: PDB 1.10.155 (bases, virtual slots 74 to 192 (overload groups in descending slot
// order), the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual ~TESObjectREFR();
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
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
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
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

    const char* GetDisplayFullName();
    bool IsCrimeToActivate();
    int GetInventoryCount(bool, bool) const;

    uint8_t unknown060[0xa0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PC_PDB_2019 0x140da2610 (GetCommandingActor), 0x140e0fa30 (SeatAvailableOnMount), 0x1400243e0
// (IsSneaking), 0x140db9060 (GetAllowPickpocket), 0x140d889d0 (CanTalk); src: PDB 1.10.155 (bases, members,
// the enumerations, the size, 0x490, gaps named by their offset)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    enum BOOL_FLAGS
    {
        BOOL_SCENE_PACKAGE = 0,
        BOOL_IS_A_MOUNT = 1,
        BOOL_IS_MOUNT_POINT_CLEAR = 2,
        BOOL_IS_GETTING_ONOFF_MOUNT = 3,
        BOOL_IN_RANDOM_SCENE = 4,
        BOOL_NO_BLEEDOUT_RECOVERY = 5,
        BOOL_IN_BLEEDOUT_ANIMATION = 6,
        BOOL_CAN_DO_FAVOR = 7,
        BOOL_SHOULD_ANIMGRAPH_UPDATE = 8,
        BOOL_CAN_SPEAK_TO_ESSENTIAL_DOWN = 9,
        BOOL_BRIBED_BY_PLAYER = 10,
        BOOL_ANGRY_WITH_PLAYER = 11,
        BOOL_TRESPASSING = 12,
        BOOL_CAN_SPEAK = 13,
        BOOL_IN_KILL_MOVE = 14,
        BOOL_ATTACK_ON_SIGHT = 15,
        BOOL_IS_COMMANDED_ACTOR = 0x10,
        BOOL_FORCE_ONE_ANIMGRAPH_UPDATE = 0x11,
        BOOL_ESSENTIAL = 0x12,
        BOOL_PROTECTED = 0x13,
        BOOL_ATTACKING_DISABLED = 0x14,
        BOOL_CASTING_DISABLED = 0x15,
        BOOL_SCENE_HEADTRACK_ROTATION = 0x16,
        BOOL_FORCE_INC_MIN_BONE_UPDATE = 0x17,
        BOOL_CRIME_SEARCH = 0x18,
        BOOL_MOVING_INTO_LOADED_AREA = 0x19,
        BOOL_DO_NOT_SHOW_0N_STEALTH_METER = 0x1a,
        BOOL_MOVEMENT_BLOCKED = 0x1b,
        BOOL_ALLOW_INSTANT_FURNITURE_POP_IN_PLAYER_CELL = 0x1c,
        BOOL_FORCE_ANIMGRAPH_UPDATE = 0x1d,
        BOOL_CHECK_ADD_EFFECT_DUAL_CAST = 0x1e,
        BOOL_UNDERWATER = 0x1f
    };

    bool GetFlag(BOOL_FLAGS aeFlag) const { return (uiFlags >> aeFlag) & 1; }
    bool IsMount() const { return GetFlag(BOOL_IS_A_MOUNT); }
    bool CanEssentialDownSpeak() const { return GetFlag(BOOL_CAN_SPEAK_TO_ESSENTIAL_DOWN); }
    bool QNotShowOnStealthMeter() const { return m_uFlags.GetBit(BOOL_DO_NOT_SHOW_0N_STEALTH_METER); }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    bool SeatAvailableOnMount(const Actor* apActor) const;
    bool IsSneaking() const;
    bool GetAllowPickpocket() const;
    bool CanTalk();

    uint8_t unknown138[0x198];
    NiTFlags<unsigned int, Actor> m_uFlags;  // 2d0
    uint8_t unknown2d4[0x168];
    unsigned int uiFlags;  // 43c
    unsigned int uiMoreFlags;
    uint8_t unknown444[0x4c];
};

// src: PC_PDB_2019 0x140eb5ce0 (GetActorDoingPlayerCommand), 0x140eb7140 (ObjectCloseEnoughToPickUp);
// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
    bool ObjectCloseEnoughToPickUp(const TESObjectREFR* apObject) const;
};

// pPlayer, a .data global with no name in the shared map.
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PC_PDB_2019 0x14372fc90 (sAttack), 0x14372f5b8 (sSearch), 0x143730140 (sEmpty), 0x14372fc78 (sRide),
// 0x14372f588 (sSteal), 0x14372f5a0 (sPickpocket), 0x14372fc60 (sTalk), 0x1436d4b38 (sLanguage)
extern SettingT<GameSettingCollection> sAttack;
extern SettingT<GameSettingCollection> sSearch;
extern SettingT<GameSettingCollection> sEmpty;
extern SettingT<GameSettingCollection> sRide;
extern SettingT<GameSettingCollection> sSteal;
extern SettingT<GameSettingCollection> sPickpocket;
extern SettingT<GameSettingCollection> sTalk;
extern SettingT<INISettingCollection> sLanguage;

// src: PC_PDB_2019 0x1405b6fe0
bool TESNPC::GetActivateText(TESObjectREFR *apItemActivated,
                             BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString) {
  bool result = false;
  if (apItemActivated) {
    Actor *actor = apItemActivated->cFormType == 0x41
                       ? static_cast<Actor *>(apItemActivated)
                       : 0;
    if (actor) {
      BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommander(actor->GetCommandingActor());
      if (spcommander.m_pObject && !actor->IsMount()) {
        if (FixedStrings::FixedStrings_strEnglish == sLanguage.uValue.str)
          arstrResultString.SPrintF("%s's %s", actor->GetDisplayFullName(),
                                    spcommander.m_pObject->GetDisplayFullName());
        else
          arstrResultString.SPrintF("%s - %s",
                                    spcommander.m_pObject->GetDisplayFullName(),
                                    actor->GetDisplayFullName());
        result = true;
      }
    }
    NiPointer<TESObjectREFR> spdroppedWeapon, spdroppedShieldTorchStaff;
    if (actor) {
      actor->spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);
      actor->spExtraList->GetDroppedShieldTorchStaff(spdroppedShieldTorchStaff);
    }
    bool canSearch = !actor || actor->IsDead(true);
    bool empty = canSearch &&
                 !apItemActivated->GetInventoryCount(false, false) &&
                 !spdroppedWeapon.m_pObject && !spdroppedShieldTorchStaff.m_pObject;
    bool command = pPlayer_2->GetActorDoingPlayerCommand() &&
                   pPlayer_2->GetActorDoingPlayerCommand() != actor &&
                   actor && !actor->IsDead(false) &&
                   !pPlayer_2->ObjectCloseEnoughToPickUp(actor);
    if (!result) {
      result = true;
      if (actor && actor->GetCurrentScene() &&
          actor->GetCurrentScene()->QPlayerDialogueScene())
        result = false;
      else if (command)
        arstrResultString.SPrintF(
            "%s\n%s", apItemActivated->GetDisplayFullName(), sAttack.uValue.str);
      else if (empty)
        arstrResultString.SPrintF("%s\n%s\n%s",
                                  apItemActivated->GetDisplayFullName(),
                                  sSearch.uValue.str, sEmpty.uValue.str);
      else if (canSearch)
        arstrResultString.SPrintF(
            "%s\n%s", apItemActivated->GetDisplayFullName(), sSearch.uValue.str);
      else if (actor && actor->IsMount() &&
               pPlayer_2->SeatAvailableOnMount(actor)) {
        const char *verb =
            actor->IsCrimeToActivate() ? sSteal.uValue.str : sRide.uValue.str;
        arstrResultString.SPrintF("%s\n%s",
                                  apItemActivated->GetDisplayFullName(), verb);
      } else if (actor && !actor->IsMount() && pPlayer_2->IsSneaking() &&
                 !actor->QNotShowOnStealthMeter() && actor->GetAllowPickpocket())
        arstrResultString.SPrintF(
            "%s\n%s", apItemActivated->GetDisplayFullName(), sPickpocket.uValue.str);
      else if (actor && !actor->IsMount() &&
               (!pPlayer_2->IsSneaking() || actor->QNotShowOnStealthMeter()) &&
               actor->CanTalk() &&
               (actor->nLifeState != ACTOR_LIFE_STATE_ESSENTIAL_DOWN ||
                actor->CanEssentialDownSpeak())) {
        BGSLocalizedString altText;
        const char *verb = GetActivateOverrideText(altText)
                               ? altText.QString()
                               : sTalk.uValue.str;
        arstrResultString.SPrintF("%s\n%s",
                                  apItemActivated->GetDisplayFullName(), verb);
      } else
        result = false;
    }
  }
  return result;
}
