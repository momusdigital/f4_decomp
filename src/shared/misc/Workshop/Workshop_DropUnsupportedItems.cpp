#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Workshop_PlacementItemData.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include <float.h>
#include "BSScrapArray.h"
#include "Actor.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/BGSLocationRefType.h"
#include "types/Projectile.h"
#include "types/BaseExtraList.h"
#include "types/BGSKeyword.h"
#include "types/bhkIWorldStepListener.h"
#include "types/hkbnpPhysicsInterface.h"
#include "enums/ITEM_REMOVE_REASON.h"

class TESBoundObject : public TESForm {};
// The primary reference table calls Get3D at slot 140 and IsProjectile at slot 181.
struct ReferenceMethods {
  void *referenceMethods[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *otherMethods[40];
  const Projectile *(*IsProjectile)(const TESObjectREFR *);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class I> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    RefrPtr;
// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// GetHandle receives the return buffer after the object and returns its address.
extern ObjectRefHandle &TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectRefHandle &result);
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern BGSKeyword *Workshop_WorkshopContainerLinkKeyword_pForm, *Workshop_WorkshopItemKeyword_pForm;
extern bool Workshop_PerformBedChecksG;
extern const char *Workshop_sWorkshopContainerContentsTransferred_uValue_str, *Workshop_sWorkshopItemStored_uValue_str;
extern bool TESContainer_ContainerCanHoldForm(class TESForm const *apForm);
extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self);
extern class BSExtraData *TESObjectREFR_GetExtraData(TESObjectREFR const *self, unsigned char aType);
extern void Workshop_ExtraData_AddDeletedItem_TESObjectREFR(Workshop::ExtraData *self, class TESObjectREFR const &arRefr);
extern void UIUtils_PlayMenuSound_char(char const *apSoundNameA);
namespace Workshop {
void FinishDestroyItem(const Workshop::ContextData &arContext, RefrPtr &arspRefr,
                       bool aRemovingAttachedWire);
}
extern class TESObjectREFR *TESObjectREFR_GetLinkedRef(TESObjectREFR const *self, class BGSKeyword *apKeyword);
extern int TESObjectREFR_GetInventoryCount(TESObjectREFR const *self, bool abPlayableCount, bool abEquippedCount);
extern bool Workshop_IsMannequin(class TESObjectREFR const *apItem);
extern void TESObjectREFR_RemoveAllItems(TESObjectREFR *self, class TESObjectREFR *apOtherContainer,
                          ITEM_REMOVE_REASON aeReason);
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA, bool abThrottle,
                          bool abWarning);
extern void Workshop_RefillSharedWorkshopContainer();
extern short ExtraDataList_GetCount(ExtraDataList const *self);
extern void TESObjectREFR_AddReferenceItem(TESObjectREFR *self, class TESObjectREFR *apObject, int aiNumber);
extern bool Workshop_IsWorkshopItem(class TESObjectREFR const &arRefr);
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, class TESObjectREFR *apRef, class BGSKeyword *apKeyword);
extern class BGSLocationRefType *TESObjectREFR_GetBaseLocationRefType(TESObjectREFR const *self);
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern void BGSLocation_AddNewSpecialRef(BGSLocation *self, class TESObjectREFR *apRef,
                          class BGSLocationRefType *apLRT);
extern class ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern bool PowerUtils_ItemRadiatesPower(class TESObjectREFR const &arRefr);
extern bool PowerUtils_ItemGeneratesPower(class TESObjectREFR const &arRefr);
extern void Workshop_CalculatePowerRating(class TESObjectREFR const &arWorkshop);
extern void Workshop_RecalculateResources(class TESObjectREFR &arWorkshop);
namespace Workshop {
struct ItemDestroyedEvent;
}
extern BSTEventSource<Workshop::ItemDestroyedEvent> &Workshop_QSource_Workshop_ItemDestroyedEvent();
extern void BSTEventSource_Workshop_ItemDestroyedEvent_Notify(BSTEventSource<Workshop::ItemDestroyedEvent> *self,
                          const Workshop::ItemDestroyedEvent &arEvent);
extern void Workshop_Budget_RemoveObject(class TESObjectREFR &arObject);
extern void Workshop_DeleteWorkshopItem(class TESObjectREFR *apRefr);

