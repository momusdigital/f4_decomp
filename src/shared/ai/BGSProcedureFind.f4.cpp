// Functions of shared/ai/BGSProcedureFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/TESContainer.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/TESFaction.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSCameraShot.h"

// @f4 0x1406d1c60  shared/ai/BGSProcedureFind.cpp:278
namespace ns_BGSProcedureFind_Process {
class Actor;
class TESWorldSpace;
class TESBoundObject;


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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Manager> class BSPointerHandleManagerInterface;
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  NiPointer<T> get() const {
    NiPointer<T> spPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spPointer);
    return spPointer;
  }
};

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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.spPointer.m_pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


class BGSInventoryItem {
public:
  static BGSInventoryItem &GetScratchItem();
  bool IsEquipped(unsigned int auiStackID) const;
  TESBoundObject *pObject;
  void *spStackData;
};

struct BGSInventoryItemIterator {
  BGSInventoryItemIterator(BGSInventoryItem *apItem) : pItem(apItem) {}
  BGSInventoryItem &operator*() const { return *pItem; }
  BGSInventoryItemIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &aRhs) const { return pItem != aRhs.pItem; }
  BGSInventoryItem *pItem;
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  BGSInventoryItem *pData;
  size_t uiCapacity;
  unsigned int uiSize;
  unsigned int pad6c;
  float fCachedWeight;
  unsigned int hOwner;
  BSReadWriteLock RWLock;
  __forceinline BGSInventoryItem *begin() { return uiSize == 0 ? 0 : pData; }
  __forceinline BGSInventoryItem *end() { return uiSize == 0 ? 0 : pData + uiSize; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
  Handle GetHandle();
  char pad30[0xf8 - 0x30];
  BGSInventoryList *pInventoryList;
};
typedef TESObjectREFR::Handle ObjectHandle;
class Actor : public TESObjectREFR {};
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self);

class TESObjectCELL : public TESForm {
public:
  bool EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  char fullName[0x20];
  unsigned short sCellFlags;
};
class TESWorldSpace {
public:
  void EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual const NiPoint3 &GetPosition() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetRadius() const;
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual bool IsValid() const;
};

enum PACK_TARG_TYPE {
  PACK_TARG_REF = 0,
  PACK_TARG_OBJECT = 1,
  PACK_TARG_OBJ_TYPE = 2,
  PACK_TARG_LINKED_REF = 3,
  PACK_TARG_REF_ALIAS = 4,
  PACK_TARG_INTERRUPT_DATA = 5,
  PACK_TARG_SELF = 6,
  PACK_TARG_KEYWORD = 7,
  PACK_TARG_UNKNOWN = 8
};
enum PACKAGE_OBJECT_TYPE {};

class AITargetContext {
public:
  AITargetContext(Actor *apActor, void *apPackage) : pActor(apActor), pPackage(apPackage) {}
  Actor *pActor;
  void *pPackage;
};

class PackageTarget {
public:
  PACK_TARG_TYPE GetTargType() const;
  PACKAGE_OBJECT_TYPE GetTargObjectType() const;
  ObjectHandle GetRef(AITargetContext &arContext) const;
};

class BGSPackageDataTargetSelector : public IPackageData {
public:
  void *pType;
  PackageTarget *pTarget;
};
class BGSPackageDataBool : public IPackageData {
public:
  bool bInitialized : 1;
  bool bValue : 1;
  bool GetValue() const { return bValue; }
};
class BGSNamedPackageData {
public:
  virtual ~BGSNamedPackageData();
};

class ObjectListItem {
public:
  ObjectListItem();
  virtual ~ObjectListItem();
  void *pPackageData;
  ObjectHandle hRef;
  TESBoundObject *pObject;
  int iAmount;
  unsigned int uiAcquireType;
  float fDistance;
};

class BGSPackageDataObjectList : public BGSNamedPackageData, public IPackageData {
public:
  void Clear();
  void SortedInsert(ObjectListItem &arItem);
  bool IsEmpty() const;
  void Randomize();
};

class ValidateAndAddToObjectListFunctor {
public:
  bool ValidateAndAddToObjectList(TESBoundObject *apObj, bool abWorn);
  bool operator()(BGSInventoryItem &arItem) {
    TESBoundObject *pObject = arItem.pObject;
    if (ValidateAndAddToObjectList(pObject, arItem.IsEquipped(0)) && bStopAtFirst)
      return false;
    return true;
  }
  Actor *pActor;
  TESObjectREFR *pContainerRef;
  PackageTarget *pTarget;
  BGSPackageDataObjectList *pList;
  bool bStopAtFirst;
};

