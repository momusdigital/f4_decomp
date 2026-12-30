// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include <new>
#include <type_traits>
#include "TESObjectREFR.h"
#include "enums/UserEvents.h"

// @f4 0x140a903a0  game/interface/hud/HUDQuickContainerDataModel.cpp:419
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_HUDQuickContainerDataModel_UpdateHUDModel {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class HUDModeType;
class ControlMap;
class UI;
class BSInputEnableManager;
class ExtraLock;
class HUDQuickContainerDataModel;
class QuickContainerStateEvent;
class ViewCasterUpdateEvent;
class InventoryItemDisplayData;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
  unsigned uiPrevious;
};

extern const char str_empty[];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

class BSStringT {
public:
  const char *c_str() const { return pString ? pString : str_empty; }
  char *pString;
  unsigned short sLen, sMaxLen;
};
class BSFixedStringCS {
public:
  BSFixedStringCS();
  ~BSFixedStringCS();
  BSFixedStringCS &operator=(const BSFixedStringCS &aRhs);
  void *pData;
};
extern BSFixedStringCS &BSFixedStringCS_operator_shl(BSFixedStringCS *, const char *apString);
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_shl(BSFixedString *, const char *apString);
// The shared BSFixedString is data-only: this adds the constructor, destructor and assignment the game calls.
class BSFixedStringValue : public BSFixedString {
public:
  BSFixedStringValue() { BSFixedString_ctor(this); }
  ~BSFixedStringValue() { BSFixedString_dtor(this); }
  void operator=(const char *apString) { BSFixedString_operator_shl(this, apString); }
};

template <class T> class BSPointerHandleSmartPointer {
public:
  operator bool() const { return pObject != 0; }
  T &operator*() const { return *pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};
typedef BSPointerHandleSmartPointer<TESObjectREFR> ObjectRefSmartPointer;
extern void *BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(ObjectRefSmartPointer *, unsigned);

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  uint32_t uiCapacity : 31;
  uint32_t bLocal : 1;
};
template <unsigned BYTES> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  BSTSmallArrayHeapAllocator() {
    uiCapacity = 0;
    bLocal = 1;
  }
  const void *QBuffer() const { return bLocal ? Buffer.Local : Buffer.pHeap; }
  union {
    void *pHeap;
    char Local[BYTES];
  } Buffer;
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray();
};

class MultiActivateManager {
public:
  struct ButtonInfo {
    ~ButtonInfo();
    BSStringT Text;
    char buttonState[0x10];
  };
};
extern MultiActivateManager *BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
typedef BSTSmallArray<MultiActivateManager::ButtonInfo, 4> ButtonInfoArray;
extern void MultiActivateManager_CopyOutButtonDataArray(const MultiActivateManager *, ButtonInfoArray &arOutButtonsA);
extern void BSTArray_DestructItems_MultiActivateManager(ButtonInfoArray *, unsigned aiStartIndex, unsigned aiCount);
template <> inline ButtonInfoArray::~BSTSmallArray() {
  if (QBuffer()) {
    BSTArray_DestructItems_MultiActivateManager(this, 0, size);
    Deallocate();
    size = 0;
  }
  BSTArrayBase_dtor(this);
}

class InventoryItemDisplayData {
public:
  char itemData[0x18];
};
typedef BSTSmallArray<InventoryItemDisplayData, 5> ItemDisplayArray;
extern void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(ItemDisplayArray *);
template <> inline ItemDisplayArray::~BSTSmallArray() { BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(this); }

struct QuickContainerStateData {
  QuickContainerStateData()
      : ContainerRef(BSUntypedPointerHandle_21_5_hNull), InventoryRef(BSUntypedPointerHandle_21_5_hNull), SelectedClipIndex(-1), Mode(0),
        PerkButtonEnabled(false), IsNewContainer(false), AddedDroppedItems(false), IsLocked(false),
        ButtonAEnabled(false), ButtonXEnabled(false), RefreshContainerSize(false), ContainerActivated(false) {}
  QuickContainerStateData &operator=(const QuickContainerStateData &arRHS);
  bool operator==(const QuickContainerStateData &arRHS) const;
  ItemDisplayArray ItemsA;
  ObjectRefHandle ContainerRef;
  ObjectRefHandle InventoryRef;
  BSFixedStringCS AButtonText;
  BSFixedStringValue ContainerName;
  BSFixedStringCS PerkButtonText;
  int SelectedClipIndex;
  int Mode;
  bool PerkButtonEnabled, IsNewContainer, AddedDroppedItems, IsLocked;
  bool ButtonAEnabled, ButtonXEnabled, RefreshContainerSize, ContainerActivated;
};
extern void QuickContainerStateData_ctor(QuickContainerStateData *, const QuickContainerStateData &arRHS);
extern void *QuickContainerStateData_scalar_deleting_dtor(QuickContainerStateData *, unsigned);

