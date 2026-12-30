// Functions of shared/ai/BGSProcedureFlightGrab in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/IPackageData.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/TESObjectCELL.h"

// @f4 0x1406d8ba0  shared/ai/BGSProcedureFlightGrab.cpp:84
namespace ns_BGSProcedureFlightGrab_UpdateExecState {
class Actor;
class TESPackage;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v004(); virtual void v005(); virtual void InitializeData(); virtual void ClearData();
  virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
  virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
  virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
  virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
  virtual void IsWater(); virtual void v049(); virtual void v050(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
  virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
  virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
  virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v075(); virtual void v076(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
  virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v111();
  virtual void v112(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
  virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v138(); virtual void v139(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
  virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
  virtual void v160(); virtual void v161(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList();
  virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable();
  virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
  virtual bool IsDead(bool abNotEssential) const;
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  bool IsDisabled() const { return (formFlags >> 11) & 1; }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) && (aHandle.iBits & 0x3e00000) == (rEntry.iHandleEntryBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->uiRefCount >> 11) == iIndex;
    return bValid;
  }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class Actor {
public:
  char actorData[0x130];
  unsigned int uiActorFlags;
  unsigned int QLifeState() const { return (uiActorFlags >> 14) & 7; }
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class TargetData : public IAITarget, public IPackageData {};

class BGSProcedureFlightGrabExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
};

struct BGSProcessParams {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureFlightGrabExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
  void SetNodeFailed();
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

class BGSProcedureFlightGrab : public BGSProcedureBase {
protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d8ba0
void BGSProcedureFlightGrab::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureFlightGrabExecState *pState = arContext.state;
  if (!RefrHandles::IsValid(pState->hTarget)) {
    TargetData *pTarget = static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam_2(0, arContext.Data()));
    if (pTarget) {
      TargetContext targContext(*arContext.package->actor, arContext.package->package);
      pState->hTarget = pTarget->GetTarget(targContext);
      while (!RefrHandles::IsValid(pState->hTarget) && pTarget->HasNextTarget()) {
        pTarget->NextTarget();
        pState->hTarget = pTarget->GetTarget(targContext);
      }
    }
  }
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(pState->hTarget, sptarget);
  if (!sptarget || sptarget->IsDisabled() ||
      (sptarget->IsDead(false) && arContext.package->actor->QLifeState() != 6))
    arContext.SetNodeFailed();
}
}   // namespace ns_BGSProcedureFlightGrab_UpdateExecState

// @f4 0x1406d8d40  shared/ai/BGSProcedureFlightGrab.cpp:240
namespace ns_BGSProcedureFlightGrab_ProcessHigh {
class TESWorldSpace;
class BSPathingAvoidNodeArray;

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};



class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            RefCount::Acquire(arPointer.pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCount>& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            RefCount::Release(p);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* p = arPointer.pPtr;
        if (p)
            RefCount::Acquire(p);
        T* previous = pPtr;
        pPtr = p;
        if (previous)
            RefCount::Release(previous);
        return *this;
    }
    template <class Y>
    BSTSmartPointer& operator=(const BSTSmartPointer<Y, RefCount>& arPointer)
    {
        T* previous = pPtr;
        T* p = arPointer.pPtr;
        if (p)
            RefCount::Acquire(p);
        pPtr = p;
        if (previous)
            RefCount::Release(previous);
        return *this;
    }
    void reset()
    {
        T* p = pPtr;
        if (p) {
            pPtr = 0;
            RefCount::Release(p);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle) { this->iHandle = arHandle.iHandle; return *this; }
};

class TESObjectREFR;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetClassType() const;
};

uint32_t PathingRequestFlyAction_GetClassType();

class PathingRequestFlyAction : public BSPathingRequest
{
public:
    PathingRequestFlyAction();

    uint8_t pad10[0x130];
    BSPointerHandle<TESObjectREFR> hActor;                // +0x140
    uint8_t pad144[0x1c];
    uint32_t eFlyActionType;        // +0x160
    BSPointerHandle<TESObjectREFR> hTarget;               // +0x164
    uint8_t pad168[0x28];
    bool bFlag190;                  // +0x190
    uint8_t pad191[7];
};

class IMovementQueryPathingState
{
public:
    virtual void v00();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual void GetCurrentPath();
    virtual int IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual int IsRequestValid(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

extern uint8_t IMovementQueryPathingState_TypeString;
extern const float real_bf800000;

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void v02();
    virtual IMovementQueryPathingState* QueryInterface(const void* apType);
};


extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

enum FLY_STATE
{
    FLY_STATE_NONE = 0,
};

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v032();
    virtual void v033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v04c();
    virtual void v04d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v070();
    virtual void v071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v08b();
    virtual void* GetCombatGroup();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v0a1();
    virtual void v0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void v0f2();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void StopFlying();
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return parentCell; }

    uint8_t pad08[0x18];
    BSHandleRefObject handleRefObject;      // +0x20
    uint8_t pad30[0x88];
    TESObjectCELL* parentCell;              // +0xb8
    uint8_t padc0[0x10];
    NiPoint3 location;                      // +0xd0
    uint8_t paddc[0x34];

    void DecRefCount() { handleRefObject.DecRefCount(); }
};


class Actor : public TESObjectREFR
{
public:
    bool Actor_DoesFly() const;
    bool DoesFly() const { return Actor_DoesFly(); }
    void StartFlight(FLY_STATE aeState);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arRequest);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);

    uint32_t GetFlyState() const { return (uiFlags >> 14) & 7; }

    uint8_t pad110[0x20];
    uint32_t uiFlags;                       // +0x130
    uint8_t pad134[0x1cc];
    AIProcess* currentProcess;              // +0x300
};