struct ContainerObjectFunctor {
  BGSInventoryItem *pScratchItem;
  ValidateAndAddToObjectListFunctor *pFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_c4051fff(TESContainer *self, const ContainerObjectFunctor &arFunctor);

template <class Functor> static __forceinline void ForEachInventoryItem(TESObjectREFR *apRef, Functor &arFunctor) {
  BGSInventoryList *pInventoryList = apRef->pInventoryList;
  if (pInventoryList) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(pInventoryList->RWLock);
    for (BGSInventoryItemIterator it = pInventoryList->begin(), itEnd = pInventoryList->end(); it != itEnd; ++it) {
      if (!arFunctor(*it))
        break;
    }
  } else {
    TESContainer *pContainer = TESObjectREFR_HasContainer(apRef);
    if (pContainer) {
      ContainerObjectFunctor functor = {&BGSInventoryItem::GetScratchItem(), &arFunctor};
      TESContainer_ForEachContainerObject_lambda_c4051fff(pContainer, functor);
    }
  }
}

extern void BGSAIOperationsMeter_LogEnumRefs(BGSAIOperationsMeter *self);
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern unsigned int Main_iSceneIsComplex;
extern float appTimer_fDelta;

namespace BSRandom {
float Float(float aMin, float aMax);
}

class BGSProcedureFindExecState : public IProcedureTreeExecState {
public:
  IAIWorldLocation *pLocation;
  float fSearchTimer;
  bool bSearchNow;
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
    void *pPackage;
    BGSPackageDataList *pPackageDataList;
    char pad18[0x14];
    int iProcessLevel;
    char pad30[2];
    bool bFoundTarget;
  } *pData;
  IProcedureTreeExecState *pExecState;
  void SetNodeFailed();
  void SetNodeSucceeded();
  Actor *GetActor() const { return pData->pActor; }
};

struct FindFilterData {
  Actor *pActor;
  PackageTarget *pTarget;
  BGSPackageDataObjectList *pList;
  bool bSearchContainers;
  bool bOwnedOnly;
  IAIWorldLocation *pLocation;
};

extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(const void *self, unsigned int aiIndex, BGSPackageDataList &aPackageDataList);

class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    IPackageData *GetParam(unsigned int aiIndex, BGSPackageDataList &aPackageDataList) const {
      return BGSProcedureBase_ParameterArray_GetParam_2(this, aiIndex, aPackageDataList);
    }
  };
  virtual ~BGSProcedureBase();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void Setup(BGSProcessContext &arContext) const;
  ParameterArray Params;
};