template <class T> inline void BSTConstructCopy(T *apItem, const T &arSource) { new (apItem) T(arSource); }
inline void BSTConstructCopy(QuickContainerStateData *apItem, const QuickContainerStateData &arSource) {
  QuickContainerStateData_ctor(apItem, arSource);
}
template <class T> inline void BSTDestruct(T *apItem) { apItem->~T(); }
inline void BSTDestruct(QuickContainerStateData *apItem) { QuickContainerStateData_scalar_deleting_dtor(apItem, 0); }
inline void BSTDestruct(ObjectRefSmartPointer *apItem) { BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(apItem, 0); }

template <class T> class BSTOptional {
public:
  BSTOptional() : bHasValue(false) {}
  BSTOptional(const BSTOptional &arRHS) : bHasValue(false) {
    if (arRHS.bHasValue) {
      BSTConstructCopy(QValue(), *arRHS.QValue());
      bHasValue = true;
    }
  }
  void Reset() {
    if (bHasValue) {
      BSTDestruct(QValue());
      bHasValue = false;
    }
  }
  BSTOptional &operator=(const T &arValue) {
    if (bHasValue)
      *QValue() = arValue;
    else {
      BSTConstructCopy(QValue(), arValue);
      bHasValue = true;
    }
    return *this;
  }
  bool operator==(const T &arValue) const { return bHasValue && *QValue() == arValue; }
  T *QValue() { return reinterpret_cast<T *>(&Value); }
  const T *QValue() const { return reinterpret_cast<const T *>(&Value); }
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type Value;
  bool bHasValue;
};

// A calculation with room for its result: calling it runs the function every time. Four of this function's
// calculations are called once, straight through their function, and the listing has no cached-flag test, result
// store or flag reset for them; the caching form below adds those.
template <class FUNC> class BSTCalculation {
public:
  typedef typename FUNC::Result Result;
  explicit BSTCalculation(const FUNC &arFunc) : Func(arFunc) {}
  Result operator()() const { return Func(); }
  BSTOptional<Result> CachedValue;
  FUNC Func;
};
template <class FUNC> class BSTCachedCalculation : public BSTCalculation<FUNC> {
public:
  typedef typename FUNC::Result Result;
  explicit BSTCachedCalculation(const FUNC &arFunc) : BSTCalculation<FUNC>(arFunc) {}
  ~BSTCachedCalculation() { this->CachedValue.Reset(); }
  Result &operator()() {
    if (!this->CachedValue.bHasValue)
      this->CachedValue = this->Func();
    return *this->CachedValue.QValue();
  }
};

template <class EVENT> class BSTValueEventSource;
template <> class BSTValueEventSource<QuickContainerStateEvent> {
public:
  virtual ~BSTValueEventSource();
  void BroadcastEvent();
  bool QHasValue() const;
  void ClearValue();
  // __forceinline: the game has this body inline in its caller; left to the compiler it stays a call there.
  __forceinline bool SetValue(const QuickContainerStateData &arValue) {
    BSAutoLock<BSSpinLock> lock(DataLock);
    bool changed = !(OptionalValue == arValue);
    if (changed) {
      OptionalValue = arValue;
      BroadcastEvent();
    }
    return changed;
  }
  bool ClearValueIfSet() {
    bool cleared;
    if (!QHasValue()) {
      cleared = false;
    } else {
      cleared = true;
      ClearValue();
    }
    return cleared;
  }
  BSTOptional<QuickContainerStateData> OptionalValue;
  BSSpinLock DataLock;
};