class TESQuest;
class BGSProcessParams
{
public:
    Actor* pActor;
    TESQuest* pQuest;
    void* pPackageData;                     // +0x10
};

class FlightGrabExecState : public IProcedureTreeExecState
{
public:
    BSPointerHandle<TESObjectREFR> hTarget;                 // +0x08
    BSTSmartPointer<BSPathingRequest> spRequest;            // +0x10
    bool bStartFlight;                                      // +0x18
    bool bGrabbing;                                         // +0x19
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class ProcedureParam
{
public:
    bool GetFlag() const { return (uiFlags >> 1) & 1; }

    void* unk00;
    uint8_t uiFlags;
};

void* PackageDataArray_GetAt_1406c09e0(void* apArray, uint32_t auiIndex, void* apPackageData);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();

    class ParameterArray
    {
    public:
        ProcedureParam* BGSProcedureBase_ParameterArray_GetParam_2(uint32_t auiIndex, void* apPackageData) const;
        ProcedureParam* GetParam(uint32_t auiIndex, void* apPackageData) const { return BGSProcedureBase_ParameterArray_GetParam_2(auiIndex, apPackageData); }

        void* data[6];
    };

    ParameterArray parameters;              // +0x08
};

class BGSProcedureFlightGrab : public BGSProcedureBase
{
protected:
    void UpdateExecState(BGSProcessContext& arContext) const;
    void ProcessHigh(BGSProcessContext& arContext) const;
};

static __forceinline bool NeedsNewRequest(Actor* apActor, FlightGrabExecState& arState)
{
    bool bneeded = true;
    if (arState.spRequest && arState.spRequest->GetClassType() == PathingRequestFlyAction_GetClassType()) {
        BSTSmartPointer<MovementControllerNPC> spcontroller(apActor->QMovementControllerNPC());
        if (spcontroller) {
            IMovementQueryPathingState* pquery = spcontroller->QueryInterface(&IMovementQueryPathingState_TypeString);
            if (pquery) {
                BSTSmartPointer<BSPathingRequest> spcurrent;
                pquery->GetCurrentRequest(spcurrent);
                if (spcurrent && arState.spRequest == spcurrent) {
                    if (pquery->IsRequestComplete(spcurrent) == 1 && apActor->GetFlyState() == 6) {
                        bneeded = false;
                        arState.bGrabbing = true;
                    } else {
                        bneeded = pquery->IsRequestValid(spcurrent) == 1;
                    }
                }
            }
        }
    }
    return bneeded;
}

