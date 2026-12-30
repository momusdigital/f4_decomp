// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "types/BaseExtraList.h"
#include "types/TESObjectCELL.h"
#include "types/hkAabb.h"
#include "enums/BSContainer.h"

// @f4 0x140207eb0  shared/misc/Workshop.cpp:12876
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Workshop_FinishDestroyItem {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class ActorValueInfo;
class BGSKeyword;
class hknpBSWorld;
class TESObjectREFR;
template <int I, int J> class BSUntypedPointerHandle;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &r) : lock(&r) { BSReadWriteLock_LockForRead(lock); }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  __forceinline BSExtraData *Get(unsigned char type) {
    ReadGuard read(ExtraRWLock);
    return BaseExtraList_GetExtraData(&ExtraData, type);
  }
};

class TESForm {
public:
  virtual void v00();
  char pad08[0x12];
  unsigned char cFormType;
  char pad1b[5];
};
class BGSKeyword : public TESForm {};

class IKeywordFormBase {
public:
  virtual void v00();
  virtual bool HasKeyword(BGSKeyword *apKeyword, void *apExtra);
};
class ActorValueOwner {
public:
  virtual void v00();
  virtual float GetActorValue(ActorValueInfo &arInfo);
};
struct LOADED_REF_DATA {
  char pad[0x20];
  unsigned char flags;
  bool QActive() const { return flags & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void v2c();
  virtual void v2d();
  virtual void v2e();
  virtual void v2f();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v3a();
  virtual void v3b();
  virtual void v3c();
  virtual void v3d();
  virtual void v3e();
  virtual void v3f();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v4a();
  virtual void v4b();
  virtual void v4c();
  virtual void v4d();
  virtual void v4e();
  virtual void v4f();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v5a();
  virtual void v5b();
  virtual void v5c();
  virtual void v5d();
  virtual void v5e();
  virtual void v5f();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v6a();
  virtual void v6b();
  virtual void v6c();
  virtual void v6d();
  virtual void v6e();
  virtual void v6f();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v7a();
  virtual void v7b();
  virtual void v7c();
  virtual void v7d();
  virtual void v7e();
  virtual void v7f();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v8a();
  virtual void v8b();
  virtual NiAVObject *Get3D();
  char pad30[0x20];
  IKeywordFormBase keywords;
  ActorValueOwner avOwner;
  char pad60[0x58];
  TESObjectCELL *pParentCell;
  char padC0[0x30];
  LOADED_REF_DATA *pLoadedData;
  char padF8[8];
  ExtraDataList *extraList;
  bool IsSpline() const;
  void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword);
  bool Is3DActive() const {
    if (pLoadedData)
      return pLoadedData->QActive();
    return false;
  }
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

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
  typedef T Object;
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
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
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {};
typedef BSPointerHandleSmartPointer<ReferenceHandles> RefrPointer;

class ActorValue {
public:
  char pad[0x400];
  ActorValueInfo *pInfo;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class bhkWorld {
public:
  char pad[0x60];
  hknpBSWorld *pWorld;
};

extern bool Workshop_IsWorkshopItem(TESObjectREFR const &arRefr);
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern TESObjectREFR *ExtraDataList_GetLinkedRefChild(ExtraDataList *self, BGSKeyword *apKeyword, TESObjectREFR *apFindAfter);
extern void DeferredDeleter_Add_BSPointerHandle(const RefrHandle &ahRef);
extern bool bhkWorld_RemoveObjects(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void SplineUtils_DisconnectSpline(TESObjectREFR &arSpline);
extern void Workshop_ClearSnappedPowerConnections(TESObjectREFR &arItem);

extern RefrHandle Workshop_hCurrentWorkshop;
extern RefrHandle Workshop_hLastPlacedSplineMarker;
extern RefrHandle Workshop_hCurrentPowerConnection;
extern RefrHandle Workshop_hFirstPowerConnection;
extern unsigned Workshop_LastPlacedSplineConnectionType;
extern unsigned Workshop_CurrentPowerConnectionType;
extern unsigned Workshop_FirstPowerConnectionType;
extern BGSKeyword *PowerUtils_PowerConnectionKeyword_pForm;
extern BGSKeyword *WorkshopStackedItemParentObject_pForm;
extern TESForm *WorkshopAcousticSpaceKeyword_DO_pForm;

__forceinline bool IsPowerRelated(TESObjectREFR &arRefr) {
  ActorValueInfo &rInfo = *BSTSingletonImplicit_ActorValue_QInstance().pInfo;
  return arRefr.avOwner.GetActorValue(rInfo) != 0.0f || arRefr.keywords.HasKeyword(PowerUtils_PowerConnectionKeyword_pForm, 0);
}

__forceinline void RemoveLinkedChild(TESObjectREFR &arRefr) {
  BGSKeyword *pKeyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4 ? static_cast<BGSKeyword *>(WorkshopAcousticSpaceKeyword_DO_pForm) : 0;
  if (pKeyword) {
    TESObjectREFR *pchild = ExtraDataList_GetLinkedRefChild(arRefr.extraList, pKeyword, 0);
    if (pchild) {
      pchild->SetLinkedRef(0, pKeyword);
      DeferredDeleter_Add_BSPointerHandle(pchild->GetHandle());
    }
  }
}

namespace Workshop {
struct ContextData {
  char pad[0x10];
};
class ExtraData {
public:
  char pad[0x10];
};
void FinishDestroyItem(const ContextData &arContext, RefrPointer &arspRefr, bool aRemovingAttachedWire);
} // namespace Workshop
extern void Workshop_ExtraData_RemoveItem(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void Workshop_ExtraData_RemoveConnection(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1, TESObjectREFR *apConnectionRefr, bool abUpdatePowerOnRemoval);
extern void PowerUtils_EnableSparks(bool abEnable, Workshop::ContextData const &arContext);
extern void Workshop_DestroyItem(Workshop::ContextData const &arContext, RefrPointer &arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch);

struct SplineLinks {
  RefrHandle &endpoint1;
  unsigned &linkType1;
  RefrHandle &endpoint2;
  unsigned &linkType2;
};
extern void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList *, SplineLinks &);

__forceinline void GatherSplineLinks(ExtraDataList *apList, RefrHandle &arEndpoint1, unsigned &arLinkType1, RefrHandle &arEndpoint2, unsigned &arLinkType2) {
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
  ArrayIterator<RefrHandle> begin() const {
    return empty() ? 0 : static_cast<RefrHandle *>(data);
  }
  ArrayIterator<RefrHandle> end() const {
    return empty() ? 0 : static_cast<RefrHandle *>(data) + size;
  }
};
} // namespace SplineUtils
extern void ExtraDataList_ForEachPowerLink(ExtraDataList *self, SplineUtils::GatherDirectlyConnectedSplines &arFunc);

struct ContextPowerLinks {
  const Workshop::ContextData *&context;
  unsigned &count;
};
extern void ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(ExtraDataList *self, ContextPowerLinks &arFunc, BGSKeyword *apKeyword);
__forceinline void NotifyPowerLinks(const Workshop::ContextData &arContext, TESObjectREFR *apRefr, BGSKeyword *apKeyword) {
  const Workshop::ContextData *pContext = &arContext;
  __declspec(align(8)) unsigned uiCount = 0; // Q14: the game's frame gives the counter its own 8-byte slot
  if (apRefr && apKeyword) {
    ContextPowerLinks powerLinks = {pContext, uiCount};
    ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(apRefr->extraList, powerLinks, apKeyword);
  }
}
struct AabbVisitor {
  hkAabb &aabb;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(NiAVObject *apObject, AabbVisitor &arVisit);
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

// src: PC_PDB_2019 0x140207eb0
void Workshop::FinishDestroyItem(const ContextData &arContext, RefrPointer &arspRefr, bool aRemovingAttachedWire) {
  if (arspRefr.m_pObject) {
    NiPointer<TESObjectREFR> spworkshop;
    ReferenceHandles::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    ExtraData *pWorkshopExtra = spworkshop.m_pObject ? reinterpret_cast<ExtraData *>(spworkshop->extraList->Get(0xbf)) : 0;
    bool bSpline = arspRefr->IsSpline();
    if (arspRefr->Get3D() && arspRefr->pParentCell && Workshop_IsWorkshopItem(*arspRefr.m_pObject) && pWorkshopExtra && !bSpline) {
      Workshop_ExtraData_RemoveItem(pWorkshopExtra, *arspRefr.m_pObject);
    } else if (bSpline) {
      NiPointer<TESObjectREFR> spsplineStart;
      ReferenceHandles::GetSmartPointer(Workshop_hLastPlacedSplineMarker, spsplineStart);
      if (spsplineStart.m_pObject) {
        RefrHandle invalid;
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
        RefrHandle hendpoint2;
        RefrHandle hendpoint1;
        GatherSplineLinks(arspRefr->extraList, hendpoint1, linkType1, hendpoint2, linkType2);
        SplineUtils_DisconnectSpline(*arspRefr.m_pObject);
        NiPointer<TESObjectREFR> spendPoint1;
        ReferenceHandles::GetSmartPointer(hendpoint1, spendPoint1);
        NiPointer<TESObjectREFR> spendPoint2;
        ReferenceHandles::GetSmartPointer(hendpoint2, spendPoint2);
        if (pWorkshopExtra && spendPoint1.m_pObject && spendPoint2.m_pObject)
          Workshop_ExtraData_RemoveConnection(pWorkshopExtra, *spendPoint1.m_pObject, *spendPoint2.m_pObject, arspRefr.m_pObject, true);
      } else {
        SplineUtils_DisconnectSpline(*arspRefr.m_pObject);
      }
      bhkWorld_RemoveObjects(arspRefr->Get3D(), true, true);
    }
    if (IsPowerRelated(*arspRefr.m_pObject)) {
      SplineUtils::GatherDirectlyConnectedSplines gatherWiresFunc;
      ExtraDataList_ForEachPowerLink(arspRefr->extraList, gatherWiresFunc);
      ArrayIterator<RefrHandle> it = gatherWiresFunc.begin();
      ArrayIterator<RefrHandle> *pIt = &it; // Q14: keeps the iterator in memory as the game does
      for (ArrayIterator<RefrHandle> itEnd = gatherWiresFunc.end(); *pIt != itEnd; ++*pIt) {
        RefrHandle ahRefr = **pIt;
        RefrPointer spwire;
        ReferenceHandles::GetSmartPointer(ahRefr, spwire);
        if (spwire.m_pObject)
          Workshop_DestroyItem(arContext, spwire, true, true, true);
      }
    }
    Workshop_ClearSnappedPowerConnections(*arspRefr.m_pObject);
    if (WorkshopStackedItemParentObject_pForm)
      arspRefr->SetLinkedRef(0, WorkshopStackedItemParentObject_pForm);
    NotifyPowerLinks(arContext, arspRefr.m_pObject, WorkshopStackedItemParentObject_pForm);
    RemoveLinkedChild(*arspRefr.m_pObject);
    TESObjectCELL *pCell;
    if (arspRefr->Is3DActive() && (pCell = arspRefr->GetParentCell()) != 0) {
      bhkWorld *pbhkWorld = TESObjectCELL_GetbhkWorld(pCell);
      if (pbhkWorld && pbhkWorld->pWorld) {
        hknpBSWorld *pWorld = pbhkWorld->pWorld;
        WorldLock lock(pWorld);
        hkAabb refrAabb;
        AabbVisitor visit = {refrAabb};
        BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(arspRefr->Get3D(), visit);
        hknpWorld_activateBodiesInAabb_hkAabb(pWorld, refrAabb);
      }
    }
  }
}
}   // namespace ns_Workshop_FinishDestroyItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140227de0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_lambda_d1f6400f {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ActorValueInfo;
struct ActorValue;

extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

struct ActorValue {
    uint64_t unk00[0x400 / 8];
    ActorValueInfo* avInfo400;