struct ViewCasterPick {
  ViewCasterPick(const ViewCasterPick &arRHS)
      : hActivateRef(arRHS.hActivateRef), uiPickFlags(arRHS.uiPickFlags), uiPickTriangle(arRHS.uiPickTriangle),
        uiPickMaterial(arRHS.uiPickMaterial), pPickedObject(arRHS.pPickedObject), pPickedCell(arRHS.pPickedCell),
        uiActivateType(arRHS.uiActivateType) {}
  ObjectRefHandle hActivateRef;
  uint32_t uiPickFlags;
  uint32_t uiPickTriangle;
  uint32_t uiPickMaterial;
  void *pPickedObject;
  void *pPickedCell;
  uint32_t uiActivateType;
};
struct ViewCasterValue {
  ViewCasterPick Pick;
  bool bIsWorkshop;
  BSTOptional<uint32_t> ActivateIndex;
};
template <class EVENT> struct BSTEventValueData {
  BSTOptional<ViewCasterValue> optionalValue;
  bool eventReceived;
};
template <class EVENT> class BSTValueEventSink {
public:
  virtual ~BSTValueEventSink();
  // __forceinline: the game has this body inline in its caller; left to the compiler it stays a call there.
  __forceinline BSTEventValueData<EVENT> GetEventData() {
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData<EVENT> result(Data);
    Data.eventReceived = false;
    return result;
  }
  BSTEventValueData<EVENT> Data;
  BSSpinLock DataLock;
};

class HUDQuickContainerDataModel {
public:
  void UpdateHUDModel();
  char inputAndEventSinks[0x40];
  BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
  char rolloverAndPipboySources[0x30];
  BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
  char inventoryAndMenuState[0x280 - 0x198];
  bool RefreshContainerSize;
  bool ReceivedActivatePress;
  bool NextContainerActivated;
};
extern void HUDQuickContainerDataModel_ResetQuickContainerModelData(HUDQuickContainerDataModel *);
extern int HUDQuickContainerDataModel_CalculateMode(const HUDQuickContainerDataModel *, const TESObjectREFR &arContainer);
// The game passes the handle by value as the address of a copy (its handle class has a copy constructor). The shared
// handle is trivially copyable and would travel in a register, so the copy is spelled as a temporary bound to a
// reference.
extern void HUDQuickContainerDataModel_UpdateInventoryInterface(HUDQuickContainerDataModel *, const ObjectRefHandle &ahContainerRef, bool aShouldHideList);
extern void HUDQuickContainerDataModel_PopulateItemList(HUDQuickContainerDataModel *, ItemDisplayArray &arDataA);
extern void CloseContainer(TESObjectREFR &arContainer);
extern const HUDModeType &HUDMode_QActivateTypeMode();
extern void SendHUDMessage_PushHudMode(const HUDModeType &arHUDMode);
extern void ControlMap_PushInputContext(ControlMap *, int aeNewActiveContext);
extern void ControlMap_SetInputContext(ControlMap *, int aeContext, bool aPush);
extern void UI_OnEnterExitItemMenu(UI *, bool aEntered);
extern bool BSInputEnableManager_UserEventEnabled(const BSInputEnableManager *, unsigned auiUserEventFlags);
extern const char *TESObjectREFR_GetDisplayFullName(TESObjectREFR *);
struct REFR_LOCK {
  char lockData[0x10];
  unsigned char cFlags;
};
class ExtraLock {
public:
  char extraData[0x18];
  REFR_LOCK *pLock;
};
extern const ExtraLock *TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(const TESObjectREFR *);
extern REFR_LOCK *TESObjectREFR_GetLock(const TESObjectREFR *);
inline REFR_LOCK *GetLockData(const TESObjectREFR *apRef) {
  return TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(apRef) ? TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(apRef)->pLock : TESObjectREFR_GetLock(apRef);
}
inline bool IsLocked(const TESObjectREFR *apRef) {
  REFR_LOCK *plock = GetLockData(apRef);
  if (plock && (plock->cFlags & 1))
    return true;
  return false;
}

// The lambdas of this function: each closure holds its captures in capture order, and the out-of-line bodies are
// called through their addresses.
struct UserEventActivationEnabledFunc {
  typedef bool Result;
  bool operator()() const { return BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0xc); }
};
typedef BSTCachedCalculation<UserEventActivationEnabledFunc> UserEventActivationEnabled;

typedef BSTEventValueData<ViewCasterUpdateEvent> PickRefEvent;
struct ViewCasterActivateRefFunc {
  typedef ObjectRefHandle Result;
  PickRefEvent &copyPickRefEvent;
};
typedef BSTCachedCalculation<ViewCasterActivateRefFunc> ViewCasterActivateRef;

class QuickContainerRefLambda {
public:
  QuickContainerRefLambda(ViewCasterActivateRef &arViewCasterActivateRef)
      : hviewCasterActivateRef(arViewCasterActivateRef) {}
  ObjectRefHandle operator()() const;
  ViewCasterActivateRef &hviewCasterActivateRef;
};
struct NextContainerRefFunc {
  typedef ObjectRefHandle Result;
  ObjectRefHandle operator()() const { return getNextContainerRef(); }
  QuickContainerRefLambda &getNextContainerRef;
};
typedef BSTCachedCalculation<NextContainerRefFunc> NextContainerRef;

