// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"

// @f4 0x140bdacb0  game/interface/menus/VATSMenu.cpp:2357
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_VATSMenuPrivate_VatsMenuObj_SelectTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class ActorValueInfo;
class TBO_InstanceData;

// The kit's BSFixedString is data only, so its constructor, destructor and assignment are called by address.
extern BSFixedString* BSFixedString_ctor(BSFixedString* self);
extern void BSFixedString_dtor(BSFixedString* self);
extern BSFixedString& BSFixedString_operator_shl(BSFixedString* self, const char* apString);
extern const char* BGSLocalizedString_QString(const BGSLocalizedString* self);
// Kit TESObjectREFR and Actor are data only: their members are called by address.
extern const char* TESObjectREFR_GetDisplayFullName(TESObjectREFR* self);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// TESObjectREFR::GetHandle returns its handle through a hidden pointer (this in rcx, result in rdx).
extern ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* self, ObjectRefHandle* result);
extern float Actor_GetActorValuePercentage(const Actor* self, const ActorValueInfo& arInfo);
extern unsigned char Actor_GetPerkRank(Actor* self, const BGSPerk* apPerk);
extern bool Actor_GetHostileToActor(Actor* self, Actor* apActor);
extern unsigned short Actor_GetLevel(const Actor* self);
extern unsigned InventoryUserUIUtils_GetNumResistances();

// The kit's IKeywordFormBase leaves slot 1 unresolved; the call site passes a keyword and a null instance.
class IKeywordFormBaseCalls {
public:
  virtual ~IKeywordFormBaseCalls();
  virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// gamebryo/corelibs/nimain/nismartpointer.h
template <class T>
class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T* operator->() const { return m_pObject; }
  operator T*() const { return m_pObject; }
  T* m_pObject;
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  BSTArrayIterator(T* apItem) : pItem(apItem) {}
  bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
  BSTArrayIterator& operator++() {
    ++pItem;
    return *this;
  }
  T& operator*() const { return *pItem; }
  T* pItem;
};

// bscore/bstarray.h: the kit's BSTArray template is an empty shell, so the array members used here are written on
// BSScrapArray, which the kit only forward-declares.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  typedef BSTArrayIterator<T> iterator;
  BSScrapArray() {}
  // Inlined at the one call site in the game; cl keeps it out of line in a function this size without the keyword.
  __forceinline explicit BSScrapArray(unsigned auiCount) {
    size = 0;
    if (InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T))) {
      if (auiCount)
        size = auiCount;
    }
  }
  ~BSScrapArray() {
    if (QBuffer()) {
      Deallocate();
      size = 0;
    }
  }
  void Reserve(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserveSize, sizeof(T));
  }
  T* QData() { return static_cast<T*>(QBuffer()); }
  T& operator[](unsigned auiIndex) { return QData()[auiIndex]; }
  iterator begin() { return size == 0 ? 0 : QData(); }
  iterator end() { return size == 0 ? 0 : QData() + size; }
};

template <class T, int N>
class BSTSmallArray {
public:
  typedef BSTArrayIterator<T> iterator;
  T* QData() { return (iLocal & 0x80000000) ? reinterpret_cast<T*>(&pHeap) : pHeap; }
  T& back() { return QData()[size - 1]; }
  iterator begin() { return size == 0 ? 0 : QData(); }
  iterator end() { return size == 0 ? 0 : QData() + size; }
  unsigned iLocal;
  T* pHeap;
  char local[sizeof(T) * N - 8];
  unsigned size;
};

namespace Scaleform {
class MemoryHeap {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void Free(void* apPtr);
};
namespace GFx {
class Value {
public:
  enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_Int = 3, VT_UInt = 4, VT_Array = 9, VT_DisplayObject = 10 };
  class ObjectInterface {
  public:
    void ObjectRelease(Value* val, void* pobj);
    bool PushBack(void* pdata, const Value& value);
    bool RemoveElements(void* pdata, unsigned idx, int count);
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  unsigned GetType() const { return Type & 0x8f; }
  bool IsArray() const { return GetType() == VT_Array; }
  bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
  void SetBoolean(bool v) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = v;
  }
  bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
  bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }
  bool SetMember(const char* name, const Value& val) {
    return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
  }
  ObjectInterface* pObjectInterface;
  unsigned Type;
  union {
    int IValue;
    unsigned UIValue;
    bool BValue;
    void* pData;
  } mValue;
  unsigned __int64 DataAux;
};
struct MemberValue;
class Movie;
}  // namespace GFx
template <class T>
class ConstructorCPP {
public:
  static void DestructArray(T* p, unsigned __int64 count);
};
}  // namespace Scaleform
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::GFx::Movie::CreateObject as the call site passes it (the map has no name for it).
extern void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* self, Scaleform::GFx::Value* pvalue, const char* className,
                          const Scaleform::GFx::Value* pargs, unsigned nargs);

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  void* pData;
};
extern BSFixedStringCS& BSFixedStringCS_operator_shl(BSFixedStringCS* self, const char* apString);