class BGSProcedureFind : public BGSProcedureBase {
public:
  static bool EvaluateReferenceforFind(TESObjectREFR *apCandidateRef, __int64 aiFilterData);
  virtual void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d1c60
void BGSProcedureFind::Process(BGSProcessContext &arContext) const {
  BGSProcedureFindExecState *pExecState = static_cast<BGSProcedureFindExecState *>(arContext.pExecState);
  if (Main_iSceneIsComplex && !pExecState->bSearchNow)
    return;
  Actor *pActor = arContext.GetActor();
  if (!pExecState->pLocation || !pExecState->pLocation->IsValid())
    Setup(arContext);
  if (pExecState->pLocation && pExecState->pLocation->IsValid()) {
    BGSPackageDataTargetSelector *pTargetData =
        static_cast<BGSPackageDataTargetSelector *>(Params.GetParam(1, *arContext.pData->pPackageDataList));
    BGSPackageDataObjectList *pList =
        static_cast<BGSPackageDataObjectList *>(Params.GetParam(2, *arContext.pData->pPackageDataList));
    BGSPackageDataBool *pInventoryData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(3, *arContext.pData->pPackageDataList));
    bool bSearchInventory = pInventoryData ? pInventoryData->GetValue() : true;
    BGSPackageDataBool *pRandomizeData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(4, *arContext.pData->pPackageDataList));
    bool bRandomize = pRandomizeData ? pRandomizeData->GetValue() : false;
    bool bStartTimer = false;
    BGSPackageDataBool *pOwnedData =
        static_cast<BGSPackageDataBool *>(Params.GetParam(5, *arContext.pData->pPackageDataList));
    bool bOwnedOnly = pOwnedData ? pOwnedData->GetValue() : false;
    if (pExecState->fSearchTimer > 0.0f)
      pExecState->fSearchTimer -= appTimer_fDelta;
    if (pTargetData && pList) {
      pList->Clear();
      PackageTarget *pTarget = pTargetData->pTarget;
      PACK_TARG_TYPE eTargType = pTarget->GetTargType();
      switch (eTargType) {
      case PACK_TARG_REF:
      case PACK_TARG_LINKED_REF:
      case PACK_TARG_REF_ALIAS:
      case PACK_TARG_UNKNOWN: {
        AITargetContext targetContext(arContext.pData->pActor, arContext.pData->pPackage);
        NiPointer<TESObjectREFR> spref = pTarget->GetRef(targetContext).get();
        if (spref) {
          FindFilterData evalContext = {pActor, pTarget, pList, false, bOwnedOnly, pExecState->pLocation};
          EvaluateReferenceforFind(spref, reinterpret_cast<__int64>(&evalContext));
        }
        bSearchInventory = false;
        break;
      }
      case PACK_TARG_SELF: {
        ObjectListItem tempItem;
        tempItem.hRef = pActor->GetHandle();
        tempItem.pObject = 0;
        tempItem.uiAcquireType = 0;
        tempItem.fDistance = 0.0f;
        pList->SortedInsert(tempItem);
        break;
      }
      case PACK_TARG_OBJECT:
      case PACK_TARG_OBJ_TYPE:
      case PACK_TARG_KEYWORD: {
        bool bSearchContainers = true;
        if (eTargType == PACK_TARG_OBJ_TYPE && pTarget) {
          switch (pTarget->GetTargObjectType()) {
          case 0:
          case 2:
          case 3:
          case 6:
          case 7:
          case 8:
          case 9:
          case 11:
          case 12:
          case 13:
          case 14:
          case 15:
          case 16:
          case 17:
          case 19:
          case 20:
          case 29:
            break;
          default:
            bSearchContainers = false;
            break;
          }
        }
        FindFilterData evalContext = {pActor, pTarget, pList, bSearchContainers, bOwnedOnly, pExecState->pLocation};
        bStartTimer = arContext.pData->iProcessLevel <= 1;
        if (!pExecState->bSearchNow) {
          if (!bStartTimer || !(pExecState->fSearchTimer <= 0.0f) || !BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckPermissionForEnumRefs()) {
            bStartTimer = false;
            break;
          }
        }
        BGSAIOperationsMeter_LogEnumRefs(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter);
        IAIWorldLocation *pLocation = pExecState->pLocation;
        if (pLocation) {
          TESObjectCELL *pCell = pLocation->GetCell();
          const NiPoint3 &rCenter = pLocation->GetPosition();
          float fRadius = pLocation->GetRadius();
          if (pCell && pCell->IsInterior()) {
            pCell->EnumReferencesCloseToPoint(rCenter, fRadius, rCenter, fRadius, &EvaluateReferenceforFind,
                                              reinterpret_cast<__int64>(&evalContext));
          } else {
            TESWorldSpace *pWorldSpace = pLocation->GetWorldSpace();
            if (pWorldSpace)
              pWorldSpace->EnumReferencesCloseToPoint(rCenter, fRadius, rCenter, fRadius, &EvaluateReferenceforFind,
                                                      reinterpret_cast<__int64>(&evalContext));
          }
        } else {
          arContext.SetNodeFailed();
        }
        break;
      }
      }
      if (bSearchInventory) {
        ValidateAndAddToObjectListFunctor addFirstValidObjectToList = {pActor, pActor, pTarget, pList, true};
        ForEachInventoryItem(pActor, addFirstValidObjectToList);
      }
      if (!pList->IsEmpty()) {
        if (bRandomize)
          pList->Randomize();
        arContext.SetNodeSucceeded();
        if (pExecState->bSearchNow)
          arContext.pData->bFoundTarget = true;
      } else if (bStartTimer && pExecState->fSearchTimer <= 0.0f) {
        pExecState->fSearchTimer = BSRandom::Float(3.0f, 5.0f);
      }
    } else {
      arContext.SetNodeFailed();
    }
  }
  pExecState->bSearchNow = false;
}
}   // namespace ns_BGSProcedureFind_Process

// @f4 0x1406d2bb0  shared/ai/BGSProcedureFind.cpp:493
namespace ns_ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList {
// src: PC_PDB_2019 0x1406d2bb0

class Actor;
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot050();
    virtual void Slot051();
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
    virtual void Slot076();
    virtual void Slot077();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual void Slot140();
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
    virtual void Slot161();
    virtual void Slot162();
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
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool QueryActorState(bool abFlag) const;  // vtable offset 0x600, name unknown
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
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual bool IsInFaction(const TESFaction* apFaction) const;
    char pad08[0x12];
    uint8_t cFormType;
    char pad1b[0x5];
};

class TESBoundObject : public TESForm {};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

enum { ACHR_ID = 0x41 };

class TESObjectREFR : public TESForm
{
public:
    char pad20[0x8];
    uint32_t uiRefCount;
    char pad2c[0x50 - 0x2C];
    IKeywordFormBase KeywordBase;