// src: PC_PDB_2019 0x1406d8d40
void BGSProcedureFlightGrab::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* actor = arContext.rParams.pActor;
    FlightGrabExecState& state = static_cast<FlightGrabExecState&>(arContext.rExecState);
    if (!actor->currentProcess)
        return;
    UpdateExecState(arContext);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(state.hTarget, sptarget);
    if (sptarget) {
        if (actor->DoesFly()) {

    if (state.bStartFlight && actor->GetCombatGroup()) {
        state.bStartFlight = false;
        actor->StartFlight((FLY_STATE)2);
        state.spRequest.reset();
    }
    if (state.bGrabbing) {
        if (actor->GetFlyState() != 6) {
            arContext.SetNodeSucceeded();
            state.bGrabbing = false;
            state.spRequest.reset();
        }
    } else {
        uint32_t flyState = actor->GetFlyState();
        if (flyState == 0 || flyState == 5) {
            actor->StopFlying();
        } else if (NeedsNewRequest(actor, state)) {
            MemoryContextScope context(0x4a);
            BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
            BSTSmartPointer<PathingRequestFlyAction> sprequest(new PathingRequestFlyAction());
            actor->BuildRequest(sprequest, actor->location, actor->GetParentCell(), actor->GetWorldspace(), real_bf800000, 0, false);
            sprequest->hActor = actor->GetHandle();
            sprequest->eFlyActionType = 0x3b;
            sprequest->hTarget = sptarget->GetHandle();

            ProcedureParam* param = parameters.GetParam(1, arContext.rParams.pPackageData);

            sprequest->bFlag190 = param ? param->GetFlag() : false;
            if (actor->SetPathfindingGoal(sprequest))
                state.spRequest = sprequest;
        }
    }
        }
    }

}
}   // namespace ns_BGSProcedureFlightGrab_ProcessHigh

// @f4 0x1406d91a0  shared/ai/BGSProcedureFlightGrab.cpp:392
namespace ns_BGSProcedureFlightGrab_ProcessLow {
class TESWorldSpace;
class BSPathingAvoidNodeArray;
struct BSTSmartPointerIntrusiveRefCount;

class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    void IncRef() { _InterlockedIncrement(&iRefCount); }

    long iRefCount;   // 08
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            apPtr->DeleteThis(1);
    }
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew)
            pNew->IncRef();
        pPtr = pNew;
        if (pOld)
            Release(pOld);
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};



// Q14: the invalid handle value has no name in the symbol map
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle;

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return parentCell; }
    const NiPoint3& GetLocation() const { return location; }

    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    TESObjectCELL* parentCell;   // b8
    NiPoint3 angle;              // c0
    unsigned int unkCC;
    NiPoint3 location;           // d0
    unsigned int uiUnkDC;        // dc
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual int GetType() const;

    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 Start_Location_pNavMesh;
    unsigned __int64 Start_Location_pNavMeshes;
    unsigned __int64 Start_Location_spCell_pPtr;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 Goal_Location_pNavMesh;
    unsigned __int64 Goal_Location_pNavMeshes;
    unsigned __int64 Goal_Location_spCell_pPtr;
    unsigned short Goal_Location_usTriangle;
    unsigned char Goal_Location_uiFlags;
    unsigned char bFlag0 : 1;    // 83
    unsigned char bFlag1 : 1;
    unsigned int uiUnk84;

    void SetFlightFlags() { bFlag0 = false; bFlag1 = true; }        // 84
};

class PathingRequestFly : public BSPathingRequest {
public:
    PathingRequestFly();

    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 Restrictions_spAvoidNodeArray_m_pObject;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 ActorAttributes_spLockData_pPtr;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 spDefaultParameters_pPtr;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 OptionalStartArray_pBuffer;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    ObjectRefHandle hActor;      // 140
    unsigned int unk144;
    unsigned __int64 pIdle;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
};

// PathingRequestFly::GetClassType
int PathingRequestFly_GetClassType();

// Q14: the interface id has no name in the symbol map
struct BSPathingInterfaceID;
extern BSPathingInterfaceID IMovementQueryPathingState_TypeString;