    static ActorValue* QInstance() {
        return BSTSingletonImplicit_ActorValue_QInstance();
    }
};

struct TESBoundObject;

struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo* a_info);
};

struct ExtraDataList {
    virtual ~ExtraDataList();
    virtual bool HasType(void* a_type, uint32_t a_unk);
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    uint8_t unk08[0x50 - 0x08];
    ExtraDataList extraList;
    ActorValueOwner avOwner;

    TESBoundObject* GetBaseObject() {
        typedef TESBoundObject* (*Fn)(TESObjectREFR*);
        void** vtbl = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vtbl[0x460 / 8])(this);
    }
};

struct RefArray {
    TESObjectREFR** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct RefHolder {
    TESObjectREFR* ref;
};

extern "C" bool Workshop_CheckSplineConnectionDistance(TESObjectREFR* a_other, TESObjectREFR* a_ref);
extern "C" void SetHightlightedItem(TESBoundObject* a_obj);
extern "C" void* PowerUtils_PowerConnectionKeyword_pForm;

inline bool CheckRef(TESObjectREFR* a_other, TESObjectREFR* a_ref) {
    return Workshop_CheckSplineConnectionDistance(a_other, a_ref);
}

inline void DoSomething(TESBoundObject* a_obj) {
    SetHightlightedItem(a_obj);
}

inline void* GetMagicType() {
    return PowerUtils_PowerConnectionKeyword_pForm;
}

struct WorkshopData {
    uint64_t unk00[0x70 / 8];
    RefArray refs;
    uint64_t unk88[(0xC0 - 0x84) / 8];
    BSSpinLock m_lock;

    uint32_t ProcessRefs(RefHolder** a_holder);
};

uint32_t WorkshopData::ProcessRefs(RefHolder** aFunc) {
    LockGuard guard(&m_lock);
    for (int64_t i = static_cast<int32_t>(refs.size) - 1; i >= 0; --i) {
        TESObjectREFR* ref = refs.data[i];
        if (!ref) {
            continue;
        }
        ActorValue* av = ActorValue::QInstance();
        if (ref->avOwner.GetActorValue(av->avInfo400) == 0.0f &&
            !ref->extraList.HasType(GetMagicType(), 0)) {
            continue;
        }
        TESBoundObject* base = ref->GetBaseObject();
        if (!base) {
            continue;
        }
        TESObjectREFR* other = (*aFunc)->ref;
        if (other == ref) {
            continue;
        }
        if (other && !CheckRef(other, ref)) {
            continue;
        }
        DoSomething(ref->GetBaseObject());
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_d1f6400f