class BSGFxObject : public Scaleform::GFx::Value {
public:
  bool Invoke(const char* name, Scaleform::GFx::Value* presult, const Scaleform::GFx::Value* pargs, unsigned nargs);
  bool Invoke(const char* name, Scaleform::GFx::Value* presult);
  // The listing passes the object's value with a plain add of 8 and no null test, as a member call does.
  const Scaleform::GFx::Value& QValue() const { return *this; }
};
// BSGFxObject::GetMember as the call sites use it (the map has no name for it).
extern bool BSGFxObject_GetMember_Scaleform(BSGFxObject* self, const char* name, Scaleform::GFx::Value* val);

class BSGFxDisplayObject : public BSGFxObject {
public:
  struct __declspec(align(16)) DisplayInfo {
    void SetVisible(bool abVisible) {
      VarsSet |= 0x40;
      Visible = abVisible;
    }
    char state[0xd4];
    unsigned short VarsSet;
    bool Visible;
  };
  struct DisplayObjectInit {
    DisplayObjectInit();
    ~DisplayObjectInit() {
      Scaleform::ConstructorCPP<Scaleform::GFx::MemberValue>::DestructArray(pMembers, uiMemberCount);
      if (pMembers)
        Scaleform_Memory_pGlobalHeap->Free(pMembers);
    }
    DisplayInfo InitDisplayInfo;
    BSFixedStringCS SymbolName;
    BSFixedStringCS InstanceName;
    unsigned __int64 Depth;
    Scaleform::GFx::MemberValue* pMembers;
    unsigned __int64 uiMemberCount;
    unsigned __int64 uiMemberCapacity;
  };
  virtual ~BSGFxDisplayObject();
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  void SetToHUDColor(bool aUseWarningColor);
  char pad28[0xb0 - 0x28];
};

class VATSCommandTargetEvent {
public:
  VATSCommandTargetEvent(const ObjectRefHandle& ahTarget) : bHasTarget(false) { SetTarget(ahTarget); }
  void SetTarget(const ObjectRefHandle& ahTarget) {
    hTarget = ahTarget;
    bHasTarget = true;
  }
  ObjectRefHandle hTarget;
  bool bHasTarget;
};

class BSTGlobalEvent {
public:
  class KillSDMEventSource {};
  template <class T>
  class EventSource {
  public:
    EventSource(KillSDMEventSource* apKillSDM);
    char pad00[0x10];
    char Source[0x58];
  };
  char pad00[0x10];
  KillSDMEventSource KillSDM;
};
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent[];
inline BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* GetVATSCommandTargetEventSource() {
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent) BSTGlobalEvent::EventSource<VATSCommandTargetEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->KillSDM);
  return BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
}
extern void BSTEventSource_VATSCommandTargetEvent_Notify(void* self, const VATSCommandTargetEvent& arEvent);

namespace UIUtils {
void PlayMenuSound(const char* apSoundNameA);
}

namespace VATSCamera {
struct StateOutput {
  char pad[0x40];
};
class LookAtCameraState {
public:
  struct Data {
    Data(const NiPointer<TESObjectREFR>& aspTarget, const StateOutput& arState);
    ~Data();
    // Layout from the constructor at 0x14083eea0 (24 bytes): the target, a zeroed pointer, the saved state.
    NiPointer<TESObjectREFR> spTarget;
    void* pUnknown08;
    const StateOutput* pSavedState;
  };
};
class Camera {
public:
  char pad[0xc0];
};
}  // namespace VATSCamera
extern void VATSCamera_Camera_ActivateState_LookAtCameraState(VATSCamera::Camera* self, const VATSCamera::LookAtCameraState::Data& arData,
                          float afTransitionSec);

struct BGSBodyPart {
  // An accessor inside the caller's conditional keeps the listing's separate null join (xor, then test).
  ActorValueInfo* QActorValue() const { return pActorValue; }
  char pad000[0x40];
  char PartName[0xc0];
  ActorValueInfo* pActorValue;
  char pad108[0xd];
  unsigned char eType;
};
struct ActorValueInfoView {
  char pad000[0x170];
  int eType;
};

inline bool IsConditionValue(const ActorValueInfo* apValue) {
  return apValue && reinterpret_cast<const ActorValueInfoView*>(apValue)->eType == 5;
}

extern BGSKeyword* VATSRestrictedTarget_DO_pForm;
extern BGSPerk* VATSWeakSpotPerk_pForm;
extern Actor* pPlayer_2;