struct GetNextInventoryRef {
  // The lambda's operator(), bound through its address.
  ObjectRefHandle HUDQuickContainerDataModel_lambda_4b60d288_operator_call() const;
  ObjectRefHandle operator()() const { return HUDQuickContainerDataModel_lambda_4b60d288_operator_call(); }
  NextContainerRef &nextContainerRef;
};
struct NextInventoryRefFunc {
  typedef ObjectRefHandle Result;
  ObjectRefHandle operator()() const { return getNextInventoryRef(); }
  GetNextInventoryRef &getNextInventoryRef;
};
typedef BSTCachedCalculation<NextInventoryRefFunc> NextInventoryRef;

struct SmartPointerFromRefFunc {
  typedef ObjectRefSmartPointer Result;
  NextContainerRef &containerRef;
};
typedef BSTCachedCalculation<SmartPointerFromRefFunc> NextContainerSmartPointer;
extern ObjectRefSmartPointer &BSTCachedCalculation_lambda_170b21ea_operator_call(NextContainerSmartPointer *);
template <> inline ObjectRefSmartPointer &NextContainerSmartPointer::operator()() { return BSTCachedCalculation_lambda_170b21ea_operator_call(this); }

struct RolloverSuppressedFunc {
  typedef bool Result;
  HUDQuickContainerDataModel *pModel;
};
typedef BSTCachedCalculation<RolloverSuppressedFunc> RolloverSuppressed;

struct NextShowQuickContainerFunc;
extern bool HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(const NextShowQuickContainerFunc *);
struct NextShowQuickContainerFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(this); }
  NextContainerSmartPointer &spnextContainer;
  RolloverSuppressed &rolloverSuppressed;
  HUDQuickContainerDataModel *pModel;
  NextContainerRef &nextContainerRef;
};
typedef BSTCachedCalculation<NextShowQuickContainerFunc> NextShowQuickContainer;

struct ShowingQuickContainerFunc;
extern bool HUDQuickContainerDataModel_lambda_af2669b5_operator_call(const ShowingQuickContainerFunc *);
struct ShowingQuickContainerFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_af2669b5_operator_call(this); }
  HUDQuickContainerDataModel *pModel;
};
typedef BSTCachedCalculation<ShowingQuickContainerFunc> ShowingQuickContainer;

struct CurrentStateFunc {
  typedef QuickContainerStateData Result;
  HUDQuickContainerDataModel *pModel;
};
typedef BSTCachedCalculation<CurrentStateFunc> CurrentState;

struct CurrentContainerRefFunc {
  typedef ObjectRefHandle Result;
  CurrentState &currentState;
};
typedef BSTCachedCalculation<CurrentContainerRefFunc> CurrentContainerRef;

struct ContainerRefChangedFunc {
  typedef bool Result;
  CurrentContainerRef &currentContainerRef;
  NextContainerRef &nextContainerRef;
};
typedef BSTCachedCalculation<ContainerRefChangedFunc> ContainerRefChanged;

struct CurrentInventoryRefFunc {
  typedef ObjectRefHandle Result;
  CurrentState &currentState;
};
typedef BSTCachedCalculation<CurrentInventoryRefFunc> CurrentInventoryRef;

struct InventoryRefChangedFunc {
  typedef bool Result;
  NextInventoryRef &nextInventoryRef;
  CurrentInventoryRef &currentInventoryRef;
};
typedef BSTCachedCalculation<InventoryRefChangedFunc> InventoryRefChanged;

struct CurrentContainerSmartPointerFunc {
  typedef ObjectRefSmartPointer Result;
  CurrentContainerRef &currentContainerRef;
};
typedef BSTCachedCalculation<CurrentContainerSmartPointerFunc> CurrentContainerSmartPointer;
extern ObjectRefSmartPointer &BSTCachedCalculation_lambda_0caff04b_operator_call(CurrentContainerSmartPointer *);
template <> inline ObjectRefSmartPointer &CurrentContainerSmartPointer::operator()() { return BSTCachedCalculation_lambda_0caff04b_operator_call(this); }

struct CurrentShowPerkButtonFunc {
  typedef bool Result;
  ShowingQuickContainer &showingQuickContainer;
  CurrentState &currentState;
};
typedef BSTCachedCalculation<CurrentShowPerkButtonFunc> CurrentShowPerkButton;