static inline float GetRequiredPower(TESObjectREFR *ref) {
  ActorValue &av = BSTSingletonImplicit_ActorValue_QInstance();
  return ref->GetBaseActorValue(*av.pPOWER_REQUIRED);
}
namespace Workshop {

struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spObjectDestroyed;
  ItemDestroyedEvent(TESObjectREFR *workshop, TESObjectREFR *item)
      : spWorkshop(workshop), spObjectDestroyed(item) {}
};
// @f4-second-body 0x140207b10
void DestroyItem(const ContextData &arContext, RefrPtr &arspRefr, bool aPreExisting,
                 bool aRemovingAttachedWire, bool aBatch) {
  TESObjectREFR *ref = arspRefr;
  if (!ref)
    return;
  const bool notProjectile = !(*reinterpret_cast<ReferenceMethods **>(ref))->IsProjectile(ref);
  const bool canStore = TESContainer_ContainerCanHoldForm(ref->data.pObjectReference) && notProjectile;
  NiPointer<TESObjectREFR> spworkshop;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
  const bool spline = TESObjectREFR_IsSpline(arspRefr);
  if (aPreExisting && !canStore && !spline && spworkshop) {
    BSExtraData *data = TESObjectREFR_GetExtraData(spworkshop, 191);
    if (data) {
      Workshop_PerformBedChecksG = true;
      Workshop_ExtraData_AddDeletedItem_TESObjectREFR(static_cast<ExtraData *>(data), *arspRefr);
      if (!aBatch)
        UIUtils_PlayMenuSound_char("UIWorkshopModeItemStore");
    }
  }
  FinishDestroyItem(arContext, arspRefr, aRemovingAttachedWire);
  NiPointer<TESObjectREFR> spworkshopContainer;
  if (spworkshop) {
    if (spworkshop->data.pObjectReference->cFormType == 31) {
      ObjectRefHandle handle;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(TESObjectREFR_GetHandle(spworkshop, handle), spworkshopContainer);
    } else
      spworkshopContainer = TESObjectREFR_GetLinkedRef(spworkshop, Workshop_WorkshopContainerLinkKeyword_pForm);
    if (spworkshopContainer) {
      Actor *actor = arspRefr->cFormType == 65 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(arspRefr)) : nullptr;
      if (aPreExisting) {
        if (TESObjectREFR_GetInventoryCount(arspRefr, true, false) > 0 &&
            (!actor || Workshop_IsMannequin(arspRefr))) {
          TESObjectREFR_RemoveAllItems(arspRefr, spworkshopContainer,
                        IRR_NONE);
          if (!aBatch && Workshop_sWorkshopContainerContentsTransferred_uValue_str && *Workshop_sWorkshopContainerContentsTransferred_uValue_str)
            SendHUDMessage_ShowHUDMessage(Workshop_sWorkshopContainerContentsTransferred_uValue_str, 0, true, true);
          Workshop_RefillSharedWorkshopContainer();
        } else if (canStore) {
          ExtraDataList *extra = arspRefr->spExtraList.pPtr;
          const short count = ExtraDataList_GetCount(extra);
          TESObjectREFR_AddReferenceItem(spworkshop, arspRefr, count);
          if (!aBatch && Workshop_sWorkshopItemStored_uValue_str && *Workshop_sWorkshopItemStored_uValue_str)
            SendHUDMessage_ShowHUDMessage(Workshop_sWorkshopItemStored_uValue_str, 0, true, true);
          Workshop_RefillSharedWorkshopContainer();
        }
      }
    }
  }
  if (Workshop_IsWorkshopItem(*arspRefr)) {
    TESObjectREFR *item = arspRefr;
    TESObjectREFR_SetLinkedRef(item, 0, Workshop_WorkshopItemKeyword_pForm);
    if (spworkshop && TESObjectREFR_GetBaseLocationRefType(item))
      BGSLocation_AddNewSpecialRef(TESObjectREFR_GetCurrentLocation(spworkshop), item, 0);
  }
  if (aPreExisting) {
    if (spworkshop &&
        (TESObjectREFR_IsSpline(arspRefr) || GetRequiredPower(arspRefr) > 0 ||
         PowerUtils_ItemRadiatesPower(*arspRefr) || PowerUtils_ItemGeneratesPower(*arspRefr))) {
      Workshop_CalculatePowerRating(*spworkshop);
      Workshop_RecalculateResources(*spworkshop);
    }
    {
      ItemDestroyedEvent event(spworkshop, arspRefr);
      BSTEventSource_Workshop_ItemDestroyedEvent_Notify(&Workshop_QSource_Workshop_ItemDestroyedEvent(), event);
    }
    Workshop_Budget_RemoveObject(*arspRefr);
  }
  Workshop_DeleteWorkshopItem(arspRefr);
}
} // namespace Workshop

extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *, const NiPoint3 &);
extern bool TESObjectREFR_CanBeMoved(TESObjectREFR *);
extern void TESForm_SetInGameFormFlags(TESForm *, unsigned short, bool);
class hknpBSWorld;
struct LOADED_REF_DATA {
  void *HandleList;
  NiPointer<NiAVObject> m_spData3D;
  class TESWaterForm *pCurrentWaterType;
  float fRelevantWaterHeight, fCachedRadius;
  unsigned short iFlags;
  short iUnderwaterCount;
  bool QActive() const { return (iFlags & 1) != 0; }
};
static inline bool Is3DActive(const TESObjectREFR &ref) {
  if (ref.pLoadedData)
    return ref.pLoadedData->QActive();
  return false;
}
struct KeywordMethods {
  void *destructor;
  bool (*HasKeyword)(IKeywordFormBase *, BGSKeyword *, void *);
};
// The keyword interface takes its owner and two arguments at slot one.
static inline bool HasKeyword(IKeywordFormBase *owner, BGSKeyword *keyword) {
  return (*reinterpret_cast<KeywordMethods **>(owner))->HasKeyword(owner, keyword, 0);
}
extern unsigned BSUntypedPointerHandle_21_5_hNull;

extern BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);

struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &r) : lock(&r) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraDataList {
public:
  unsigned int uiRefCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  __forceinline BSExtraData *Get(unsigned char type) {
    ReadGuard read(ExtraRWLock);
    return BaseExtraList_GetExtraData(&ExtraData, type);
  }
};

class hkTaskQueue;
class bhkWorld : public NiRefObject {
public:
  hkRefPtr<hkTaskQueue> spTaskQueue;
  BSTArray<bhkIWorldStepListener *, BSTArrayHeapAllocator> StepListenerA;
  hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
  BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
  hkVector4f Origin;
  hkRefPtr<hknpBSWorld> spWorldNP;
};

extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern TESObjectREFR *ExtraDataList_GetLinkedRefChild(ExtraDataList *self, BGSKeyword *apKeyword,
                                    TESObjectREFR *apFindAfter);
extern void DeferredDeleter_Add_BSPointerHandle(const ObjectRefHandle &ahRef);
extern bool bhkWorld_RemoveObjects(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void SplineUtils_DisconnectSpline(TESObjectREFR &arSpline);
extern void Workshop_ClearSnappedPowerConnections(TESObjectREFR &arItem);

extern ObjectRefHandle Workshop_hLastPlacedSplineMarker;
extern ObjectRefHandle Workshop_hCurrentPowerConnection;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern unsigned Workshop_LastPlacedSplineConnectionType;
extern unsigned Workshop_CurrentPowerConnectionType;
extern unsigned Workshop_FirstPowerConnectionType;
extern BGSKeyword *PowerUtils_PowerConnectionKeyword_pForm;
extern BGSKeyword *WorkshopStackedItemParentObject_pForm;
extern TESForm *WorkshopAcousticSpaceKeyword_DO_pForm;

__forceinline bool IsPowerRelated(TESObjectREFR &arRefr) {
  ActorValueInfo &rInfo = *BSTSingletonImplicit_ActorValue_QInstance().pWORKSHOP_POWER_CONNECTION;
  return arRefr.GetActorValue(rInfo) != 0.0f || HasKeyword(&arRefr, PowerUtils_PowerConnectionKeyword_pForm);
}

__forceinline void RemoveLinkedChild(TESObjectREFR &arRefr) {
  BGSKeyword *pKeyword =
      WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4 ? static_cast<BGSKeyword *>(WorkshopAcousticSpaceKeyword_DO_pForm) : 0;
  if (pKeyword) {
    TESObjectREFR *pchild = ExtraDataList_GetLinkedRefChild(arRefr.spExtraList.pPtr, pKeyword, 0);
    if (pchild) {
      TESObjectREFR_SetLinkedRef(pchild, 0, pKeyword);
      ObjectRefHandle hchild;
      DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(pchild, hchild));
    }
  }
}

extern void Workshop_ExtraData_RemoveItem(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void Workshop_ExtraData_RemoveConnection(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1,
                          TESObjectREFR *apConnectionRefr, bool abUpdatePowerOnRemoval);
extern void PowerUtils_EnableSparks(bool abEnable, Workshop::ContextData const &arContext);
struct SplineLinks {
  ObjectRefHandle &endpoint1;
  unsigned &linkType1;
  ObjectRefHandle &endpoint2;
  unsigned &linkType2;
};
// The visitor holds both handles and both link types by reference.
extern void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList *, SplineLinks &);