class IMovementQueryPathingState {
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual void GetCurrentPath();
    virtual int GetRequestState(const BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual int GetRequestResult(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

class MovementControllerNPC : public BSIntrusiveRefCounted {
public:
    virtual void RegisterInterface();
    virtual void unk10();
    virtual IMovementQueryPathingState* QueryInterface(BSPathingInterfaceID* apID);
};

enum FLY_STATE {
    FLY_STATE_NONE = 0
};


class Actor : public TESObjectREFR {
public:
    // Actor::DoesFly
    bool DoesFly() const;
    bool SetFlyState(FLY_STATE aeState);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFlag);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arRequest);
    FLY_STATE GetFlyState() const { return (FLY_STATE)((uiActorStateFlags >> 14) & 7); }

    unsigned __int64 data_pObjectReference;
    unsigned __int64 unkE8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList_pPtr;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned int uiActorStateFlags;   // 130
    unsigned int unk134;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2A0;
    unsigned __int64 unk2A8;
    unsigned __int64 unk2B0;
    unsigned __int64 unk2B8;
    unsigned __int64 unk2C0;
    unsigned __int64 unk2C8;
    unsigned __int64 unk2D0;
    unsigned __int64 unk2D8;
    unsigned __int64 unk2E0;
    unsigned __int64 unk2E8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    AIProcess* currentProcess;        // 300
};


// BGSAIOperationsMeter::pinstanceS
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

struct BSAutoMemoryContext {
    BSAutoMemoryContext(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~BSAutoMemoryContext() { etMemContextS = uiOldContext; }
    unsigned int uiOldContext;
};

// Q14: the default flight pathing radius
extern const float real_7f7fffff;

class TESQuest;
struct BGSProcessParams {
    Actor* pActor;       // 00
    TESQuest* pPackage;      // 08
};

class BGSProcedureFlightGrabExecState : public IProcedureTreeExecState {
public:
    ObjectRefHandle hTarget;                        // 08
    BSTSmartPointer<PathingRequestFly> spRequest;   // 10
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

class BGSProcedureFlightGrab {
protected:
    void UpdateExecState(BGSProcessContext& arContext) const;
    void ProcessLow(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406d91a0
void BGSProcedureFlightGrab::ProcessLow(BGSProcessContext& arContext) const
{
    BGSProcedureFlightGrabExecState& rExec = static_cast<BGSProcedureFlightGrabExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    if (pActor->currentProcess) {
        UpdateExecState(arContext);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hTarget, sptarget);
        if (sptarget) {
        if (pActor->DoesFly()) {
            FLY_STATE eFlyState = pActor->GetFlyState();
            if (eFlyState == 0 || eFlyState == 5)
                pActor->SetFlyState((FLY_STATE)2);
            bool bNewRequest = true;
            if (rExec.spRequest && rExec.spRequest->GetType() == PathingRequestFly_GetClassType()) {
                BSTSmartPointer<MovementControllerNPC> spController;
                spController = pActor->QMovementControllerNPC();
                TESObjectREFR* pTargetRef = sptarget;
                if (spController) {
                    IMovementQueryPathingState* pAgent = spController->QueryInterface(&IMovementQueryPathingState_TypeString);
                    if (pAgent) {
                        BSTSmartPointer<BSPathingRequest> sprequest;
                        pAgent->GetCurrentRequest(sprequest);
                        if (sprequest && rExec.spRequest == sprequest) {
                            if (pAgent->GetRequestState(sprequest) == 1) {
                                bNewRequest = false;
                                Actor* pTarget = pTargetRef->cFormType == 0x41 ? static_cast<Actor*>(pTargetRef) : 0;
                                if (pTarget)
                                    pTarget->Kill(0, 0.0f, true, false);
                                arContext.SetNodeSucceeded();
                            } else {
                                bNewRequest = pAgent->GetRequestResult(sprequest) == 1;
                            }
                        }
                    }
                }
            }
            if (bNewRequest) {
                BSAutoMemoryContext memContext(0x4a);
                BSTSmartPointer<PathingRequestFly> sprequest(new PathingRequestFly);
                sprequest->hActor = pActor->GetHandle();
                rExec.spRequest = sprequest;
                BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
                pActor->BuildRequest(rExec.spRequest, sptarget->location, sptarget->GetParentCell(), sptarget->GetWorldspace(), real_7f7fffff, 0, false);
                rExec.spRequest->SetFlightFlags();
                pActor->SetPathfindingGoal(rExec.spRequest);
            }
        }
        }
    }
}
}   // namespace ns_BGSProcedureFlightGrab_ProcessLow

// @f4 0x1406da1b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureFlightGrab : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFlightGrab();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Create()
{
    return new BGSProcedureFlightGrab();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Create
