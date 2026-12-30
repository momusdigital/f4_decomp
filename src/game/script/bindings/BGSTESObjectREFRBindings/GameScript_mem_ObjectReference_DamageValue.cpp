#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include "shared/BGSObjectInstanceT.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"

// src: PC_PDB_2019 0x140003110
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSStringPool { class Entry; }
template <class TInstance> class BSTSingletonImplicit;
class ActorValueInfo;
class BGSAction;
class ActorState;
class ActionQueue;
class bhkCharacterController;
class TESFaction;
class CombatGroup;
class PackageLocation;
class PerkEntryVisitor;
class AlchemyItem;
class MagicItem;
enum POWER_ATTACK_TYPE;
enum ACTOR_LIFE_STATE;
template <class TSmallArrayValue, int ISmallArraySize> class BSTSmallArray;
class BGSBodyPart;
class BGSBodyPartData;
class HitData;
enum STAGGER_MAGNITUDE;

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no
// member names are gaps named by their offset)
class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSOutfit;
class BGSSaveFormBuffer;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BSFixedString;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
struct FORM;
struct FORM_GROUP;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFile;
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
    enum CastingSource;
}
template <class TReferencedObject, class THandlePolicy> class BSPointerHandle;
template <class TScrapArrayValue> class BSScrapArray;
template <int IStaticStringSize> class BSStaticStringT;
template <class TScatterTableKey, class TScatterTableValue> struct BSTDefaultScatterTable;
template <class TEvent> class BSTEventSource;
template <class TMapKey, class TMapValue, template <class, class> class TMapAllocator> class BSTHashMap;
template <class TSmartPointerObject, template <class> class TSmartPointerPolicy> class BSTSmartPointer;
template <class TRefCountedObject> struct BSTSmartPointerIntrusiveRefCount;
template <int IHandleIndexBits, int IHandleAgeBits> class BSUntypedPointerHandle;
template <class TSettingValue> class SettingT;

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), methods GetHandle, parameter names, static members, the size, 0x110, gaps named by their offset)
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
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    unsigned char unknown0b8[0x58];
};

// src: PDB 1.10.155 (enumeration IMovementState::CHARACTER_STATE, its enumerators)
struct IMovementState
{
    enum CHARACTER_STATE
    {
        CS_ON_GROUND = 0,
        CS_JUMPING = 1,
        CS_IN_AIR = 2,
        CS_CLIMBING = 3,
        CS_FLYING = 4,
        CS_SWIMMING = 5,
        CS_FLOATING = 6
    };
};

// src: PDB 1.10.155 (class, virtual slots 198 to 272, the methods used with their parameter names, the size,
// 0x490; the other members are one gap named by their offset). A private copy of the kit's Actor (flag-only):
// the kit header declares no virtual list, so the game's slots cannot be reached through it.
class Actor : public TESObjectREFR
{
public:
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

    BGSBodyPartData* GetBodyPartData() const;
    bool CanMove() const;
    bool IsKnockedDown() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHit);
    void OnCrippleLimb(BGSBodyPart* apBodyPart);

    unsigned char unknown110[0x380];
};

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (member). A private copy of the kit's
// BSFixedString (flag-only): the kit header declares no constructor or destructor.
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class TPtrObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPtrObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator TPtrObject*() const { return m_pObject; }
    TPtrObject* operator->() const { return m_pObject; }

    TPtrObject* m_pObject;
};

// src: PDB 1.10.155 (class template, QInstance)
template <class TInstance>
class BSTSingletonImplicit
{
public:
    static TInstance& QInstance();
};

namespace BSContainer { enum ForEachResult; }
namespace BSJobs { class JobList; }
template <class TScrapArrayValue> class BSScrapArray;
template <class TSinkEvent> class BSTEventSink;
template <class TObjectArenaValue, class TObjectArenaAllocator, int IObjectArenaSize> class BSTObjectArena;
template <class THashPolicyKey> struct BSTScatterTableDefaultHashPolicy;
template <class TScrapMapKey, class TScrapMapValue> class BSTScrapHashMap;
template <class TSetValue, template <class> class TSetHashPolicy> class BSTSet;
template <class TThreadFunction> class BSTThreadScrapFunction;
struct BSTObjectArenaScrapAlloc;


