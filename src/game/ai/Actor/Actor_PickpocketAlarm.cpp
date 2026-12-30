#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ACTOR_VALUE_MODIFIER.h"
#include "ActorState.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "ENUM_FORM_ID.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x140d83530 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset; TESObjectREFR and Actor are private stand-ins (flag-only) because
// the kit headers carry no virtual list)

class Actor;
class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class DialogueResponse;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSFaceGenNiNode;
class BSFixedString;
class BShkbAnimationGraph;
class BipedAnim;
class Explosion;
class ExtraDataList;
class HandleManager;
class ActorValue;
class ActorValueInfo;
class Calendar;
class Crime;
class TESFaction;
class TESValueForm;
class MagicCaster;
class NiAVObject;
class NiNode;
class NiTransform;
class Projectile;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class TBO_InstanceData;
class hkVector4f;
struct hknpBodyId;
struct LOADED_REF_DATA;
enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
enum BIPED_OBJECT;
enum BSEventNotifyControl;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum POWER_ATTACK_TYPE;
enum RESET_3D_FLAGS;
enum SIT_SLEEP_STATE;
enum PTYPE;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace MagicSystem { enum CastingSource; }
template <class T0> class BGSObjectInstanceT;
// src: PDB 1.10.155 (class template over the kit untyped handle, the size, 0x4, and its member-wise copy
// constructor and assignment; a private stand-in for the flag-only kit header, whose empty form passes handles
// in registers where the game passes them by address)
template <class T0, class T1> class BSPointerHandle : public T1
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : T1(arOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; return *this; }
};

// src: PDB 1.10.155 (class, members pPostUpdateDispelList at 0x8 and ucFlags at 0x10, the size, 0x18; a private
// stand-in for the flag-only kit header, which includes the kit handle header this text replaces)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList; // 08
    unsigned char ucFlags;       // 10
    uint8_t unknown011[0x7];
};
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSource;
template <int I0> class BSStaticStringT;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

class BGSInventoryItem
{
public:
    class Stack;
};

// src: PDB 1.10.155 (IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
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
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    bool operator!=(const BSTSmartPointer& arspOther) const { return pPtr != arspOther.pPtr; }
    bool operator!() const { return pPtr == 0; }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class ExtraDismemberedLimbs;


// src: PDB 1.10.155 (class template, member Flags, GetBit and SetBit; parameter names are ours)
template <class T0, class T1>
class NiTFlags
{
public:
    bool GetBit(T0 aMask) const { return (Flags & aMask) != 0; }
    void SetBit(bool abSet, T0 aMask)
    {
        if (abSet)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T0 Flags;
};

#include "NiPointer.h"

// src: PDB 1.10.155 (class ActorValueOwner, the virtual functions in slot order and GetClampedActorValue with its
// parameter; the size, 0x8; a private stand-in because the kit header declares no such method)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual bool GetIsPlayerOwner() const;

    float GetClampedActorValue(const ActorValueInfo& arInfo) const;
};

// src: PDB 1.10.155 (class, the handle reference base is the kit's, virtual slots 74 to 197 (overload groups in descending slot order), members at their offsets, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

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
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvtC, BSTEventSource<BGSInventoryListEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEvtC, BSTEventSource<BSAnimationGraphEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent&, BSTEventSource<BSActiveGraphIfInactiveEvent>*);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;

    uint8_t CreateMaterialSwapArray[0x58];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    LOADED_REF_DATA* pLoadedData; // f0
    class BGSInventoryList* pInventoryList; // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 100
    unsigned short usRefScale;   // 108
    unsigned char eModelState;   // 10a
    bool bPredestroyed;          // 10b
    unsigned char unknown10c[0x4];
};

class AIProcess;
class bhkCharacterController;
class hknpCharacterContext;

// src: PDB 1.10.155 (class hknpCharacterState, enumerator hknpCharacterStateType with its enumerators)
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6,
        HK_CHARACTER_USER_STATE_2 = 7,
        HK_CHARACTER_USER_STATE_3 = 8,
        HK_CHARACTER_USER_STATE_4 = 9,
        HK_CHARACTER_USER_STATE_5 = 10,
        HK_CHARACTER_MAX_STATE_ID = 11
    };
};