    bool IsFurniture() const;
    uint32_t GetFirstFreeMarkerIndex(const Actor* apActor, bool abFlag);
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abFlag1, bool abFlag2) const;
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    Actor* AsActor() { return cFormType == ACHR_ID ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {};

// TESObjectREFR::HasContainer
void* TESObjectREFR_HasContainer(TESObjectREFR* apRef);
// TESObjectREFR::GetOwnerAsFaction
TESFaction* TESObjectREFR_GetOwnerAsFaction(TESObjectREFR* apRef);

enum PACK_TARG_TYPE {
    PACK_TARG_SPECIFIC_OBJECT = 1,
    PACK_TARG_OBJECT_TYPE = 2,
    PACK_TARG_KEYWORD = 7
};
enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_NONE = 0 };

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};
// PackageTarget::GetTargKeyword
BGSKeyword* PackageTarget_GetTargKeyword(const PackageTarget& arTarget);
// PackageTarget specific-object getter
TESForm* PackageTarget_GetTargObject(const PackageTarget& arTarget);

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

class ObjectListItem
{
public:
    ObjectListItem();
    virtual ~ObjectListItem();
    void* pad08;
    BSPointerHandle<TESObjectREFR> hRef;
    TESBoundObject* pObj;
    int iCount;
    int eLocation;
    float fDistance;
};

class BGSPackageDataObjectList
{
public:
    void SortedInsert(ObjectListItem& arItem);
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
BSPointerHandle<TESObjectREFR> BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apRef);

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3FF) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObj, bool abWorn);

    const Actor& rActor;
    TESObjectREFR* pCandidateRef;
    PackageTarget& rPackTarget;
    BGSPackageDataObjectList& rObjectList;
    bool bStopAfterFirstFind;
};

bool ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList(TESBoundObject* apObj, bool abWorn)
{
    bool bValid = false;
    switch (rPackTarget.GetTargType()) {
    case PACK_TARG_SPECIFIC_OBJECT:
        if (PackageTarget_GetTargObject(rPackTarget) == apObj) {
            bValid = true;
        }
        break;
    case PACK_TARG_OBJECT_TYPE: {
        PACKAGE_OBJECT_TYPE eType = rPackTarget.GetTargObjectType();
        if (eType == PACKAGE_OBJECT_NONE || TESPackage::FormMatchesPackageObjectType(apObj, eType)) {
            bValid = true;
        }
        break;
    }
    case PACK_TARG_KEYWORD: {
        BGSKeyword* pKeyword = PackageTarget_GetTargKeyword(rPackTarget);
        if (pKeyword && pCandidateRef->KeywordBase.HasKeyword(pKeyword, 0)) {
            bValid = true;
        } else {
            bValid = false;
        }
        break;
    }
    default:
        bValid = false;
        break;
    }

    if (pCandidateRef->IsFurniture() && pCandidateRef->GetFirstFreeMarkerIndex(&rActor, false) == (uint32_t)-1) {
        bValid = false;
    } else if (bValid && pCandidateRef) {
        ObjectListItem tempItem;
        tempItem.pObj = apObj;
        tempItem.hRef = MakeRefHandle(pCandidateRef);
        tempItem.fDistance = rActor.GetDistanceFromReference(pCandidateRef, false, false);
        if (TESObjectREFR_HasContainer(pCandidateRef)) {
            tempItem.eLocation = BGSCameraShot::CO_TARGET;
            tempItem.iCount = pCandidateRef->GetInventoryObjectCount(tempItem.pObj);
        } else {
            tempItem.eLocation = BGSCameraShot::CO_PROJECTILE;
            tempItem.iCount = 1;
        }
        if (pCandidateRef == &rActor) {
            tempItem.eLocation = BGSCameraShot::CO_ATTACKER;
            tempItem.fDistance = 0.0f;
        } else if (pCandidateRef->AsActor()) {
            if (pCandidateRef->QueryActorState(false)) {
                tempItem.eLocation = BGSCameraShot::CO_TARGET;
            } else {
                tempItem.eLocation = abWorn ? 5 : 4;
            }
        } else if (TESFaction* pFaction = TESObjectREFR_GetOwnerAsFaction(pCandidateRef)) {
            if (abWorn) {
                tempItem.eLocation = 5;
            } else {
                tempItem.eLocation = rActor.IsInFaction(pFaction) ? 2 : 4;
            }
        }
        rObjectList.SortedInsert(tempItem);
    }
    return bValid;
}
}   // namespace ns_ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList

// @f4 0x1406d34c0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_ValidateAndAddToObjectListFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_ValidateAndAddToObjectListFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c4051fff(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_ValidateAndAddToObjectListFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c4051fff(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_ValidateAndAddToObjectListFunctor

// @f4 0x1406d39f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_Create {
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

class BGSProcedureFind : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFind();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureFind_IProcedure_Create()
{
    return new BGSProcedureFind();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_Create
