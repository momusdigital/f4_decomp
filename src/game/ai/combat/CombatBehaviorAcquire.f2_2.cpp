// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "BSPointerHandle.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatController.h"
#include "enums/ACQUIRE_RESULT.h"

// @f4 0x1410cff60  game/ai/combat/CombatBehaviorAcquire.cpp:1049
namespace ns_CombatBehaviorAcquireFurniture_Update {
class Actor;
class CombatController;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;
struct RemoveItemData;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class BGSKeywordForm {
public:
  virtual void KeywordMethod0();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;
  bool HasKeywordNoThrow(const BGSKeyword *apKeyword,
                         const TBO_InstanceData *apData) const throw() {
    bool bHasKeyword = HasKeyword(apKeyword, apData);
    return bHasKeyword;
  }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

struct BGSInventoryItem {
  TESBoundObject *pObject;
  void *pStackData;
};
struct BGSInventoryItemIterator {
  BGSInventoryItemIterator(BGSInventoryItem *apItem) : pItem(apItem) {}
  BGSInventoryItem &operator*() const { return *pItem; }
  BGSInventoryItemIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &aRhs) const {
    return pItem != aRhs.pItem;
  }
  BGSInventoryItem *pItem;
};
class BGSInventoryList {
public:
  char header[0x58];
  BGSInventoryItem *pData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  char pad[0x78 - 0x6c];
  BSReadWriteLock rwLock;
  __forceinline BGSInventoryItem *begin() { return uiSize == 0 ? 0 : pData; }
  __forceinline BGSInventoryItem *end() {
    return uiSize == 0 ? 0 : pData + uiSize;
  }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual ObjectRefHandle RemoveItemImpl(RemoveItemData &arData);
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char sinks[0x50 - 0x30];
  BGSKeywordForm keywordForm;
  char referenceData[0xe0 - 0x58];
  TESBoundObject *pBaseObject;
  char loadedData[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  ExtraDataList *pExtraList;
  char tail[8];
  void RemoveItem(RemoveItemData &arData) throw() { RemoveItemImpl(arData); }
};

class Actor : public TESObjectREFR {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void SetPosition(const NiPoint3 &arPosition,
                           bool abUpdateCharController);
  void SetPositionNoThrow(const NiPoint3 &arPosition,
                          bool abUpdateCharController) throw() {
    SetPosition(arPosition, abUpdateCharController);
  }
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull)
                       : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *self, bool abFailed) throw();
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *self) throw();
extern void CombatBehaviorAccessors_Fail() throw();
extern void *operator_new(unsigned __int64 aSize) throw();
extern bool Actor_EnterFurniture(Actor *self) throw();
extern void Actor_SetHeading_float(Actor *self, float afAngle) throw();
extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();
extern bool PowerArmor_ReferenceHasBattery(TESObjectREFR &arRef) throw();
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject *apItemData) throw();
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self) throw();
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw();
extern unsigned TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR *self,
                              const TESBoundObject *apObject) throw();