// src: PDB 1.10.155 (getState, the size, 0x60)
class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

    uint8_t unknown000[0x60];
};

// src: PDB 1.10.155 (member Context at 0x2a0, member iFlags at 0x300, GetRadius, the size, 0x450)
class bhkCharacterController
{
public:
    float GetRadius() const;

    uint8_t unknown000[0x2a0];
    hknpCharacterContext Context;
    unsigned int iFlags;  // 300
    uint8_t unknown304[0x14c];
};

// src: PDB 1.10.155 (struct PACKAGE_DATA, members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;          // 00
    char cPackType;                   // 04
    char cInterruptOverrideType;      // 05
    unsigned char ucMaxSpeed;         // 06
    uint8_t unknown007[0x1];
    unsigned short iFOBehaviorFlags;  // 08
    unsigned short iPackageSpecificFlags; // 0a
};

// src: PDB 1.10.155 (base TESForm, member PackData at 0x20; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData; // 20
    uint8_t unknown02c[0xc8 - 0x2c];
};

// src: PDB 1.10.155 (GetCharController, GetCommandingActor, SetPickpocketed with its parameter, SetCrimeReaction with
// its parameter, CallforHelp with its parameters and EnterCombat with its parameters, the size, 0xe8;
// GetPackageThatIsRunning has no name in the shared map, so it keeps its FUN_ placeholder form as a member)
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    TESPackage* GetPackageThatIsRunning(); // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155)
    void SetPickpocketed(bool abPick);
    void SetCrimeReaction(Crime* apCrime);
    void CallforHelp(Actor* apActor, Crime* apCrime);
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apAlly);

    uint8_t unknown000[0xe8];
};

class ActorMover;


class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// src: PDB 1.10.155 (members, the size, 0x10)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        v.w = arRhs.v.w;
        v.z = arRhs.v.z;
        v.y = arRhs.v.y;
        v.x = arRhs.v.x;
        return *this;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member m_pEntry, FromEulerAnglesZXY with its parameters, the size, 0x30)
class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (base, virtual slots 0 and 1 are the kit NiRefObject's, the size, 0x10)
// src: PDB 1.10.155 (base, member m_pkParent at 0x28, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t DeleteKeywordData[0x18];
};

// src: PDB 1.10.155 (base, the TOP_FADENODE flag constant, QTopFadeNode and SetTopFadeNode, members m_kLocal at 0x30 and m_uFlags at 0x108, virtual slots 2 to 6, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    void SetTranslate(float afX, float afY, float afZ)
    {
        m_kLocal.m_Translate.x = afX;
        m_kLocal.m_Translate.y = afY;
        m_kLocal.m_Translate.z = afZ;
    }
    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

    bool QTopFadeNode() const { return ((m_uFlags.Flags >> 14) & 1) != 0; }
    void SetTopFadeNode(bool abTopFadeNode) { m_uFlags.SetBit(abTopFadeNode, TOP_FADENODE); }

    static const unsigned __int64 TOP_FADENODE = 0x4000;

    NiNode* m_pkParent;    // 28
    NiTransform m_kLocal;  // 30
    uint8_t unknown070[0x98];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint8_t unknown110[0x10];
};

class BSFadeNode : public NiAVObject
{
};

// src: PDB 1.10.155 (AttachObjectToMultibounds with its parameters, the size, 0xf0)
class TESObjectCELL
{
public:
    void AttachObjectToMultibounds(TESObjectREFR* apObject, bool abDismembered, bool abAttach);

    uint8_t unknown000[0xf0];
};


// src: PDB 1.10.155 (class BaseExtraList, HasExtra with its parameter, the size, 0x18)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char ucType) const;

    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (class ExtraDataList, base, members ExtraData at 0x8 and ExtraRWLock at 0x20, GetDismembermentExtra, the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDismemberedLimbs* GetDismembermentExtra();
    void AddToPlayerCrimeList(Crime* apCrime, float afAmount);

    uint8_t unknown004[0x4];
    BaseExtraList ExtraData;     // 08
    BSReadWriteLock ExtraRWLock; // 20
};


// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, Clear with its
// parameter, operator[] and QSize)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(const T& arItem);
};

