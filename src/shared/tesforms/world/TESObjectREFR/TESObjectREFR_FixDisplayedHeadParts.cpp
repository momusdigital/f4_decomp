#include "Actor.h"
#include "AIProcess.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "SEX.h"
#include "TESObjectREFR.h"
#include "types/BSGeometrySegmentData.h"

class BGSBodyPart;
class BGSHeadPart;
class BSGeometry;
class ExtraDataList;
class NiNode;
class TESBoundObject;
class TESContainer;
class TESRace;

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class NiAVObject : public NiRefObject {
public:
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual NiNode *IsNode();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual BSGeometry *IsGeometry();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20();
  virtual void unresolved_vfunc_21();
  virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23();
  virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26();
  virtual void unresolved_vfunc_27();
  virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29();
  virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32();
  virtual void unresolved_vfunc_33();
  virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35();
  virtual void unresolved_vfunc_36();
  virtual void unresolved_vfunc_37();
  virtual void unresolved_vfunc_38();
  virtual void unresolved_vfunc_39();
  virtual void unresolved_vfunc_40();
  virtual void unresolved_vfunc_41();
  virtual void unresolved_vfunc_42();
  virtual void unresolved_vfunc_43();
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &kName);
};
class BSGeometry : public NiAVObject {
public:
  virtual void unresolved_vfunc_47();
  virtual void unresolved_vfunc_48();
  virtual void unresolved_vfunc_49();
  virtual void unresolved_vfunc_50();
  virtual void unresolved_vfunc_51();
  virtual void unresolved_vfunc_52();
  virtual void unresolved_vfunc_53();
  virtual void unresolved_vfunc_54();
  virtual void unresolved_vfunc_55();
  virtual void unresolved_vfunc_56();
  virtual void unresolved_vfunc_57();
  virtual void unresolved_vfunc_58();
  virtual BSGeometrySegmentData *GetSegmentData() const;
};
template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  unsigned int GetSize() const { return m_usSize; }
  T &GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
  NiAVObject *GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }
  char pad10[0x110];
  NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};
class BSFaceGenNiNode : public NiNode {};

class BSUtilities {
public:
  static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph,
                                     bool abDefer);
};

template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *apItem) : pItem(apItem) {}
  T &operator*() const { return *pItem; }
  BSTArrayIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &aRhs) const { return pItem != aRhs.pItem; }
  T *pItem;
};
typedef BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> HeadPartArray;
template <class Functor>
static __forceinline BSContainer::ForEachResult ForEach(HeadPartArray &parts, Functor &arFunctor) {
  BGSHeadPart **first = parts.size == 0 ? 0 : static_cast<BGSHeadPart **>(parts.data);
  BGSHeadPart **last = parts.size == 0 ? 0 : static_cast<BGSHeadPart **>(parts.data) + parts.size;
  for (BSTArrayIterator<BGSHeadPart *> it = first, itEnd = last; it != itEnd; ++it) {
    if (arFunctor(*it) != BSContainer::Continue)
      return BSContainer::Stop;
  }
  return BSContainer::Continue;
}


class TESBoundObject : public TESForm {
public:
  int GetFormType() const { return cFormType; }
};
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

enum BIPED_OBJECT {};
static inline unsigned int BipedObjectMask(BIPED_OBJECT aeObject) {
  unsigned int uiMask = 0;
  if (static_cast<unsigned int>(aeObject) <= 31)
    uiMask = 1 << aeObject;
  return uiMask;
}