extern bool Actor_IsMovementAnimationDriven(const Actor *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();

extern float DEG_1_CombatBehaviorAcquire;
struct CombatPathParameters {
  char data[0x48];
  float fGoalHeading;
  char more[0x54 - 0x4c];
  float fGoalHeadingTolerance;
  char rest[0x83 - 0x58];
  unsigned char bFlag0 : 1;
  unsigned char bFlag1 : 1;
  unsigned char bUseGoalHeading : 1;
  unsigned char bIgnoreGoalHeading : 1;
};
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void PathMethod2();
  virtual void PathMethod3();
  virtual void PathMethod4();
  virtual void UpdateImpl();
  virtual void PathMethod6();
  virtual void StartImpl();
  virtual void PathMethod8();
  virtual void PathMethod9();
  virtual void PathMethod10();
  virtual void PathMethod11();
  virtual void PathMethod12();
  virtual void PathMethod13();
  virtual void PathMethod14();
  virtual void PathMethod15();
  virtual void PathMethod16();
  virtual CombatPathParameters *GetParametersImpl();
  long references;
  unsigned flags, hActor, eState;
  void Update() throw() { UpdateImpl(); }
  void Start() throw() { StartImpl(); }
  void Delete() throw() { DeleteThis(); }
  CombatPathParameters *GetParameters() throw() {
    CombatPathParameters *pParameters = GetParametersImpl();
    return pParameters;
  }
  bool Running() const { return eState >= 1 && eState <= 4; }
  __forceinline void SetGoalHeading(float afHeading) throw() {
    const float afTolerance = DEG_1_CombatBehaviorAcquire;
    CombatPathParameters *pParameters = GetParameters();
    pParameters->bIgnoreGoalHeading = false;
    pParameters->bUseGoalHeading = true;
    pParameters->fGoalHeading = afHeading;
    if (afTolerance != 1.17549435e-38f)
      pParameters->fGoalHeadingTolerance = afTolerance;
  }
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
struct CombatFlags {
  template <class Flags>
  CombatFlags(const Flags &arFlags) : iFlags(arFlags.iFlags) {}
  __int64 iFlags;
};
extern CombatPath *CombatPathUtilities_CreatePath_NiPoint3(Actor *apActor, const NiPoint3 &arDestination,
                                 float afRadius,
                                 CombatFlags aParameters) throw();
extern void NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(void *self, CombatPath *apObject) throw();

struct CommandFlag {
  CommandFlag(unsigned auiFlags) : uiFlags(auiFlags) {}
  unsigned uiFlags;
};
template <class Storage> class CombatFlagsT {
public:
  template <class Flags>
  CombatFlagsT(const Flags &arFlags) : uiFlags(arFlags.uiFlags) {}
  Storage uiFlags;
};
class CombatAimController {
public:
  enum PRIORITY { DisableAim = 6 };
  char data[0x40];
};
class CombatDisableAimController : public CombatAimController {
public:
  void *operator new(size_t aSize) throw() { return operator_new(aSize); }
  CombatDisableAimController(CombatController *apCombatController,
                             PRIORITY aePriority,
                             CombatFlagsT<int> aFlags) throw();
};
struct CombatAimControllerPointer {
  CombatAimController *ptr;
};
extern void NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(CombatAimControllerPointer *self,
                          CombatAimController *apObject) throw();
struct CombatPathPointer {
  CombatPath *ptr;
  void Reset() throw() {
    if (ptr) {
      CombatPath *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->Delete();
    }
  }
};

struct BSTSmallArrayHeapAllocatorCore {
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    unsigned aLocal[4];
  };
  void *GetData() { return bLocal ? aLocal : pHeap; }
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
struct StackIndexArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  StackIndexArray() throw() {
    uiCapacity = 0;
    bLocal = true;
    BSTArrayBase_ctor(this);
  }
  ~StackIndexArray() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  RemoveItemData(TESBoundObject *apObject, unsigned auiCount,
                 TESObjectREFR *apOtherContainer) throw()
      : pObject(apObject), uiCount(auiCount), eReason(0),
        pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
  StackIndexArray stackData;
  TESBoundObject *pObject;
  unsigned uiCount;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
};
struct ExtraDataListPointer {
  ExtraDataListPointer() : ptr(0) {}
  ExtraDataListPointer(const ExtraDataListPointer &aRhs);
  ~ExtraDataListPointer();
  const ExtraDataList *ptr;
};
extern void PowerArmor_HandleItemTransfer(TESObjectREFR &arArmorFurniture,
                          TESBoundObject &arItem, bool abFromContainer,
                          ExtraDataListPointer aspItemExtra) throw();

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long references;
  char data[0x68 - 0x10];
  TESBoundObject *pAmmo;
};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESForm {
public:
  char data[0x200 - 0x20];
  TESBoundObject *pAmmo;
};
class TESFurnitureData : public TESBoundObject {
public:
  char data[0x180 - 0x20];
  TESForm *pAssociatedForm;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pInstanceData = spInstanceData;
    if (pInstanceData && !_InterlockedDecrement(&pInstanceData->references))
      delete pInstanceData;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};