class BSPathingCell;

// src: PDB 1.10.155 (base, virtual slots 0 to 9, the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(class BSPathingStreamWrite& arStream) const = 0;
    virtual void Read(class BSPathingStreamRead& arStream) = 0;
    virtual void FixupNumericID(class BSPathingNumericIDVisitor& arVisitor) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell) const = 0;
    virtual void GetSpace(class BSTSmartPointer<class BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& arspSpace) const = 0;
    virtual class bhkWorld* GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
};

class BSNavmeshInfo;
class BSTArrayHeapAllocator;


// src: PDB 1.10.155 (members, GetCell, the size, 0x30)
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;                                                                                     // 00
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;                                                                         // 10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;                               // 18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;                               // 20
    unsigned short usTriangle;                                                                             // 28
    unsigned char uiFlags;                                                                                 // 2a
    unsigned char uiClientData;                                                                            // 2b
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (members, the size, 0x48)
class BSPathingNode
{
public:
    BSPathingLocation Location;  // 00
    uint8_t CreateBlockBashData[0x18];
};

// src: PDB 1.10.155 (base, member CurrentPathingNodes at 0x90, the destructor, the size, 0xb0)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();

    uint8_t unknown008[0x88];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;  // 90
    uint8_t unknown0a8[0x8];
};

// src: PDB 1.10.155 (IsPathing, GetCurrentSolution with its parameter, the size, 0x10)
class ActorMover
{
public:
    bool IsPathing() const;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution) const;

    virtual ~ActorMover();
    uint8_t unknown008[0x8];
};


// src: PDB 1.10.155 (enumeration DETECTION_PRIORITY with its enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PDB 1.10.155 (enumeration EXTRA_DATA_TYPE, the enumerator this function tests)
enum EXTRA_DATA_TYPE
{
    EXTRA_ACTOR_INTERACTION = 0xa9
};

// src: PDB 1.10.155 (enumeration ACTOR_LIFE_STATE with its enumerators)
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

// src: PDB 1.10.155 (class templates BSPointerHandleManagerInterface with CreateHandle, GetHandle and GetSmartPointer and
// their parameters, and BSPointerHandleSmartPointer over its ObjectType, with its constructors taking a handle)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apPtr)
    {
        if (apPtr && (apPtr->m_uiRefCount & 0x3ff) == 0)
        {
            BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;
            hHandle.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
            return hHandle;
        }
        return CreateHandle(apPtr);
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename HandleManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        HandleManagerInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<typename HandleManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        HandleManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (enumeration PackageNS::CRIME_TYPE with its enumerators)
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_TYPE_NONE = -1,
        CRIME_TYPE_STEAL = 0,
        CRIME_TYPE_PICKPOCKET = 1,
        CRIME_TYPE_TRESPASS = 2,
        CRIME_TYPE_ATTACK = 3,
        CRIME_TYPE_MURDER = 4,
        CRIME_TYPE_ESCAPE = 5,
        CRIME_TYPE_UNUSED = 6,
        CRIME_TYPE_COUNT = 7
    };
}

// src: PDB 1.10.155 (enumeration PTYPE, the enumerator this function tests)
enum PTYPE
{
    PTYPE_PICKPOCKET_WARNING = 0x23
};

// src: PDB 1.10.155 (enumeration DIALOGUE_SUBTYPE, the enumerators this function passes)
enum DIALOGUE_SUBTYPE
{
    DST_COMBAT_PICKPOCKET = 0x31,
    DST_COMBAT_PICKPOCKET_NC = 0x36
};

// src: PDB 1.10.155 (struct FACTION_CRIME_DATA_VALUES, members; the size, 0x14)
struct FACTION_CRIME_DATA_VALUES
{
    bool bArrest;                       // 00
    bool bAttackOnSight;                // 01
    unsigned short iMurderCrimeGold;    // 02
    unsigned short iAssaultCrimeGold;   // 04
    unsigned short iTrespassCrimeGold;  // 06
    unsigned short iPickpocketCrimeGold; // 08
    uint8_t unknown00a[0x2];
    float fStealCrimeGoldMult;          // 0c
    unsigned short iEscapeCrimeGold;    // 10
    unsigned short iUnused;             // 12
};