class BGSHeadPart : public TESForm {
public:
  enum HeadPartType { kHair = 3, kFacialHair = 4, kHeadRear = 7 };
  char pad20[0x58];
  HeadPartArray ExtraParts;
  char pad90[0xe0];
  BSFixedString FormEditorID;
};
namespace HeadPart {
void HideShowHair(NiAVObject *apObj, unsigned int auiObjectNumber, bool abHide);
class HideHeadPartFunctor {
public:
  HideHeadPartFunctor(NiAVObject *apFaceNode, unsigned int auiObjectNumber, bool abHide)
      : pFaceNode(apFaceNode), uiObjectNumber(auiObjectNumber), bHide(abHide) {}
  BSContainer::ForEachResult operator()(BGSHeadPart *apPart) const;
  NiAVObject *pFaceNode;
  unsigned int uiObjectNumber;
  bool bHide;
};
} // namespace HeadPart

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kHead = 1 };
}
class BGSBodyPart {
public:
  static void HideShowMeatcap(NiAVObject *apObj, unsigned int aiShowIndex, unsigned int aiShowSubindex,
                              bool abDisableOthers, bool abRecurse);
  char pad0[0x120];
  unsigned char cMeatcapIndex;
};
class BGSBodyPartData {
public:
  BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
};

struct RACE_DATA {
  char pad0[0x20];
  int iFlags;
  char pad24[0xc];
  BIPED_OBJECT eHeadObject;
  BIPED_OBJECT eHairObject;
  BIPED_OBJECT eBeardObject;
};
class TESRace : public TESForm {
public:
  BGSHeadPart *GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
  BGSBodyPartData *GetBodyPartData() const;
  bool QFaceGenHead() const { return ((static_cast<unsigned int>(Data.iFlags) >> 1) & 1) != 0; }
  char pad20[0x160];
  RACE_DATA Data;
};
class TESRaceForm : public BaseFormComponent {
public:
  TESRace *pFormRace;
};
class TESActorBase : public TESBoundObject {
public:
  char pad20[0x190];
};
class TESNPC : public TESActorBase, public TESRaceForm {
public:
  BGSHeadPart *GetHeadPart(BGSHeadPart::HeadPartType aeType);
  // Calls use the non-const NPC entry point shared with TESActorBase.
  SEX GetSex();
};

// The process queries take the process pointer as their first argument.
extern BSFaceGenNiNode *AIProcess_GetFaceSkinnedNode(AIProcess *self);
extern unsigned short AIProcess_GetAll3DUpdateFlags(const AIProcess *self);
extern bool AIProcess_QUpdateEditorDeadActorModel(const AIProcess *self);

class ExtraDismemberedLimbs {
public:
  char pad0[0x1a];
  bool bStartHeadHidden : 1;
  bool bEaten : 1;
};
// The extra list is the receiver of the dismemberment query.
extern ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *self);
// The component query always requests the container and passes it directly to the visitor.
extern TESContainer *TESForm_GetFormComponent_2(TESForm *self, unsigned int auiComponentType);

struct LOADED_REF_DATA {
  void *pHandleList;
  NiPointer<NiAVObject> m_spData3D;
};

extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern BSFixedString FixedStrings_strRaceHeadSkinned;

template <class Functor> struct ContainerObjectFunctor {
  BGSInventoryItem *pScratchItem;
  Functor *pFunctor;
};
struct FilledSlotsVisitor {
  FilledSlotsVisitor() : uiFilledSlots(0) {}
  BSContainer::ForEachResult operator()(BGSInventoryItem &arItem) {
    if (arItem.pObject && arItem.IsEquipped(0)) {
      TESBoundObject *pObject = arItem.pObject;
      switch (pObject->GetFormType()) {
      case 0x22:
      case 0x2b:
      case 0x2c:
        break;
      default:
        uiFilledSlots |= pObject->GetFilledSlots();
        break;
      }
    }
    return BSContainer::Continue;
  }
  unsigned int uiFilledSlots;
};
extern void TESContainer_ForEachContainerObject_lambda_6f174649(TESContainer *self, const ContainerObjectFunctor<FilledSlotsVisitor> &arFunctor);