struct ShowQuickContainerChangedFunc {
  typedef bool Result;
  ShowingQuickContainer &showingQuickContainer;
  NextShowQuickContainer &nextShowQuickContainer;
};
typedef BSTCachedCalculation<ShowQuickContainerChangedFunc> ShowQuickContainerChanged;

struct NumMultiActivateButtonsFunc {
  typedef unsigned Result;
  ButtonInfoArray &multiActivateButtonsA;
};
typedef BSTCachedCalculation<NumMultiActivateButtonsFunc> NumMultiActivateButtons;

struct SitWaitMenuOpenFunc {
  typedef bool Result;
};
typedef BSTCachedCalculation<SitWaitMenuOpenFunc> SitWaitMenuOpen;

struct NextShowPerkButtonFunc;
extern bool HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(const NextShowPerkButtonFunc *);
struct NextShowPerkButtonFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(this); }
  NextShowQuickContainer &nextShowQuickContainer;
  NumMultiActivateButtons &numMultiActivateButtons;
  SitWaitMenuOpen &sitWaitMenuOpen;
};
typedef BSTCachedCalculation<NextShowPerkButtonFunc> NextShowPerkButton;

struct PerkButtonInfoFunc {
  typedef MultiActivateManager::ButtonInfo Result;
  ButtonInfoArray &multiActivateButtonsA;
};
typedef BSTCachedCalculation<PerkButtonInfoFunc> PerkButtonInfo;
extern MultiActivateManager::ButtonInfo &BSTCachedCalculation_lambda_02b2de47_operator_call(PerkButtonInfo *);
template <> inline MultiActivateManager::ButtonInfo &PerkButtonInfo::operator()() { return BSTCachedCalculation_lambda_02b2de47_operator_call(this); }

struct PerkButtonEnabledFunc;
extern bool HUDQuickContainerDataModel_lambda_37a85bee_operator_call(const PerkButtonEnabledFunc *);
struct PerkButtonEnabledFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_37a85bee_operator_call(this); }
  UserEventActivationEnabled &userEventActivationEnabled;
  PerkButtonInfo &perkButtonInfo;
};
typedef BSTCalculation<PerkButtonEnabledFunc> PerkButtonEnabled;

struct RefreshQuickContainerFunc;
extern bool HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(const RefreshQuickContainerFunc *);
struct RefreshQuickContainerFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(this); }
  ShowQuickContainerChanged &showQuickContainerChanged;
  ShowingQuickContainer &showingQuickContainer;
  NextShowQuickContainer &nextShowQuickContainer;
  ContainerRefChanged &containerRefChanged;
  InventoryRefChanged &inventoryRefChanged;
};
typedef BSTCachedCalculation<RefreshQuickContainerFunc> RefreshQuickContainer;

struct ShowPerkButtonChangedFunc {
  typedef bool Result;
  CurrentShowPerkButton &currentShowPerkButton;
  NextShowPerkButton &nextShowPerkButton;
};
typedef BSTCachedCalculation<ShowPerkButtonChangedFunc> ShowPerkButtonChanged;

struct UpdatePerkButtonInputFunc;
extern bool HUDQuickContainerDataModel_lambda_85629900_operator_call(const UpdatePerkButtonInputFunc *);
struct UpdatePerkButtonInputFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_85629900_operator_call(this); }
  RefreshQuickContainer &refreshQuickContainer;
  NextShowPerkButton &nextShowPerkButton;
  ShowPerkButtonChanged &showPerkButtonChanged;
};
typedef BSTCalculation<UpdatePerkButtonInputFunc> UpdatePerkButtonInput;

struct NextQuickContainerModeFunc {
  typedef int Result;
  int operator()() const { return HUDQuickContainerDataModel_CalculateMode(pModel, *spnextContainer()); }
  HUDQuickContainerDataModel *pModel;
  NextContainerSmartPointer &spnextContainer;
};
typedef BSTCachedCalculation<NextQuickContainerModeFunc> NextQuickContainerMode;

struct AButtonTextFunc {
  typedef BSFixedStringCS Result;
  NextQuickContainerMode &nextQuickContainerMode;
};
typedef BSTCachedCalculation<AButtonTextFunc> AButtonTextValue;
extern BSFixedStringCS &BSTCachedCalculation_lambda_db61711d_operator_call(AButtonTextValue *);
template <> inline BSFixedStringCS &AButtonTextValue::operator()() { return BSTCachedCalculation_lambda_db61711d_operator_call(this); }