// src: PDB 1.10.155 (struct FACTION_CRIME_DATA, members; the size, 0x48)
struct FACTION_CRIME_DATA
{
    TESObjectREFR* pFactionJailMarker;               // 00
    TESObjectREFR* pFactionWaitMarker;               // 08
    TESObjectREFR* pFactionStolenContainer;          // 10
    TESObjectREFR* pFactionPlayerInventoryContainer; // 18
    class BGSListForm* pCrimeGroup;                  // 20
    class BGSOutfit* pJailOutfit;                    // 28
    FACTION_CRIME_DATA_VALUES Crimevalues;           // 30
    uint8_t unknown044[0x4];
};

// src: PDB 1.10.155 (base TESForm, member CrimeData at 0x60, SetPCAnEnemy with its parameters; the size, 0x100)
class TESFaction : public TESForm
{
public:
    void SetPCAnEnemy(bool abVal, bool abClearCrime);

    uint8_t GetBlockBashData[0x40];
    FACTION_CRIME_DATA CrimeData; // 60
    uint8_t unknown0a8[0x58];
};

// src: PDB 1.10.155 (class, members; the size, 0x40; GetHour and GetDay have no name in the shared map, so they keep
// their FUN_ placeholder form as members, the PDB names in their comments)
class Calendar
{
public:
    unsigned int GetPackedDate() const;
    float GetHour() const; // Calendar::GetHour (src: PDB 1.10.155)
    char GetDay() const;  // Calendar::GetDay (src: PDB 1.10.155)

    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (class, GetFormValue with its parameters)
class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);
};

// src: PDB 1.10.155 (class, virtual slots 0 to 14 in order, GetValue; the size, 0x10)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void unknownVirtual008();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual int GetValue() const;

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, members pObject at 0x0 and spInstanceData at 0x8; the size, 0x10)
class BGSObjectInstance
{
public:
    TESForm* pObject; // 00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData; // 08
};

// src: PDB 1.10.155 (class Crime, members, the constructor with its parameters, GetCrimeTarget, GetCriminal and
// AddtoActorKnowList; the size, 0x88)
class Crime
{
public:
    Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BGSObjectInstance* apObject, int ainumb, TESForm* apownership);
    void AddtoActorKnowList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCrimeTarget() const { return hCrimetarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCriminal() const { return hCriminal; }

    unsigned int iRefCount;             // 00
    PackageNS::CRIME_TYPE ecrime;       // 04
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCrimetarget; // 08
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCriminal;             // 0c
    bool breported;                     // 10
    uint8_t unknown011[0x7];
    TESBoundObject* pObjectStolen;      // 18
    unsigned int iNumberstolen;         // 20
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> pActorsknowofCrime; // 28
    TESForm* pOwnership;                // 40
    unsigned int iCrimeNumber;          // 48
    bool bguardrespond;                 // 4c
    uint8_t unknown04d[0x3];
    unsigned int iCrimeStamp;           // 50
    AITimeStamp fCrimeTimeStamp;        // 54
    unsigned int iCrimeGoldAdded;       // 58
    uint8_t unknown05c[0x4];
    TESFaction* pCrimeFaction;          // 60
    bool bCanNotRemove;                 // 68
    uint8_t unknown069[0x1];
    unsigned short iNumberComments;     // 6a
    unsigned int iValue;                // 6c
    float fWeight;                      // 70
    bool bProcessed;                    // 74
    uint8_t unknown075[0x3];
    unsigned int iCrimeDay;             // 78
    BSReadWriteLock Lock;               // 7c
    uint8_t unknown084[0x4];
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit, QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (base BSTSingletonImplicit<ActorValue>, member pSNEAK at 0x228; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0x228];
    ActorValueInfo* pSNEAK; // 228
    uint8_t unknown230[0x478 - 0x230];
};

// the null handle (src: PDB 1.10.155: BSUntypedPointerHandle<21,5>::hNull), read through its placeholder because the checker binds only placeholders
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (class template BSAutoLockReadLockPolicy, the read lock policy over BSReadWriteLock)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template over BSTArray with the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct PositionPlayerEvent;