static inline AIProcess *GetCurrentProcess(const Actor *actor) { return actor->pCurrentProcess; }
static inline NiAVObject *Get3D(const TESObjectREFR *self) {
  if (self == TESObjectREFR_pBackgroundLoadingRef)
    return TESObjectREFR_pBackgroundLoading3D;
  if (self->pLoadedData)
    return self->pLoadedData->m_spData3D;
  return 0;
}
static inline TESContainer *HasContainer(const TESObjectREFR *self) {
  TESBoundObject *base = self->data.pObjectReference;
  return base ? TESForm_GetFormComponent_2(base, 'TNCC') : 0;
}
template <class Functor> static __forceinline void ForEachInventoryItem(TESObjectREFR *self, Functor &arFunctor) {
  BGSInventoryList *pList = self->pInventoryList;
  if (pList) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(pList->RWLock);
    for (BGSInventoryItemIterator it = pList->begin(), itEnd = pList->end(); it != itEnd; ++it) {
      if (arFunctor(*it) != BSContainer::Continue)
        break;
    }
  } else {
    TESContainer *pContainer = HasContainer(self);
    if (pContainer) {
      ContainerObjectFunctor<Functor> functor = {&BGSInventoryItem::GetScratchItem(), &arFunctor};
      TESContainer_ForEachContainerObject_lambda_6f174649(pContainer, functor);
    }
  }
}

