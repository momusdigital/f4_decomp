#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "shared/BSPathingRequest.h"
#include "shared/BGSObjectInstanceT.h"
#include "types/ActiveEffectList.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TA, IA, ...) are ours; bytes no
// member names are gaps named by their offset)
enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class Actor;
struct ActorCPMEvent;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSOutfit;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundTagComponent;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
struct BSMovementDataChangedEvent;
class BSReadWriteLock;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
enum CHUNK_ID;
class CombatGroup;
class DialogueResponse;
enum ENUM_FORM_ID;
class Explosion;
class ExtraDataList;
struct FORM;
struct FORM_GROUP;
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
namespace BGSMod { namespace Template
{
    class Items;
}}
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
template <class TA, class TB> class BSPointerHandle;
template <class TA, class TB> class BSPointerHandleManagerInterface;
template <class TA> class BSPointerHandleSmartPointer;
template <class TA> class BSScrapArray;
template <int IA> class BSStaticStringT;
template <class TA, class TB> struct BSTDefaultScatterTable;
template <class TA> class BSTEventSource;
template <class TA, class TB, template <class, class> class TC> class BSTHashMap;
template <class TA, int IB> class BSTSmallArray;
template <class TA, template <class> class TB> class BSTSmartPointer;
template <class TA> struct BSTSmartPointerIntrusiveRefCount;
template <int IA, int IB> class BSUntypedPointerHandle;
template <class TA> class SettingT;


// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x20, gaps named by their offset)
class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
    void InitItem();

    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable>* pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID* pAllFormsByEditorID;
    static unsigned int iTotalFormCount;
    static const unsigned int uiTypeID;
    static void* pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;

    unsigned char unknown008[0x18];
};

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x110, gaps named by their offset)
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

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    unsigned char unknown0b8[0x58];
};

// src: PDB 1.10.155 (bases, the destructor, the constructors, virtual slots 198 to 306 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x490, gaps named by their offset)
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

    void SetRotation(const NiPoint3& arRot);
};


// src: PDB 1.10.155 (class and base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class and base; the size, 0x308)
class TESNPC : public TESBoundObject
{
public:
    uint8_t unknown068[0x2a0];
};

// src: PDB 1.10.155 (class and base; the member; the size, 0x478)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class, base and the member pHEALTH; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0xd8];
    ActorValueInfo* pHEALTH;
    uint8_t unknown0e0[0x398];
};

// src: PDB 1.10.155 (class PlayerCharacter and base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// src: PDB 1.10.155 (the member at offset 0; the size, 0x8)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class; the size, 0x120, gap named by its offset)
class NiAVObject
{
public:
    uint8_t unknown000[0x120];
};

class NiNode;

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (class, members, the size, 0x18)
template <class T, class TAllocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (class template and base; the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (class, base, the member at offset 0x120; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PDB 1.10.155 (class and base; the size, 0x170)
class SceneGraph : public NiNode
{
public:
    uint8_t unknown140[0x30];
};

// src: PDB 1.10.155 (class, the virtual functions of the primary vtable; the size, 0x1b0)
class PlayerCamera
{
public:
    virtual ~PlayerCamera();
    virtual void SetCameraRoot(NiNode* apCameraRoot);
    virtual void SetEnabled(bool abEnabled);

    uint8_t unknown008[0x1a8];
};

// src: PDB 1.10.155 (enumeration, the enumerator used here)
enum MEM_CONTEXT
{
    MC_GAME_PLAYER = 0x66
};

// The thread-local current memory context (src: PDB 1.10.155, its name etMemContextS).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 0x1400078e0 (the constructor, with its parameters); src: PDB 1.10.155 (class and member)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char* apFile = 0, int aiLine = 0)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;
// a .data global with no name in the shared map: the world root (spWorldRoot, src: PDB 1.10.155)
extern NiPointer<SceneGraph> Main_spWorldRoot;
// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// NiPoint3::ZERO (src: PDB 1.10.155): a static member the shared map does not name, read through its address.
extern const NiPoint3 NiPoint3_ZERO;

namespace {

// src: PC_PDB_2019 0x140d3e7d0
void Main_InitPlayerCharacter()
{
    AutoMemContext memContext(MC_GAME_PLAYER);

    // Q14: the cast form, kept for the bytes (the PDB lists no such local)
    TESNPC* pNPC = dynamic_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
    pPlayer_2->SetObjectReference(pNPC);

    pPlayer_2->SetPosition(NiPoint3(2048.0f, 2048.0f, 0.0f), true);
    pPlayer_2->SetRotation(NiPoint3_ZERO);
    pPlayer_2->InitItem();

    // Q14: the player pointer, kept for the bytes (the PDB lists no such local)
    PlayerCharacter* pItemContainer = pPlayer_2.m_pObject;
    // Q14: the actor-value singleton reference, kept for the bytes (the PDB lists no such local)
    ActorValue& actorValue = ActorValue::QInstance();
    pItemContainer->GetActorValue(*actorValue.pHEALTH);

    // Q14: the camera pointer, kept for the bytes (the PDB lists no such local)
    PlayerCamera* pCamera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    // Q14: the camera root node, kept for the bytes (the PDB lists no such local)
    NiNode* pCameraRoot = 0;
    if (Main_spWorldRoot->m_kChildren.m_usSize > 0)
        pCameraRoot = static_cast<NiNode*>(Main_spWorldRoot->m_kChildren.m_pBase[0].m_pObject);
    pCamera->SetCameraRoot(pCameraRoot);
}

}