namespace BSScript
{
// src: PDB 1.10.155 (enumeration ErrorLogger::Severity, its enumerators; the size, 0xa0)
class ErrorLogger
{
public:
    enum Severity
    {
        ERR_INFO = 0,
        ERR_WARNING = 1,
        ERR_ERROR = 2,
        ERR_FATAL = 3,
        ERR_COUNT = 4
    };

    unsigned char unknown000[0xa0];
};

class IComplexType;

// src: PDB 1.10.155 (enumeration TypeInfo::RawType, its enumerators; the union member, the default constructor)
class TypeInfo
{
public:
    enum RawType
    {
        NONE = 0,
        OBJECT = 1,
        STRING = 2,
        INT = 3,
        FLOAT = 4,
        BOOL = 5,
        VAR = 6,
        STRUCT = 7,
        TYPE_MAX = 8,
        ARRAY_TYPE_START = 10,
        ARRAY_OBJECT = 11,
        ARRAY_STRING = 12,
        ARRAY_INT = 13,
        ARRAY_FLOAT = 14,
        ARRAY_BOOL = 15,
        ARRAY_VAR = 0x10,
        ARRAY_STRUCT = 0x11,
        ARRAY_TYPE_MAX = 0x12,
        RAWTYPE_FORCE_UINT32_SIZE = -1
    };

    TypeInfo()
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = NONE;
    }

    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

// src: PC_PDB_2019 0x14270a120, 0x14270a140; src: PDB 1.10.155 (virtual slots)
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal
{
// src: PDB 1.10.155 (class template, members, the constructor, the virtual slot)
template <class TErrorLoggerMessage>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(TErrorLoggerMessage aMessage) : Message(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    TErrorLoggerMessage Message;
    mutable BSFixedString sCachedValue;
};
}

// src: PDB 1.10.155 (members, the constructors, Assign and the destructor)
class Variable
{
public:
    Variable()
    {
        uiValue = 0;
    }
    Variable(const Variable& arOther)
    {
        uiValue = 0;
        Assign(arOther);
    }
    ~Variable();

private:
    void Assign(const Variable& arOther);

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

    class Array;
    class BoundScript;
    class IFunction;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class ITypeLinkedCallback;
    struct LogEvent;
    class Object;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;


    // src: PDB 1.10.155 (class, virtual slots)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, unsigned int, BSScript::ErrorLogger::Severity) const = 0;

        template <class TErrorLoggerMessage>
        void PostErrorToLogger(TErrorLoggerMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };

} // namespace BSScript


// src: PDB 1.10.155 (enumeration STAGGER_MAGNITUDE, its enumerators)
enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0,
    STAGGER_SMALL = 1,
    STAGGER_MEDIUM = 2,
    STAGGER_LARGE = 3,
    STAGGER_EXTRA_LARGE = 4,
    STAGGER_MAGNITUDE_COUNT = 5,
    STAGGER_MAGNITUDE_MIN = 0,
    STAGGER_MAGNITUDE_MAX = 4
};