struct AddedToNextContainerFunc {
  typedef bool Result;
  HUDQuickContainerDataModel *pModel;
  NextContainerSmartPointer &spnextContainer;
};
typedef BSTCachedCalculation<AddedToNextContainerFunc> AddedToNextContainer;

struct AddedDroppedItemsFunc {
  typedef bool Result;
  CurrentState &currentState;
};
typedef BSTCachedCalculation<AddedDroppedItemsFunc> AddedDroppedItems;

struct NextAddedDroppedItemsFunc;
extern bool HUDQuickContainerDataModel_lambda_e659b711_operator_call(const NextAddedDroppedItemsFunc *);
struct NextAddedDroppedItemsFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_e659b711_operator_call(this); }
  RefreshQuickContainer &refreshQuickContainer;
  AddedToNextContainer &addedToNextContainer;
  ShowingQuickContainer &showingQuickContainer;
  AddedDroppedItems &addedDroppedItems;
};
typedef BSTCalculation<NextAddedDroppedItemsFunc> NextAddedDroppedItems;

struct GetCannotUseDueToCombat {
  NextContainerSmartPointer &spnextContainer;
};
struct CannotUseDueToCombatFunc {
  typedef bool Result;
  GetCannotUseDueToCombat &getCannotUseDueToCombat;
};
typedef BSTCachedCalculation<CannotUseDueToCombatFunc> CannotUseDueToCombat;

struct GetAButtonEnabled;
extern bool HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call(const GetAButtonEnabled *);
struct GetAButtonEnabled {
  bool operator()() const { return HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call(this); }
  UserEventActivationEnabled &userEventActivationEnabled;
  NextContainerSmartPointer &spnextContainer;
  CannotUseDueToCombat &cannotUseDueToCombat;
  NextQuickContainerMode &nextQuickContainerMode;
  QuickContainerStateData &nextQuickContainerData;
};

struct NextSelectedClipIndexFunc;
extern int HUDQuickContainerDataModel_lambda_7fcb73db_operator_call(const NextSelectedClipIndexFunc *);
struct NextSelectedClipIndexFunc {
  typedef int Result;
  int operator()() const { return HUDQuickContainerDataModel_lambda_7fcb73db_operator_call(this); }
  QuickContainerStateData &nextQuickContainerData;
  UserEventActivationEnabled &userEventActivationEnabled;
  HUDQuickContainerDataModel *pModel;
};
typedef BSTCalculation<NextSelectedClipIndexFunc> NextSelectedClipIndex;

struct GetNextContainerActivated;
extern bool HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call(const GetNextContainerActivated *);
struct GetNextContainerActivated {
  bool operator()() const { return HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call(this); }
  RefreshQuickContainer &refreshQuickContainer;
  ShowingQuickContainer &showingQuickContainer;
  CurrentState &currentState;
  HUDQuickContainerDataModel *pModel;
};

struct ContainerSizeGrewFunc;
extern bool HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(const ContainerSizeGrewFunc *);
struct ContainerSizeGrewFunc {
  typedef bool Result;
  bool operator()() const { return HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(this); }
  ShowingQuickContainer &showingQuickContainer;
  CurrentState &currentState;
  QuickContainerStateData &nextQuickContainerData;
};
typedef BSTCachedCalculation<ContainerSizeGrewFunc> ContainerSizeGrew;

