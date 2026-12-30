// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/SubgraphHandle.h"
#include "IKeywordFormBase.h"
#include "types/TESRace.h"
#include "shared/SubgraphIdentifier.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "types/BGSAnimationSubGraphDataSingleton.h"

// @f4 0x1400c8cd0  shared/extradata/ExtraDataObjects.cpp:7042
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraAnimGraphPreload_BackgroundTaskFinishedLoading {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
};
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager() throw();
  long refCount;
  void Release() throw() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer(const NiPointer &rhs) throw() {
    if (rhs.ptr)
      rhs.ptr->IncRefCount();
    ptr = rhs.ptr;
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder {
public:
  virtual ~SimpleAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *);
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual void ModifyInitialAnimationState();
  virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager *&) const
      throw();
  bool GetAnimationGraphManager(BSAnimationGraphManager *&out) const throw() {
    return GetAnimationGraphManagerImpl(out);
  }
  virtual void BackgroundTaskFinishedLoading() throw();
  BSAnimationGraphManager *spAnimationGraphManager;
  SimpleAnimationGraphManagerLoadingTask* spLoadingTask;
};
template <class T, unsigned N> struct BSTSmallArray {
  unsigned capacityAndFlags;
  union {
    void *heap;
    unsigned long long local[N];
  };
  unsigned size;
};
typedef BSTSmallArray<SubgraphHandle, 2> HandleList;
typedef BSTSmallArray<SubgraphIdentifier, 2> IdentifierList;
struct SubgraphHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  HandleList &operator[](unsigned index) {
    return static_cast<HandleList *>(data)[index];
  }
};
struct __declspec(align(8)) IdleManagerRoots {
  char storage[56];
};
class ExtraAnimGraphPreload : public BSExtraData,
                              public SimpleAnimationGraphManagerHolder {
private:
  virtual void BackgroundTaskFinishedLoading() throw();
  SubgraphHandleArray SubGraphHandleA;
  IdleManagerRoots DefaultIdleManagerRootsA, WeaponIdleManagerRootsA,
      FurnitureIdleManagerRootsA;
  IdentifierList DefaultSubGraphID, WeaponSubGraphID, FurnitureSubGraphID;
  ObjectRefHandle hFurniture;
  bool bInitialGraphsSet, bFurnitureGraphSet, bUse;
  TESRace *pRace;
  ActorHandle hActor;
  bool bTaskCompleted;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline BSScrapArray() throw() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 2,
                   sizeof(T));
  }
  void Clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  __forceinline ~BSScrapArray() throw() { Clear(); }
};
typedef BSScrapArray<const IKeywordFormBase *> KeywordArray;
extern bool BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace(const Actor &, const TESRace &,
                          const BSAnimationGraphManager &, const int &,
                          const KeywordArray &, const int &, HandleList &,
                          IdentifierList &, IdleManagerRoots *) throw();
extern void MiddleHighUtil_AddActorWeaponsToTargetKeywords(Actor const &, KeywordArray &) throw();
extern unsigned BSTArray_Add_IKeywordFormBase(KeywordArray *, NiPointer<TESObjectREFR>) throw();

// src: PC_PDB_2019 0x1400c8cd0
void ExtraAnimGraphPreload::BackgroundTaskFinishedLoading() throw() {
  NiPointer<Actor> pactor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hActor, pactor);
  BSAnimationGraphManager *spanimGraphMgr = 0;
  if (pactor && pRace && pactor->pCurrentProcess &&
      GetAnimationGraphManager(spanimGraphMgr) && spanimGraphMgr) {
    KeywordArray keywordBaseA;
    BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace(*pactor, *pRace, *spanimGraphMgr, BGSAnimationSubGraphDataSingleton::SGR_MT, keywordBaseA, IO_TASK_PRIORITY_MID,
                  SubGraphHandleA[0], DefaultSubGraphID,
                  &DefaultIdleManagerRootsA);
    MiddleHighUtil_AddActorWeaponsToTargetKeywords(*pactor, keywordBaseA);
    BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace(*pactor, *pRace, *spanimGraphMgr, BGSAnimationSubGraphDataSingleton::SGR_WEAPON, keywordBaseA, IO_TASK_PRIORITY_MID,
                  SubGraphHandleA[2], WeaponSubGraphID,
                  &WeaponIdleManagerRootsA);
    NiPointer<TESObjectREFR> pfurniture;
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hFurniture,
                                                                    pfurniture);
    if (pfurniture) {
      keywordBaseA.Clear();
      BSTArray_Add_IKeywordFormBase(&keywordBaseA, pfurniture);
      BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace(*pactor, *pRace, *spanimGraphMgr, BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, keywordBaseA, IO_TASK_PRIORITY_MID,
                    SubGraphHandleA[5], FurnitureSubGraphID,
                    &FurnitureIdleManagerRootsA);
    }
  }
  _mm_mfence();
  bTaskCompleted = true;
  BSAnimationGraphManager *graph = spanimGraphMgr;
  if (graph)
    graph->Release();
}
}   // namespace ns_ExtraAnimGraphPreload_BackgroundTaskFinishedLoading
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