__forceinline void GatherSplineLinks(ExtraDataList *apList, ObjectRefHandle &arEndpoint1,
                                     unsigned &arLinkType1, ObjectRefHandle &arEndpoint2,
                                     unsigned &arLinkType2) {
  SplineLinks gatherWiresFunc = {arEndpoint1, arLinkType1, arEndpoint2, arLinkType2};
  ExtraDataList_ForEachPowerLink_lambda_f072903c(apList, gatherWiresFunc);
}
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  ArrayIterator(const ArrayIterator &rhs) : current(rhs.current) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
};
namespace SplineUtils {
class GatherDirectlyConnectedSplines : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~GatherDirectlyConnectedSplines() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  bool empty() const { return size == 0; }
  ArrayIterator<ObjectRefHandle> begin() const {
    return empty() ? 0 : static_cast<ObjectRefHandle *>(data);
  }
  ArrayIterator<ObjectRefHandle> end() const {
    return empty() ? 0 : static_cast<ObjectRefHandle *>(data) + size;
  }
};
} // namespace SplineUtils
// The iterator reads the connected handles from the visitor after the call.
extern void ExtraDataList_ForEachPowerLink(ExtraDataList *self, SplineUtils::GatherDirectlyConnectedSplines &arFunc);

struct ContextPowerLinks {
  const Workshop::ContextData *&context;
  unsigned &count;
};
// The power link callback receives the keyword after its capture record.
extern void ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(ExtraDataList *self, ContextPowerLinks &arFunc, BGSKeyword *apKeyword);
__forceinline void NotifyPowerLinks(const Workshop::ContextData &arContext, TESObjectREFR *apRefr,
                                    BGSKeyword *apKeyword) {
  const Workshop::ContextData *pContext = &arContext;
  __declspec(align(8)) unsigned uiCount = 0;
  if (apRefr && apKeyword) {
    ContextPowerLinks powerLinks = {pContext, uiCount};
    ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(apRefr->spExtraList.pPtr, powerLinks, apKeyword);
  }
}
struct AabbVisitor {
  hkAabb &aabb;
};
// The visitor writes the bounds through its only captured reference.
extern void BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(NiAVObject *apObject, AabbVisitor &arVisit);
// The world held by the physics wrapper is passed directly as the base world.
extern void hknpWorld_activateBodiesInAabb_hkAabb(hknpBSWorld *self, hkAabb const &aabb);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