// src: PDB 1.10.155 (class, the two members used, the size, 0x478; the other members are gaps named by their offset)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    // src: PDB 1.10.155 (enumerations ActorValue::AVType and ActorValue::Flags, their enumerators)
    enum AVType
    {
        DERIVED_ATTRIBUTE = 0,
        ATTRIBUTE = 1,
        SKILL = 2,
        AI_ATTRIBUTE = 3,
        RESISTANCE = 4,
        CONDITION = 5,
        CHARGE = 6,
        INT_VALUE = 7,
        VARIABLE = 8,
        RESOURCE = 9,
        TYPE_COUNT = 10
    };

    enum Flags
    {
        DEPRECATED = 2,
        ENUMERATION = 4,
        NO_SCRIPT_MODAV = 8,
        CACHE = 0x10,
        CACHE_PERMANENT = 0x20,
        ALWAYS_CLAMP = 0x40,
        IMPLICIT_BASE_0 = 0x400,
        IMPLICIT_BASE_1 = 0x800,
        IMPLICIT_BASE_100 = 0x1000,
        IMPLICIT_USER_DEFINED = 0x2000,
        AVAILABLE_FLAG = 0x4000,
        DERIVED_ALWAYS = 0x8000,
        BASE_USE_AUTOCALCED_VALUE = 0x10000,
        MIN_ONE = 0x100000,
        MAX_TEN = 0x200000,
        MAX_ONE_HUNDRED = 0x400000,
        SCALE_BY_100 = 0x800000,
        PERCENTAGE = 0x1000000,
        DAMAGE_MIN_ZERO = 0x2000000,
        DAMAGE_IS_POSITIVE = 0x4000000,
        GOD_MODE_NO_DAMAGE = 0x8000000,
        DOES_NOT_RECOVER = 0x10000000,
        HARDCODED = -2147483647 - 1
    };

    unsigned char unknown000[0xd8];
    ActorValueInfo* pHEALTH;
    unsigned char unknown0e0[0x18];
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    unsigned char unknown100[0x378];
};

// src: PDB 1.10.155 (class, the members used at their offsets, IsFlagSet and QType, the size, 0x190; the other
// members are one gap named by their offset)
class ActorValueInfo : public TESForm
{
public:
    bool IsFlagSet(ActorValue::Flags aiFlag) const { return (uFlags & aiFlag) != 0; }
    ActorValue::AVType QType() const { return eAVType; }

    unsigned char unknown020[0x14c];
    unsigned int uFlags;
    ActorValue::AVType eAVType;
    unsigned char unknown174[0x1c];
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT, the enumerator the code passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_AOE_ATTACK = 0x97
};

class BGSDefaultObjectManager;

// src: PDB 1.10.155 (class, the member used, the size, 0xe00; these are gaps named by their offset)
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }

    TESForm* pObjectArray[394];
    bool pObjectInitArray[394];
};

// src: PDB 1.10.155 (class, the member used, the size, 0x38; these are gaps named by their offset)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* pForm;
    unsigned char unknown028[0x10];
};

// The default object ActionLegsCritical (src: PDB 1.10.155), read through its placeholder.
extern BGSDefaultObject ActionLegsCritical;

namespace BGSBodyPartDefs
{
    // src: PDB 1.10.155 (struct BGSBodyPartDefs::HitReactionData, the size, 0x28)
    struct HitReactionData
    {
        BSFixedString ChainStart;
        BSFixedString ChainEnd;
        BSFixedString VariableX;
        BSFixedString VariableY;
        BSFixedString VariableZ;
    };
}

// src: PDB 1.10.155 (struct, the members used at their offsets, the size, 0xa8; the other members are gaps
// named by their offset)
struct PART_DATA
{
    unsigned char unknown000[0x80];
    const ActorValueInfo* pActorValue;
    unsigned char unknown088[0xc];
    unsigned char cFlags;
    unsigned char unknown095[0x13];
};

// src: PDB 1.10.155 (class, the member used, IsOnCripplePart and QActorValue, the size, 0x150; these are gaps
// named by their offset)
class BGSBodyPart
{
public:
    bool IsOnCripplePart() const { return (Data.cFlags & 0x20) ? true : false; }
    const ActorValueInfo* QActorValue() const { return Data.pActorValue; }

    unsigned char unknown000[0x80];
    PART_DATA Data;
    unsigned char unknown128[0x28];
};

// src: PDB 1.10.155 (class, the member used, the size, 0x150; these are gaps named by their offset)
class BGSBodyPartData : public TESForm
{
public:
    unsigned char unknown020[0x38];
    BGSBodyPart* pPartArray[26];
    unsigned char unknown128[0x28];
};

class TESIdleForm;