static inline BSContainer::ForEachResult EnableSegments(NiAVObject *pChild) {
  if (pChild) {
    BSGeometry *pGeometry = pChild->IsGeometry();
    if (pGeometry) {
      BSGeometrySegmentData *pSegments = pGeometry->GetSegmentData();
      if (pSegments)
        pSegments->EnableAllSegments();
    }
  }
  return BSContainer::Continue;
}
// TESObjectREFR::FixDisplayedHeadParts uses the reference in the first argument register.
// src: PC_PDB_2019 0x1403fecb0
void FixDisplayedHeadParts(TESObjectREFR *self, BSFaceGenNiNode *apFaceNode, bool abAllowDismembered,
                           bool abEnableAllSegments) {
  TESBoundObject *pBase = self->data.pObjectReference;
  if (!pBase)
    return;
  TESNPC *pNPC;
  TESRace *pRace;
  if (pBase->cFormType == 0x2d) {
    pNPC = static_cast<TESNPC *>(pBase);
    pRace = pNPC->pFormRace;
  } else {
    pNPC = 0;
    pRace = 0;
  }
  NiAVObject *p3D = Get3D(self);
  if (!p3D || !pRace)
    return;
  NiAVObject *pFaceGeometry = 0;
  if (apFaceNode)
    pFaceGeometry = apFaceNode->GetObjectByName(FixedStrings_strRaceHeadSkinned);
  if (!pFaceGeometry) {
    bool bFaceNodeReady = false;
    Actor *pActor = self->cFormType == 0x41 ? static_cast<Actor *>(self) : 0;
    AIProcess *pProcess = pActor ? GetCurrentProcess(pActor) : 0;
    if (pProcess) {
      BSFaceGenNiNode *pSkinnedNode = AIProcess_GetFaceSkinnedNode(pProcess);
      if (pSkinnedNode)
        pFaceGeometry = pSkinnedNode->GetObjectByName(FixedStrings_strRaceHeadSkinned);
      bFaceNodeReady = !(AIProcess_GetAll3DUpdateFlags(pProcess) & 0xc) && !AIProcess_QUpdateEditorDeadActorModel(pProcess);
    }
    if (!pFaceGeometry) {
      if (!pRace->QFaceGenHead() || bFaceNodeReady)
        return;
      pFaceGeometry = BSUtilities::GetObjectByName(p3D, FixedStrings_strRaceHeadSkinned, true, true);
      if (!pFaceGeometry)
        return;
    }
  }
  bool bHeadEaten = false;
  if (!abAllowDismembered) {
    ExtraDismemberedLimbs *pDismembered = ExtraDataList_GetDismembermentExtra(self->spExtraList.pPtr);
    if (pDismembered)
      bHeadEaten = pDismembered->bEaten;
  }
  if (bHeadEaten)
    return;
  FilledSlotsVisitor visitor;
  ForEachInventoryItem(self, visitor);
  unsigned int uiFilledSlots = visitor.uiFilledSlots;
  if (visitor.uiFilledSlots & BipedObjectMask(pRace->Data.eHeadObject)) {
    pFaceGeometry->SetAppCulled(true);
    return;
  }
  pFaceGeometry->SetAppCulled(false);
  if (abEnableAllSegments) {
    NiNode *pFaceNode = pFaceGeometry->IsNode();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < pFaceNode->GetArrayCount(); ++i) {
      NiAVObject *pChild = pFaceNode->GetAt(i);
      eResult = EnableSegments(pChild);
    }
  }
  BGSHeadPart *pHair = pNPC->GetHeadPart(BGSHeadPart::kHair);
  if (!pHair)
    pHair = pRace->GetDefaultHeadPart(pNPC->GetSex(), BGSHeadPart::kHair);
  if (pHair) {
    NiAVObject *pHairObject = BSUtilities::GetObjectByName(pFaceGeometry, pHair->FormEditorID, true, true);
    unsigned int uiHairObject = pRace->Data.eHairObject;
    bool bHideHair = (uiFilledSlots & BipedObjectMask(static_cast<BIPED_OBJECT>(uiHairObject))) != 0;
    HeadPart::HideShowHair(pHairObject, uiHairObject, bHideHair);
    HeadPart::HideHeadPartFunctor doHideHairPart(pFaceGeometry, uiHairObject, bHideHair);
    ForEach(pHair->ExtraParts, doHideHairPart);
    unsigned int uiHairSidesObject = uiHairObject + 1;
    bool bHideHairSides = (uiFilledSlots & BipedObjectMask(static_cast<BIPED_OBJECT>(uiHairSidesObject))) != 0;
    HeadPart::HideShowHair(pHairObject, uiHairSidesObject, bHideHairSides);
    HeadPart::HideHeadPartFunctor doHideHairSidesPart(pFaceGeometry, uiHairSidesObject, bHideHairSides);
    ForEach(pHair->ExtraParts, doHideHairSidesPart);
  }
  BGSHeadPart *pFacialHair = pNPC->GetHeadPart(BGSHeadPart::kFacialHair);
  if (!pFacialHair)
    pFacialHair = pRace->GetDefaultHeadPart(pNPC->GetSex(), BGSHeadPart::kFacialHair);
  if (pFacialHair) {
    NiAVObject *pFacialHairObject = BSUtilities::GetObjectByName(pFaceGeometry, pFacialHair->FormEditorID, true, true);
    unsigned int uiBeardObject = pRace->Data.eBeardObject;
    bool bHideBeard = (uiFilledSlots & BipedObjectMask(static_cast<BIPED_OBJECT>(uiBeardObject))) != 0;
    HeadPart::HideShowHair(pFacialHairObject, uiBeardObject, bHideBeard);
    HeadPart::HideHeadPartFunctor doHideHairPart(pFaceGeometry, uiBeardObject, bHideBeard);
    ForEach(pFacialHair->ExtraParts, doHideHairPart);
  }
  BGSHeadPart *pHeadRear = pNPC->GetHeadPart(BGSHeadPart::kHeadRear);
  if (pHeadRear) {
    NiAVObject *pHeadRearObject = BSUtilities::GetObjectByName(p3D, pHeadRear->FormEditorID, true, true);
    BGSBodyPartData *pBodyPartData = pNPC->pFormRace->GetBodyPartData();
    BGSBodyPart *pHeadPart = pBodyPartData ? pBodyPartData->GetBodyPart(BGSBodyPartDefs::kHead) : 0;
    if (pHeadRearObject && pHeadPart)
      BGSBodyPart::HideShowMeatcap(pHeadRearObject, pHeadPart->cMeatcapIndex, 0, true, false);
  }
}