struct ContainerVisitor {
  BGSInventoryItem *pScratchItem;
  void *pFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_3305ca87(TESContainer *self,
                          ContainerVisitor &arVisitor) throw();

template <class Functor>
static __forceinline void ForEachInventoryItem(Actor *apActor,
                                               Functor &arFunctor) throw() {
  BGSInventoryList *pList = apActor->pInventoryList;
  if (pList) {
    BSAutoReadLock locker(pList->rwLock);
    for (BGSInventoryItemIterator it = pList->begin(), itEnd = pList->end();
         it != itEnd; ++it) {
      if (!arFunctor(*it))
        break;
    }
  } else {
    TESContainer *pContainer = TESObjectREFR_HasContainer(apActor);
    if (pContainer) {
      ContainerVisitor visitor;
      visitor.pScratchItem = &BGSInventoryItem_GetScratchItem();
      visitor.pFunctor = &arFunctor;
      TESContainer_ForEachContainerObject_lambda_3305ca87(pContainer, visitor);
    }
  }
}

struct FindBatteryFunctor {
  __forceinline FindBatteryFunctor(TESBoundObject *&arpBattery)
      : rpBattery(arpBattery) {}
  __forceinline bool operator()(const BGSInventoryItem &arItem) const {
    rpBattery = PowerArmor_IsPowerArmorBattery(arItem.pObject) ? arItem.pObject : 0;
    return rpBattery == 0;
  }
  TESBoundObject *&rpBattery;
};
struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char data[0x18];
  NiPoint3 Position;
  float fHeading;
};
class CombatBehaviorAcquireFurniture {
public:
  CombatPathPointer spPath;
  CombatAimControllerPointer spAimController;
  CombatAcquireObject Furniture;
  void Update();
};

static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// src: PC_PDB_2019 0x1410cff60
void CombatBehaviorAcquireFurniture::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
      CombatBehaviorThread_SetFailed(pThread, true);
      CombatBehaviorThread_Ascend(pThread);
    } else if (!spPath.ptr->Running()) {
      if (!spAimController.ptr) {
        NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(&spAimController, new CombatDisableAimController(
                                            GetCombatController(),
                                            CombatAimController::DisableAim,
                                            CommandFlag(0x80000000)));
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreatePath_NiPoint3(spattacker, Furniture.Position,
                                             -1.0f, CombatPathFlag(5)));
        spPath.ptr->SetGoalHeading(Furniture.fHeading);
        spPath.ptr->Start();
      } else {
        spPath.Reset();
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        RefSmartPointer spfurniture(Furniture.hObject);
        if (spfurniture && Actor_EnterFurniture(spattacker)) {
          spattacker->SetPositionNoThrow(Furniture.Position, true);
          Actor_SetHeading_float(spattacker, Furniture.fHeading);
          if (spfurniture->keywordForm.HasKeywordNoThrow(PowerArmor_GetFurnitureKeyword(), 0) &&
              !PowerArmor_ReferenceHasBattery(*spfurniture)) {
            TESBoundObject *pbattery = 0;
            FindBatteryFunctor findBattery(pbattery);
            ForEachInventoryItem(spattacker, findBattery);
            if (pbattery) {
              RemoveItemData removeItemData(pbattery, 1, spfurniture);
              spattacker->RemoveItem(removeItemData);
              PowerArmor_HandleItemTransfer(*spfurniture, *pbattery, false,
                            ExtraDataListPointer());
            }
          } else {
            TESForm *pForm =
                static_cast<TESFurnitureData *>(spfurniture->pBaseObject)
                    ->pAssociatedForm;
            BGSObjectInstance weapon(
                pForm && pForm->cFormType == 0x2b ? pForm : 0, 0);
            if (weapon.pObject) {
              TESBoundObject *pAmmo =
                  weapon.spInstanceData
                      ? weapon.spInstanceData->pAmmo
                      : static_cast<TESObjectWEAP *>(weapon.pObject)->pAmmo;
              if (pAmmo && TESObjectREFR_GetInventoryObjectCount(spfurniture, pAmmo) == 0) {
                RemoveItemData removeItemData(
                    pAmmo, TESObjectREFR_GetInventoryObjectCount(spattacker, pAmmo), spfurniture);
                spattacker->RemoveItem(removeItemData);
              }
            }
          }
        } else {
          CombatBehaviorAccessors_Fail();
        }
      }
    }
  } else {
    CombatController *pController = GetCombatController();
    ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                    ActorHandle(pController->hAttacker)));
    if (!Actor_IsMovementAnimationDriven(spattacker))
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
  }
}
}   // namespace ns_CombatBehaviorAcquireFurniture_Update