// src: PDB 1.10.155 (class BGSKeyword, the size, 0x28; the other members are one gap named by their offset)
class BGSKeyword : public TESForm
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class, the base, the member, the size, 0x30)
class BGSAction : public BGSKeyword
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (class ActionInput, the nested struct Data and its union members and constructors, the
// enumeration ACTIONPRIORITY, members, the constructor, the virtual slots)
class ActionInput
{
public:
    // src: PDB 1.10.155 (enumeration)
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };

    // src: PDB 1.10.155 (struct, union members, the constructors)
    struct Data
    {
        Data(int aiData) : iData(aiData) {}
        Data(unsigned int auiData) : uiData(auiData) {}
        Data(float afData) : fData(afData) {}
        Data(bool abData) : iData(abData ? 1 : 0) {}

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

public:
    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;

    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};

// src: PDB 1.10.155 (class, members, the default constructor)
class ActionOutput
{
public:
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

// src: PDB 1.10.155 (class, bases, the member, the constructor with its parameters, the virtual slots)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0)
    {
    }

    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140f1e880; src: PDB 1.10.155 (class, the base, the constructor with its parameters, the
// virtual slots)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }

    virtual bool DoIt();
};

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* apObj, const char* apError, BSScript::IVirtualMachine* apVM, const unsigned int aStackID,
                      BSScript::ErrorLogger::Severity aSeverity);

    namespace
    {
        // src: PC_PDB_2019 0x1413fbad0
        void LogOPError(const ActorValueInfo* apInfo, const char* asError, const BSScript::IVirtualMachine* apVM, unsigned int auiStackID);

        // src: PC_PDB_2019 0x141404620
        void mem_ObjectReference_DamageValue(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                             const ActorValueInfo* arg1, float arg2)
        {
            if (arg1)
            {
                if (!arg1->IsFlagSet(ActorValue::NO_SCRIPT_MODAV))
                {
                    float fValue = fabsf(arg2);
                    if (!arg1->IsFlagSet(ActorValue::DAMAGE_IS_POSITIVE))
                        fValue = -fValue;

                    Actor* pActor = apSelf->cFormType == 0x41 ? static_cast<Actor*>(apSelf) : 0;  // 0x41 is ACHR_ID
                    if (pActor && arg1 == BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH && pActor->IsChild())
                    {
                        pActor->HandleHealthDamage(0, fValue);
                        return;
                    }

                    float fCurrentValue = apSelf->GetActorValue(*arg1);
                    apSelf->ModActorValue(AVM_DAMAGE, *arg1, fValue);  // AVM_DAMAGE

                    if (arg1->QType() == ActorValue::CONDITION && fCurrentValue > 0.0f && apSelf->GetActorValue(*arg1) <= 0.0f && pActor)
                    {
                        const ActorValueInfo* pIgnoreCrippledLimbs = BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;  // Q14: the ignore-crippled-limbs value, kept for the bytes (the PDB lists no such local); 764 B with it (exact), 773 B without it with 677 bytes differing
                        if (pActor->GetActorValue(*pIgnoreCrippledLimbs) == 0.0f)
                        {
                            if (pActor->IsKnockedDown())
                            {
                                TESActionData action(ActionInput::AP_TRY, apSelf, static_cast<BGSAction*>(ActionLegsCritical.pForm), 0, ActionInput::Data(0.0f));
                                action.DoIt();
                            }
                            else if (pActor->CanMove())
                            {
                                pActor->Stagger(STAGGER_EXTRA_LARGE,
                                                static_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_AOE_ATTACK)), 0);
                            }

                            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
                            for (unsigned int uiPart = 0; uiPart < 26; ++uiPart)
                            {
                                BGSBodyPart* pBodyPart = pBodyPartData->pPartArray[uiPart];
                                if (pBodyPart && pBodyPart->QActorValue() == arg1 && pBodyPart->IsOnCripplePart())
                                    pActor->OnCrippleLimb(pBodyPart);
                            }
                        }
                    }
                }
                else
                {
                    LogOPError(arg1, "cannot be modified in scripts", apVM, auiStackID);
                }
            }
            else
            {
                const BSScript::Internal::CachedErrorMessageImpl<const char*> cachedError("Cannot DamageValue with None ActorValue");
                apVM->PostCachedErrorToLogger(cachedError, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        }
    }
}