namespace VATSMenuPrivate {
struct PartInfo {
  BGSBodyPart* pBodyPart;
  char pad08[0x30];
};
struct TargetResistance {
  TargetResistance() : fValue(0.0f), bImmune(false) {}
  // Member-wise: the fill loop stores the float and the bool separately (an implicit copy moves one qword).
  TargetResistance& operator=(const TargetResistance& arOther) {
    fValue = arOther.fValue;
    bImmune = arOther.bImmune;
    return *this;
  }
  float fValue;
  bool bImmune;
};
struct ResistanceCollector {
  BSScrapArray<unsigned>* pOrder;
  BSScrapArray<TargetResistance>* pResistances;
  Actor** ppTargetActor;
};
}  // namespace VATSMenuPrivate
// The lambda that fills the two resistance arrays (out of line in the game, no name in the map).
extern void InventoryUserUIUtils_ForEachResistance_lambda_dee02a39(VATSMenuPrivate::ResistanceCollector* self);

namespace VATSMenuPrivate {
class VatsMenuObj : public BSGFxShaderFXTarget {
public:
  class FXPartInfo : public BSGFxShaderFXTarget {
  public:
    // Nested here: the constructor's decorated name in the map says so.
    struct PartInfoInit : BSGFxDisplayObject::DisplayObjectInit {
      PartInfoInit() {
        BSFixedString_ctor(&Name);
        fHealthPercent = 0.0f;
        bCrippled = false;
      }
      ~PartInfoInit() { BSFixedString_dtor(&Name); }
      BSFixedString Name;
      float fHealthPercent;
      bool bCrippled;
    };
    FXPartInfo(BSGFxDisplayObject& arParent, const PartInfoInit& arInit);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
    char padb0[0x218 - 0xb0];
  };
  void SelectPart(unsigned auiPartIndex);

private:
  void SelectTarget(unsigned auiTargetIndex);
  bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
  void CollectTargetableParts();
  void RefreshActions(bool abAddAttack);

  char padb0[0xd0 - 0xb0];
  Scaleform::GFx::Movie* spMovie;
  char padd8[0x120 - 0xd8];
  VATSCamera::Camera Camera;
  VATSCamera::StateOutput SavedCameraState;
  char pad220[0x238 - 0x220];
  BSTArray<unsigned, BSTArrayHeapAllocator> TargetsByHeadingA;
  char pad250[0x280 - 0x250];
  BSTSmallArray<std::unique_ptr<FXPartInfo>, 16> FXPartsA;
  BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
  char pad6a0[0x1230 - 0x6a0];
  unsigned uiHeadingTargetIndex;
  unsigned uiSelectedPartIndex;
  int eStateIndex;
  char pad123c[0x1248 - 0x123c];
  BSGFxShaderFXTarget ResistancesInstance;
  BSGFxShaderFXTarget ResistanceBracketsInstance;
  char pad13a8[0x15b4 - 0x13a8];
  float fTargetSelectTimer;
  char pad15b8[0x15cf - 0x15b8];
  bool bMeleeAttacking;
};
}  // namespace VATSMenuPrivate
extern unsigned BSTArray_Add_FXPartInfo(void* self, VATSMenuPrivate::VatsMenuObj::FXPartInfo* aP0);
extern void BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(void* arMovieClips, float alpha);

using namespace VATSMenuPrivate;