namespace
{
    // src: PDB 1.10.155 (class, members arActorArray, spCriminal at 0x8 and spTarget at 0x10, the size, 0x18)
    class FindActorsToRespondToCrimeinHighListVisitor
    {
    public:
        BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >& arActorArray;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spCriminal;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spTarget;
    };
}

// src: PDB 1.10.155 (base BSTEventSink at 0, the member template ForHighProcessArray, member HighActorHandleArray at 0x40, the size, 0x218)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class TVisitor>
    void ForHighProcessArray(TVisitor& aVisitor) const;
    void AddtoGlobalCrimeList(Crime* apCrime);

    uint8_t unknown008[0x38];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 40
    uint8_t DeleteMaterialSwapArray[0x1c0];
};

// src: PDB 1.10.155 (bases TESObjectREFR at 0, MagicTarget at 0x110 and ActorState at 0x128, m_uFlags at 0x2d0, pCurrentProcess at 0x300, uiFlags at 0x43c, GetHeight, GetActorRotation, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
    ActorMover* GetCurrentActorMover() const;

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

    bool GetFlag(BOOL_FLAGS aeVal) const { return (uiFlags >> aeVal) & 1; }
    void SetFlag(BOOL_FLAGS aeVal, bool abSet)
    {
        if (abSet)
            uiFlags |= 1u << aeVal;
        else
            uiFlags &= ~(1u << aeVal);
    }
    int RequestDetectionLevel(Actor* apActor, DETECTION_PRIORITY aePriority);
    void ForceDetect(Actor* apTarget, bool abForceLOS, float afTime);
    bool GetIgnoreCrime(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, unsigned int aiCrimeGold);
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE eSubType);
    void AddFactionMinorCrime(int aiNum);
    TESFaction* GetCrimeTrackingFaction() const;
    void InitiateAlarm(Crime* apCrime, int aiProcedureIndex, bool abSendAlarm, Actor* apActor);
    void AddCrimeTrackingFactionCrimeGold(Crime* apCrime);
    void ClearCachedFactionFightReaction(bool abClearOtherActors);
    bool HasFactionThatCaresAboutCrime(TESFaction* apFaction);
    bool IsSneaking() const;
    void PickpocketAlarm(TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb);

protected:
    virtual void UpdateActor3DPosition();

public:
    float GetHeight() const;

    uint8_t unknown138[0x198];
    NiTFlags<unsigned int, Actor> m_uFlags;  // 2d0
    uint8_t unknown2d4[0x2c];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x90];
    int iThiefCrimeStamp; // 398
    uint8_t unknown39c[0xa0];
    unsigned int uiFlags;  // 43c
    uint8_t unknown440[0x50];
};


// src: PDB 1.10.155 (base Actor, the flag bitfields at 0xdfc to 0xdff; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();

    uint8_t unknown490[0xdfc - 0x490];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    uint8_t unknowne00[0xe10 - 0xe00];
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// pPlayer (src: PDB 1.10.155), a global the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

// .rdata floats (src: PC_PDB_2019 0x140d83530)
extern const float real_bf800000;
extern const float real_42c80000;

// the Calendar and ProcessLists singletons, read through their placeholders (src: PDB 1.10.155)
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    uint32_t bits = arHandle.iBits;
    if (bits)
    {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        arSmartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || (static_cast<uint32_t>(arSmartPointer->m_uiRefCount) >> 11) != index)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