// @f4 0x1410d2130  game/ai/combat/CombatBehaviorAcquire.cpp:373
namespace ns_CombatBehaviorFindObject_SearchData_CheckLocation {
// addr: 0x1410d2130
// src: public symbol PC_PDB_2019 0x1410d2130
// CombatBehaviorFindObject::SearchData::CheckLocation(arWorldLocation, afDistanceSquared)





class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : iBits(arOther.iBits) {}
    uint32_t iBits;
};

class Actor {
public:
    // Actor::GetActorHandle
    BSPointerHandle Actor_GetActorHandle();
};

class LocalCombatPositionMap {
public:
    // CombatPositionMap::CheckPosition
    bool CombatPositionMap_CheckPosition(Actor* apActor, const NiPoint3& arPoint) const;
};

class LocalCombatThreatMap {
public:
    // CombatThreatMap::CheckLocationForThreats
    bool CombatThreatMap_CheckLocationForThreats(BSPointerHandle ahActor, const NiPoint3& arPoint, float afRadius, float afTime) const;
};

// CombatUtilities::CalculateDistanceSquared
extern float CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(const BGSWorldLocation& arLocationA, const BGSWorldLocation& arLocationB);
// CombatUtilities::CheckLocationBetween
extern bool CombatUtilities_CheckLocationBetween(const NiPoint3& arPointA, const NiPoint3& arPointB, const NiPoint3& arPoint);
extern bool CombatController_CheckMovement_BGSWorldLocation(CombatController* apController, const BGSWorldLocation& arLocation, float afRadius);

extern float fCombatAcquireObjectTargetDistanceCheck_uValue_str;
extern LocalCombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern LocalCombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class SearchData {
public:
    CombatController* pCombatController;
    Actor* pAttacker;
    float fAttackerRadius;
    float fAttackerSpeed;
    BGSWorldLocation AttackerWorldLocation;
    BGSWorldLocation TargetWorldLocation;
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;

    int CombatBehaviorFindObject_SearchData_CheckLocation(const BGSWorldLocation& arWorldLocation, float afDistanceSquared);
};

int SearchData::CombatBehaviorFindObject_SearchData_CheckLocation(const BGSWorldLocation& arWorldLocation, float afDistanceSquared)
{
    int eResult = 13;
    float fRange = fCombatAcquireObjectTargetDistanceCheck_uValue_str;
    float fMinRange = fCombatAcquireObjectTargetDistanceCheck_uValue_str;
    if ((afDistanceSquared > fMinRange * fMinRange
            && CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(TargetWorldLocation, arWorldLocation) < fRange * fRange)
        || CombatUtilities_CheckLocationBetween(TargetWorldLocation.Point, AttackerWorldLocation.Point, arWorldLocation.Point)) {
        return ACQUIRE_RESULT_TARGET_NEARBY;
    }
    if (!CombatController_CheckMovement_BGSWorldLocation(pCombatController, arWorldLocation, 0.0f)) {
        return ACQUIRE_RESULT_CANT_MOVE;
    }
    if (!BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CombatPositionMap_CheckPosition(pAttacker, arWorldLocation.Point)) {
        return ACQUIRE_RESULT_RESERVED;
    }
    float fTime = sqrtf(afDistanceSquared) / fAttackerSpeed;
    LocalCombatThreatMap* pThreatMap = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
    if (pThreatMap->CombatThreatMap_CheckLocationForThreats(pAttacker->Actor_GetActorHandle(), arWorldLocation.Point, fAttackerRadius, fTime)) {
        eResult = 9;
    }
    return eResult;
}
}   // namespace ns_CombatBehaviorFindObject_SearchData_CheckLocation