// src: PC_PDB_2019 0x140bdacb0
void VatsMenuObj::SelectTarget(unsigned auiTargetIndex) {
  if (auiTargetIndex < TargetsByHeadingA.size && auiTargetIndex != uiHeadingTargetIndex) {
    uiHeadingTargetIndex = auiTargetIndex;
    uiSelectedPartIndex = 0xffffffff;
    fTargetSelectTimer = 0.0f;
    Scaleform::GFx::Value selectedPartIndex(uiSelectedPartIndex);
    Invoke("SetSelectedPart", 0, &selectedPartIndex, 1);
    NiPointer<TESObjectREFR> sptarget;
    GetCurrentTarget(sptarget);
    CollectTargetableParts();
    // Not in the PDB's local list: the keyword test is read twice in the listing from one callee-saved byte.
    const bool bHidden =
        sptarget &&
        reinterpret_cast<IKeywordFormBaseCalls*>(static_cast<IKeywordFormBase*>(sptarget.m_pObject))
            ->HasKeyword(VATSRestrictedTarget_DO_pForm, 0);
    Actor* ptargetActor =
        sptarget ? (sptarget->cFormType == 0x41 ? static_cast<Actor*>(sptarget.m_pObject) : 0) : 0;
    if (!bHidden) {
      Scaleform::GFx::Value gfxpartInfosA;
      BSGFxObject_GetMember_Scaleform(this, "PartInfos", &gfxpartInfosA);
      for (PartInfo& part : TargetBodyPartsA) {
        FXPartInfo::PartInfoInit partInit;
        BSFixedStringCS_operator_shl(&partInit.SymbolName, "PartInfo");
        partInit.InitDisplayInfo.SetVisible(false);
        BGSBodyPart* pBodyPart = part.pBodyPart;
        if (bMeleeAttacking || !ptargetActor)
          BSFixedString_operator_shl(&partInit.Name, TESObjectREFR_GetDisplayFullName(sptarget));
        else if (pBodyPart)
          BSFixedString_operator_shl(&partInit.Name,
                        BGSLocalizedString_QString(reinterpret_cast<const BGSLocalizedString*>(pBodyPart->PartName)));
        float fPercent = 1.0f;
        ActorValueInfo* pValue = pBodyPart ? pBodyPart->QActorValue() : 0;
        if (IsConditionValue(pValue) && ptargetActor)
          fPercent = Actor_GetActorValuePercentage(ptargetActor, *pValue);
        partInit.fHealthPercent = fPercent;
        partInit.bCrippled = pBodyPart && ((pBodyPart->eType & 0xfa) || pBodyPart->eType == 4);
        BSTArray_Add_FXPartInfo(&FXPartsA, new FXPartInfo(*this, partInit));
        gfxpartInfosA.PushBack(FXPartsA.back()->QValue());
      }
    }
    // The handle is the by-value result of GetHandle (see TESObjectREFR_GetHandle above); the event is unnamed in the PDB.
    ObjectRefHandle hTarget;
    VATSCommandTargetEvent event(*TESObjectREFR_GetHandle(sptarget, &hTarget));
    BSTEventSource_VATSCommandTargetEvent_Notify(GetVATSCommandTargetEventSource()->Source, event);
    if (TargetBodyPartsA.size)
      SelectPart(0);
    BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(&FXPartsA, !bHidden ? 100.0f : 0.0f);
    Scaleform::GFx::Value targetInfoArray;
    Scaleform::GFx::Value targetInfoDisplayObject;
    if (VATSWeakSpotPerk_pForm && BSGFxObject_GetMember_Scaleform(this, "ResistanceData", &targetInfoArray) && targetInfoArray.IsArray() &&
        BSGFxObject_GetMember_Scaleform(this, "ResistancesInstance", &targetInfoDisplayObject) &&
        targetInfoDisplayObject.IsDisplayObject()) {
      targetInfoArray.ClearElements();
      Scaleform::GFx::Value resistancesVisible;
      if (ptargetActor && Actor_GetPerkRank(pPlayer_2, VATSWeakSpotPerk_pForm)) {
        bool bHostile = Actor_GetHostileToActor(ptargetActor, pPlayer_2);
        ResistancesInstance.SetToHUDColor(bHostile);
        ResistanceBracketsInstance.SetToHUDColor(bHostile);
        resistancesVisible.SetBoolean(true);
        Scaleform::GFx::Value targetLevel(static_cast<unsigned>(Actor_GetLevel(ptargetActor)));
        Invoke("SetTargetLevel", 0, &targetLevel, 1);
        unsigned uiCount = InventoryUserUIUtils_GetNumResistances() + 1;
        BSScrapArray<TargetResistance> resistances(uiCount);
        for (TargetResistance& rResistance : resistances)
          rResistance = TargetResistance();
        BSScrapArray<unsigned> resistanceOrderToType;
        resistanceOrderToType.Reserve(uiCount);
        // The closure of the game's lambda: three captures by reference, in this order in the listing.
        ResistanceCollector collector = {&resistanceOrderToType, &resistances, &ptargetActor};
        InventoryUserUIUtils_ForEachResistance_lambda_dee02a39(&collector);
        for (unsigned uiType : resistanceOrderToType) {
          const TargetResistance& resistance = resistances[uiType];
          if (resistance.fValue != 0.0f || resistance.bImmune) {
            Scaleform::GFx::Value resistanceObj;
            Scaleform_GFx_Movie_CreateObject(spMovie, &resistanceObj, 0, 0, 0);
            resistanceObj.SetMember("text", Scaleform::GFx::Value(static_cast<int>(resistance.fValue)));
            resistanceObj.SetMember("damageType", Scaleform::GFx::Value(uiType));
            resistanceObj.SetMember("bImmune", Scaleform::GFx::Value(resistance.bImmune));
            targetInfoArray.PushBack(resistanceObj);
          }
        }
      } else {
        resistancesVisible.SetBoolean(false);
      }
      Invoke("SetResistancesVisible", 0, &resistancesVisible, 1);
      Invoke("UpdateTargetInfo", 0);
    }
    RefreshActions(true);
    UIUtils::PlayMenuSound("UIVATSSelectTarget");
    if (eStateIndex != 4 && GetCurrentTarget(sptarget))
      VATSCamera_Camera_ActivateState_LookAtCameraState(&Camera, VATSCamera::LookAtCameraState::Data(sptarget, SavedCameraState), 0.5f);
  }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_SelectTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