// src: PC_PDB_2019 0x140dda220
template <>
void ProcessLists::ForHighProcessArray<FindActorsToRespondToCrimeinHighListVisitor>(FindActorsToRespondToCrimeinHighListVisitor& aVisitor) const
{
    for (unsigned int uiIndex = 0; uiIndex < HighActorHandleArray.QSize(); ++uiIndex)
    {
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& rHandle = HighActorHandleArray[uiIndex];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(rHandle, spActor);
        Actor* pActor = spActor;
        if (pActor)
        {

            if (pActor->GetFlag(Actor::BOOL_IS_A_MOUNT))
            {
                bool bHasActorInteractionExtra = false;
                {
                    ExtraDataList* pExtraList = pActor->spExtraList.GetPtr();
                    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(pExtraList->ExtraRWLock);
                    bHasActorInteractionExtra = pExtraList->ExtraData.HasExtra(EXTRA_ACTOR_INTERACTION);
                }
                if (bHasActorInteractionExtra) continue;
            }

            if (pActor->nLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS) continue;
            if (pActor->m_uFlags.GetBit(0x80000000)) continue;
            if (pActor == aVisitor.spCriminal) continue;
            if (pActor->IsDead(false)) continue;
            if ((static_cast<unsigned char>(pActor->iFormFlags >> 11) & 1)) continue;

            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandingActor;
            if (pActor->pCurrentProcess)
                hCommandingActor = pActor->pCurrentProcess->GetCommandingActor();
            else
                hCommandingActor = BSUntypedPointerHandle_21_5_hNull;
            if (hCommandingActor.iBits != BSUntypedPointerHandle_21_5_hNull.iBits) continue;

            if (pActor->m_uFlags.GetBit(0x4000000)) continue;
            pActor->RequestDetectionLevel(aVisitor.spCriminal, DETECTION_PRIORITY_CRITICAL);
            Actor* pTargetActor = aVisitor.spTarget->cFormType == static_cast<ENUM_FORM_ID>(0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(aVisitor.spTarget)) : 0;  // ACHR_ID (src: PDB 1.10.155, enumeration ENUM_FORM_ID)
            if (pTargetActor) pActor->RequestDetectionLevel(pTargetActor, DETECTION_PRIORITY_CRITICAL);
            aVisitor.arActorArray.Add(rHandle);
        }
    }
}