namespace Workshop {
// @f4-second-body 0x140207eb0
void FinishDestroyItem(const ContextData &arContext, RefrPtr &arspRefr,
                                 bool aRemovingAttachedWire) {
  if (arspRefr) {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    ExtraData *pWorkshopExtra =
        spworkshop ? reinterpret_cast<ExtraData *>(spworkshop->spExtraList.pPtr->Get(0xbf))
                             : 0;
    bool bSpline = TESObjectREFR_IsSpline(arspRefr);
    if ((*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr) &&
        arspRefr->pParentCell && Workshop_IsWorkshopItem(*arspRefr) && pWorkshopExtra && !bSpline) {
      Workshop_ExtraData_RemoveItem(pWorkshopExtra, *arspRefr);
    } else if (bSpline) {
      NiPointer<TESObjectREFR> spwire;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hLastPlacedSplineMarker, spwire);
      if (spwire) {
        ObjectRefHandle invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
        Workshop_LastPlacedSplineConnectionType = 0;
        Workshop_FirstPowerConnectionType = 0;
        Workshop_CurrentPowerConnectionType = 0;
        Workshop_hLastPlacedSplineMarker = invalid;
        Workshop_hFirstPowerConnection = invalid;
        Workshop_hCurrentPowerConnection = invalid;
        PowerUtils_EnableSparks(false, arContext);
      }
      if (!aRemovingAttachedWire) {
        unsigned linkType1 = 0;
        unsigned linkType2 = 0;
        ObjectRefHandle hendpoint2;
        ObjectRefHandle hendpoint1;
        hendpoint2.iBits = BSUntypedPointerHandle_21_5_hNull;
        hendpoint1.iBits = BSUntypedPointerHandle_21_5_hNull;
        GatherSplineLinks(arspRefr->spExtraList.pPtr, hendpoint1, linkType1, hendpoint2, linkType2);
        SplineUtils_DisconnectSpline(*arspRefr);
        NiPointer<TESObjectREFR> spendPoint1;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hendpoint1, spendPoint1);
        NiPointer<TESObjectREFR> spendPoint2;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hendpoint2, spendPoint2);
        if (pWorkshopExtra && spendPoint1 && spendPoint2)
          Workshop_ExtraData_RemoveConnection(pWorkshopExtra, *spendPoint1, *spendPoint2,
                        arspRefr, true);
      } else {
        SplineUtils_DisconnectSpline(*arspRefr);
      }
      bhkWorld_RemoveObjects(
          (*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr), true,
          true);
    }
    if (IsPowerRelated(*arspRefr)) {
      SplineUtils::GatherDirectlyConnectedSplines handles;
      ExtraDataList_ForEachPowerLink(arspRefr->spExtraList.pPtr, handles);
      ArrayIterator<ObjectRefHandle> it = handles.begin();
      ArrayIterator<ObjectRefHandle> *pIt = &it;
      for (ArrayIterator<ObjectRefHandle> itEnd = handles.end(); *pIt != itEnd; ++*pIt) {
        ObjectRefHandle hspline = **pIt;
        RefrPtr spspline;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hspline, spspline);
        if (spspline)
          Workshop::DestroyItem(arContext, spspline, true, true, true);
      }
    }
    Workshop_ClearSnappedPowerConnections(*arspRefr);
    if (WorkshopStackedItemParentObject_pForm)
      TESObjectREFR_SetLinkedRef(arspRefr, 0, WorkshopStackedItemParentObject_pForm);
    NotifyPowerLinks(arContext, arspRefr, WorkshopStackedItemParentObject_pForm);
    RemoveLinkedChild(*arspRefr);
    TESObjectCELL *pCell;
    if (Is3DActive(*arspRefr) && (pCell = arspRefr->pParentCell) != 0) {
      bhkWorld *pbhkWorld = TESObjectCELL_GetbhkWorld(pCell);
      if (pbhkWorld && pbhkWorld->spWorldNP.val()) {
        hknpBSWorld *pWorld = pbhkWorld->spWorldNP.val();
        WorldLock lock(pWorld);
        hkAabb refrAabb;
        AabbVisitor visit = {refrAabb};
        BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(
            (*reinterpret_cast<ReferenceMethods **>(arspRefr.operator->()))->Get3D(arspRefr),
            visit);
        hknpWorld_activateBodiesInAabb_hkAabb(pWorld, refrAabb);
      }
    }
  }
}
} // namespace Workshop


template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *p;
  BSTArrayIterator(T *a) : p(a) {}
  bool operator!=(const BSTArrayIterator &o) const { return p != o.p; }
  BSTArrayIterator &operator++() {
    ++p;
    return *this;
  }
  T &operator*() const { return *p; }
};

template <class T> struct ItemArray : BSTArray<T, BSTArrayHeapAllocator> {
  BSTArrayIterator<T> begin() {
    T *first = static_cast<T *>(this->data);
    if (!this->size)
      first = 0;
    return first;
  }
  BSTArrayIterator<T> end() {
    T *finish = nullptr;
    if (this->size)
      finish = static_cast<T *>(this->data) + this->size;
    return finish;
  }
  void clear() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
template <class T> struct ScopedArray : ItemArray<T> {
  ~ScopedArray() { this->clear(); }
};
namespace Workshop {
static inline ObjectRefHandle EmptyHandle() {
  ObjectRefHandle h;
  h.iBits = 0;
  return h;
}
inline PlacementItemData::PlacementItemData(TESObjectREFR &ref) : hPlacementItem(EmptyHandle()) {
  spRecenterPoint.pPtr = 0;
  Set(ref);
}
struct GroundInfo {
  ScopedArray<TESObjectREFR *> SupportingRefsA;
  NiPoint3 ForwardClampPosWS;
  TESObjectREFR *pSettledRef, *pCeilingRef;
  float GroundHeight, GroundHeightAtCenter, CeilingHeight, DepthSunk, BoundHeight, BoundMaxZ;
  unsigned SettledBody, CeilingBody;
  bool SinkValid, IsGround, Unsupported, Intersects;
  GroundInfo()
      : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX),
        CeilingHeight(-FLT_MAX), DepthSunk(-FLT_MAX), BoundHeight(0), BoundMaxZ(0),
        SettledBody(0x7fffffff), CeilingBody(0x7fffffff), SinkValid(true), IsGround(false),
        Unsupported(false), Intersects(false) {}
};
} // namespace Workshop
extern BSSpinLock Workshop_UnsupportedItemsALock;
extern ItemArray<ObjectRefHandle> Workshop_DropUnsupportedItemsA, Workshop_UpdatePositionItemsA;
extern const char *Workshop_sWorkshopWallItemsStored_uValue_str;
namespace Workshop {
void GetGroundInfo(GroundInfo &, const PlacementItemData &, TESObjectREFR *, const NiTransform &,
                   const TESObjectREFR *, bool);
}
extern unsigned AddUnique_BSPointerHandle_TESObjectREFR(BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> &,
                              const ObjectRefHandle &);