// src: PC_PDB_2019 0x140a903a0
void HUDQuickContainerDataModel::UpdateHUDModel() {
  UserEventActivationEnabled userEventActivationEnabled((UserEventActivationEnabledFunc()));
  BSMemoryContextScope memoryContext(0x42);
  PickRefEvent copyPickRefEvent(ViewCasterEvent.GetEventData());
  ViewCasterActivateRefFunc viewCasterActivateRefFunc = {copyPickRefEvent};
  ViewCasterActivateRef hviewCasterActivateRef(viewCasterActivateRefFunc);
  QuickContainerRefLambda getNextContainerRef(hviewCasterActivateRef);
  NextContainerRefFunc nextContainerRefFunc = {getNextContainerRef};
  NextContainerRef nextContainerRef(nextContainerRefFunc);
  GetNextInventoryRef getNextInventoryRef = {nextContainerRef};
  NextInventoryRefFunc nextInventoryRefFunc = {getNextInventoryRef};
  NextInventoryRef nextInventoryRef(nextInventoryRefFunc);
  SmartPointerFromRefFunc spnextContainerFunc = {nextContainerRef};
  NextContainerSmartPointer spnextContainer(spnextContainerFunc);
  RolloverSuppressedFunc rolloverSuppressedFunc = {this};
  RolloverSuppressed rolloverSuppressed(rolloverSuppressedFunc);
  NextShowQuickContainerFunc nextShowQuickContainerFunc = {spnextContainer, rolloverSuppressed, this,
                                                           nextContainerRef};
  NextShowQuickContainer nextShowQuickContainer(nextShowQuickContainerFunc);
  ShowingQuickContainerFunc showingQuickContainerFunc = {this};
  ShowingQuickContainer showingQuickContainer(showingQuickContainerFunc);
  CurrentStateFunc currentStateFunc = {this};
  CurrentState currentState(currentStateFunc);
  CurrentContainerRefFunc currentContainerRefFunc = {currentState};
  CurrentContainerRef currentContainerRef(currentContainerRefFunc);
  ContainerRefChangedFunc containerRefChangedFunc = {currentContainerRef, nextContainerRef};
  ContainerRefChanged containerRefChanged(containerRefChangedFunc);
  CurrentInventoryRefFunc currentInventoryRefFunc = {currentState};
  CurrentInventoryRef currentInventoryRef(currentInventoryRefFunc);
  InventoryRefChangedFunc inventoryRefChangedFunc = {nextInventoryRef, currentInventoryRef};
  InventoryRefChanged inventoryRefChanged(inventoryRefChangedFunc);
  CurrentContainerSmartPointerFunc spcurrentContainerFunc = {currentContainerRef};
  CurrentContainerSmartPointer spcurrentContainer(spcurrentContainerFunc);
  CurrentShowPerkButtonFunc currentShowPerkButtonFunc = {showingQuickContainer, currentState};
  CurrentShowPerkButton currentShowPerkButton(currentShowPerkButtonFunc);
  ShowQuickContainerChangedFunc showQuickContainerChangedFunc = {showingQuickContainer, nextShowQuickContainer};
  ShowQuickContainerChanged showQuickContainerChanged(showQuickContainerChangedFunc);
  ButtonInfoArray multiActivateButtonsA;
  MultiActivateManager_CopyOutButtonDataArray(BSTSingletonSDMBase_pinstanceS_MultiActivateManager, multiActivateButtonsA);
  NumMultiActivateButtonsFunc numMultiActivateButtonsFunc = {multiActivateButtonsA};
  NumMultiActivateButtons numMultiActivateButtons(numMultiActivateButtonsFunc);
  SitWaitMenuOpen sitWaitMenuOpen((SitWaitMenuOpenFunc()));
  NextShowPerkButtonFunc nextShowPerkButtonFunc = {nextShowQuickContainer, numMultiActivateButtons,
                                                   sitWaitMenuOpen};
  NextShowPerkButton nextShowPerkButton(nextShowPerkButtonFunc);
  PerkButtonInfoFunc perkButtonInfoFunc = {multiActivateButtonsA};
  PerkButtonInfo perkButtonInfo(perkButtonInfoFunc);
  PerkButtonEnabledFunc perkButtonEnabledFunc = {userEventActivationEnabled, perkButtonInfo};
  PerkButtonEnabled perkButtonEnabled(perkButtonEnabledFunc);
  RefreshQuickContainerFunc refreshQuickContainerFunc = {showQuickContainerChanged, showingQuickContainer,
                                                         nextShowQuickContainer, containerRefChanged,
                                                         inventoryRefChanged};
  RefreshQuickContainer refreshQuickContainer(refreshQuickContainerFunc);
  if (refreshQuickContainer())
    HUDQuickContainerDataModel_ResetQuickContainerModelData(this);
  if (refreshQuickContainer() && showingQuickContainer()) {
    if (spcurrentContainer())
      CloseContainer(*spcurrentContainer());
  }
  if (refreshQuickContainer() && nextShowQuickContainer()) {
    SendHUDMessage_PushHudMode(HUDMode_QActivateTypeMode());
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_QUICKCONTAINERMENU);
    UI_OnEnterExitItemMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, true);
  }
  ShowPerkButtonChangedFunc showPerkButtonChangedFunc = {currentShowPerkButton, nextShowPerkButton};
  ShowPerkButtonChanged showPerkButtonChanged(showPerkButtonChangedFunc);
  UpdatePerkButtonInputFunc updatePerkButtonInputFunc = {refreshQuickContainer, nextShowPerkButton,
                                                         showPerkButtonChanged};
  UpdatePerkButtonInput updatePerkButtonInput(updatePerkButtonInputFunc);
  if (updatePerkButtonInput())
    ControlMap_SetInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_QUICKCONTAINERMENU_PERK, nextShowPerkButton());
  bool changed;
  if (nextShowQuickContainer()) {
    QuickContainerStateData nextQuickContainerData;
    NextQuickContainerModeFunc nextQuickContainerModeFunc = {this, spnextContainer};
    NextQuickContainerMode nextQuickContainerMode(nextQuickContainerModeFunc);
    AButtonTextFunc AButtonTextFunction = {nextQuickContainerMode};
    AButtonTextValue AButtonText(AButtonTextFunction);
    AddedToNextContainerFunc addedToNextContainerFunc = {this, spnextContainer};
    AddedToNextContainer addedToNextContainer(addedToNextContainerFunc);
    AddedDroppedItemsFunc addedDroppedItemsFunc = {currentState};
    AddedDroppedItems addedDroppedItems(addedDroppedItemsFunc);
    NextAddedDroppedItemsFunc nextAddedDroppedItemsFunc = {refreshQuickContainer, addedToNextContainer,
                                                           showingQuickContainer, addedDroppedItems};
    NextAddedDroppedItems nextAddedDroppedItems(nextAddedDroppedItemsFunc);
    GetCannotUseDueToCombat getCannotUseDueToCombat = {spnextContainer};
    CannotUseDueToCombatFunc cannotUseDueToCombatFunc = {getCannotUseDueToCombat};
    CannotUseDueToCombat cannotUseDueToCombat(cannotUseDueToCombatFunc);
    GetAButtonEnabled getAButtonEnabled = {userEventActivationEnabled, spnextContainer, cannotUseDueToCombat,
                                           nextQuickContainerMode, nextQuickContainerData};
    nextQuickContainerData.ContainerRef = nextContainerRef();
    nextQuickContainerData.InventoryRef = nextInventoryRef();
    nextQuickContainerData.AddedDroppedItems = nextAddedDroppedItems();
    nextQuickContainerData.Mode = nextQuickContainerMode();
    HUDQuickContainerDataModel_UpdateInventoryInterface(this, ObjectRefHandle(nextQuickContainerData.InventoryRef),
                  nextQuickContainerData.Mode == 4 || nextQuickContainerData.Mode == 5);
    HUDQuickContainerDataModel_PopulateItemList(this, nextQuickContainerData.ItemsA);
    nextQuickContainerData.ContainerName = TESObjectREFR_GetDisplayFullName(&*spnextContainer());
    nextQuickContainerData.AButtonText = AButtonText();
    nextQuickContainerData.IsNewContainer = refreshQuickContainer();
    nextQuickContainerData.IsLocked = IsLocked(&*spnextContainer());
    if (nextShowPerkButton()) {
      BSFixedStringCS_operator_shl(&nextQuickContainerData.PerkButtonText, perkButtonInfo().Text.c_str());
      nextQuickContainerData.PerkButtonEnabled = perkButtonEnabled();
    }
    nextQuickContainerData.ButtonAEnabled = getAButtonEnabled();
    nextQuickContainerData.ButtonXEnabled = userEventActivationEnabled();
    NextSelectedClipIndexFunc nextSelectedClipIndexFunc = {nextQuickContainerData, userEventActivationEnabled,
                                                           this};
    NextSelectedClipIndex nextSelectedClipIndex(nextSelectedClipIndexFunc);
    nextQuickContainerData.SelectedClipIndex = nextSelectedClipIndex();
    GetNextContainerActivated getNextContainerActivated = {refreshQuickContainer, showingQuickContainer,
                                                           currentState, this};
    nextQuickContainerData.ContainerActivated = getNextContainerActivated();
    ContainerSizeGrewFunc containerSizeGrewFunc = {showingQuickContainer, currentState, nextQuickContainerData};
    ContainerSizeGrew containerSizeGrew(containerSizeGrewFunc);
    const bool refreshSize = RefreshContainerSize || containerSizeGrew();
    nextQuickContainerData.RefreshContainerSize = refreshSize;
    RefreshContainerSize = false;
    changed = QuickContainerState.SetValue(nextQuickContainerData);
  } else {
    changed = QuickContainerState.ClearValueIfSet();
  }
  if (!changed)
    spnextContainer();
}
}   // namespace ns_HUDQuickContainerDataModel_UpdateHUDModel
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