// src: PC_PDB_2019 0x140d83530 (function name, parameters and locals)
void Actor::PickpocketAlarm(TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb)
{
    if (this == TESObjectREFR_pPlayerRefr && !pPlayer_2->bCrimeReporting)
        return;

    Actor* pRefActor = apRef->cFormType == ACHR_ID ? static_cast<Actor*>(apRef) : 0; // ACHR_ID (src: PDB 1.10.155, enumeration ENUM_FORM_ID)
    if (pRefActor)
    {
        if (pRefActor->pCurrentProcess)
        {
            TESPackage* pPackage = pRefActor->pCurrentProcess->GetPackageThatIsRunning();
            if (pPackage && pPackage->PackData.cPackType == PTYPE_PICKPOCKET_WARNING)
                return;
        }
        pRefActor->ForceDetect(this, false, real_bf800000);
    }

    unsigned int uiCrimeGold = 1;
    if (apObj)
    {
        if (apObj->spInstanceData)
            uiCrimeGold = static_cast<unsigned int>(apObj->spInstanceData->GetValue() * ainumb);
        else
            uiCrimeGold = static_cast<unsigned int>(TESValueForm::GetFormValue(apObj->pObject, 0) * ainumb);
        if (uiCrimeGold < 1)
            uiCrimeGold = 1;
    }

    if (pRefActor)
    {
        if (pRefActor->GetIgnoreCrime(PackageNS::CRIME_TYPE_PICKPOCKET, this, apRef, uiCrimeGold) || pRefActor->GetFlag(BOOL_TRESPASSING))
        {
            pRefActor->SayCrimeDialogue(PackageNS::CRIME_TYPE_PICKPOCKET, this, apRef, DST_COMBAT_PICKPOCKET_NC);
            if (pRefActor->pCurrentProcess)
                pRefActor->pCurrentProcess->SetPickpocketed(true);
            return;
        }
    }

    if (this != pPlayer_2)
    {
        if (GetClampedActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK) == real_42c80000 && IsSneaking())
            return;
    }

    Crime* pCrime = new Crime(PackageNS::CRIME_TYPE_PICKPOCKET,
                              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef),
                              BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(this), apObj, ainumb, 0);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcrimeRef(pCrime->GetCrimeTarget());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcriminal(pCrime->GetCriminal());

    ForceDetect(pRefActor, false, real_bf800000);

    if (pRefActor)
    {
        pRefActor->spExtraList->AddToPlayerCrimeList(pCrime, BSTSingletonSDMBase_pinstanceS_Calendar->GetHour());
        pRefActor->AddFactionMinorCrime(PackageNS::CRIME_TYPE_PICKPOCKET);
    }

    pCrime->AddtoActorKnowList(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(this));
    BSTSingletonSDMBase_pinstanceS_ProcessLists->AddtoGlobalCrimeList(pCrime);

    TESFaction* pCrimeFaction = 0;
    if (pRefActor)
        pRefActor->GetCrimeTrackingFaction();
    pCrime->pCrimeFaction = pCrimeFaction;

    if (m_uFlags.GetBit(0x8000))
    {
        if (iThiefCrimeStamp > 0)
        {
            int iStamp = iThiefCrimeStamp & 0x1ff; // Q14: masked theft stamp, kept for the bytes (the PDB lists no such local)
            if (iStamp != BSTSingletonSDMBase_pinstanceS_Calendar->GetDay())
                m_uFlags.SetBit(false, 0x8000);
        }
    }
    else
    {
        m_uFlags.SetBit(true, 0x8000);
        iThiefCrimeStamp = BSTSingletonSDMBase_pinstanceS_Calendar->GetPackedDate();
    }

    if (pRefActor)
    {
        pRefActor->SayCrimeDialogue(PackageNS::CRIME_TYPE_PICKPOCKET, this, apRef, DST_COMBAT_PICKPOCKET);
        pRefActor->InitiateAlarm(pCrime, 0, true, 0);
    }

    bool bGatherActors;
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(pCrime->GetCriminal());
        if (spactor && (((static_cast<unsigned char>(spactor->iFormFlags >> 11) & 1) != 0 || (static_cast<unsigned char>(spactor->iFormFlags >> 5) & 1) != 0) || spactor->IsDead(true)))
            bGatherActors = false;
        else
            bGatherActors = true;
    }

    if (bGatherActors)
    {
        BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > actorarray;
        FindActorsToRespondToCrimeinHighListVisitor CrimeVisitor = { actorarray, pCrime->GetCriminal(), pCrime->GetCrimeTarget() };
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForHighProcessArray(CrimeVisitor);

        TESFaction* pWitnessFaction = 0;
        bool bAssignedFaction = false;
        for (unsigned int uiIndex = 0; uiIndex < actorarray.QSize(); ++uiIndex)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(actorarray[uiIndex]);
            if (spactor)
            {
                TESFaction* pFaction = spactor->GetCrimeTrackingFaction();
                if (!pWitnessFaction && pFaction && pCrimeFaction != pFaction && pFaction->CrimeData.Crimevalues.iPickpocketCrimeGold > 0 && spactor->HasFactionThatCaresAboutCrime(pCrimeFaction) && spactor->RequestDetectionLevel(pPlayer_2, DETECTION_PRIORITY_NORMAL) > 0)
                {
                    if (spactor->m_uFlags.GetBit(0x40000000))
                    {
                        pCrimeFaction = spactor->GetCrimeTrackingFaction();
                        pCrime->pCrimeFaction = pCrimeFaction;
                        bAssignedFaction = true;
                    }
                    else
                    {
                        pWitnessFaction = spactor->GetCrimeTrackingFaction();
                    }
                }
                pCrime->AddtoActorKnowList(actorarray[uiIndex]);
                spactor->pCurrentProcess->SetCrimeReaction(pCrime);
            }
        }
        if (pWitnessFaction && !bAssignedFaction)
        {
            pCrimeFaction = pWitnessFaction;
            pCrime->pCrimeFaction = pWitnessFaction;
        }
    }

    if (pCrime->pCrimeFaction)
        pCurrentProcess->CallforHelp(this, pCrime);

    if (pRefActor)
    {
        pRefActor->AddCrimeTrackingFactionCrimeGold(pCrime);
        if (!pRefActor->m_uFlags.GetBit(0x40000000))
        {
            if (!pRefActor->GetFlag(BOOL_ANGRY_WITH_PLAYER))
                pPlayer_2->ClearCachedFactionFightReaction(true);
            pRefActor->SetFlag(BOOL_ANGRY_WITH_PLAYER, true);
        }
        if (!pCrime->bguardrespond)
            pCurrentProcess->EnterCombat(pRefActor, this, 0);
        if (pCrimeFaction)
            pCrimeFaction->SetPCAnEnemy(true, true);
    }

    pCrime->bProcessed = true;
}