namespace Workshop {
bool ItemCanBeMoved(TESObjectREFR &);
}
extern bool HasSnapPoints(const TESObjectREFR *);
namespace UIUtils {
void PlayMenuSound(const char *);
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}
namespace Workshop {
// src: PC_PDB_2019 0x14020fc00
void DropUnsupportedItems(const ContextData &arContext) {
  BSAutoLock<BSSpinLock> guard(Workshop_UnsupportedItemsALock);
  bool stored = false;
  for (ObjectRefHandle &h : Workshop_DropUnsupportedItemsA) {
    RefrPtr spitem;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(h, spitem);
    TESObjectREFR *item = spitem;
    if (!item)
      continue;
    PlacementItemData data(*item);
    if (!data.ForwardCast && !data.ClampUp && spitem->data.pObjectReference->cFormType != 0x29) {
      NiTransform itemTransform;
      itemTransform.m_fScale = 1.f;
      itemTransform.m_Translate = spitem->data.Location;
      itemTransform.m_Rotate.FromEulerAnglesZXY(spitem->data.Angle.z, 0, 0);
      itemTransform.m_fScale = 1;
      GroundInfo groundInfo;
      GetGroundInfo(groundInfo, data, item, itemTransform, item, true);
      NiPoint3 groundLoc = itemTransform.m_Translate;
      const float heightOnGround = groundInfo.GroundHeight;
      if (data.ClampUp) {
        if (groundLoc.z - data.ZOffset < heightOnGround)
          groundLoc.z = data.ZOffset + heightOnGround;
      } else if ((data.SinkDepth == 0 || !groundInfo.SinkValid) && heightOnGround > -FLT_MAX) {
        const float height = data.ZOffset + heightOnGround;
        if (!data.ForwardCast || groundLoc.z < height)
          groundLoc.z = height;
      }
      TESObjectREFR_SetLocationOnReference(item, groundLoc);
      ObjectRefHandle hitem;
      AddUnique_BSPointerHandle_TESObjectREFR(Workshop_UpdatePositionItemsA, TESObjectREFR_GetHandle(item, hitem));
      if (!TESObjectREFR_CanBeMoved(item)) {
        TESForm_SetInGameFormFlags(item, 0x100, true);
        item->AddChange(0x2000);
      }
      if (groundInfo.pSettledRef) {
        ObjectRefHandle hparent;
        TESObjectREFR_GetHandle(groundInfo.pSettledRef, hparent);
        RefrPtr parent;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hparent, parent);
        TESObjectREFR *support = parent;
        if (support) {
          const bool isNonProjectile =
              (*reinterpret_cast<ReferenceMethods **>(support))->IsProjectile(support) == 0;
          if ((!TESContainer_ContainerCanHoldForm(support->data.pObjectReference) || !isNonProjectile) &&
              ItemCanBeMoved(*support) && !HasSnapPoints(item) && !TESObjectREFR_IsSpline(item) && WorkshopStackedItemParentObject_pForm)
            TESObjectREFR_SetLinkedRef(item, support, WorkshopStackedItemParentObject_pForm);
        }
      } else if (WorkshopStackedItemParentObject_pForm)
        TESObjectREFR_SetLinkedRef(item, 0, WorkshopStackedItemParentObject_pForm);
    } else {
      if (WorkshopStackedItemParentObject_pForm)
        TESObjectREFR_SetLinkedRef(item, 0, WorkshopStackedItemParentObject_pForm);
      DestroyItem(arContext, spitem, true, false, true);
      stored = true;
    }
  }
  Workshop_DropUnsupportedItemsA.clear();
  if (stored) {
    UIUtils::PlayMenuSound("UIWorkshopModeItemStore");
    SendHUDMessage::ShowHUDMessage(Workshop_sWorkshopWallItemsStored_uValue_str, 0, true, true);
  }
}
} // namespace Workshop
