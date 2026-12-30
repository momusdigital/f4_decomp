// src/f4staging/f4blk_1400c0000_8_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>

// @f4 0x1400c8cd0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400c8cd0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class TESRace;
class AIProcess;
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
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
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
  void *spLoadingTask;
};
struct SubgraphHandle;
struct SubgraphIdentifier;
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

class IKeywordFormBase;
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
extern bool FUN_140f91c10(const Actor &, const TESRace &,
                          const BSAnimationGraphManager &, const int &,
                          const KeywordArray &, const int &, HandleList &,
                          IdentifierList &, IdleManagerRoots *) throw();
extern void FUN_140e85020(Actor const &, KeywordArray &) throw();
extern unsigned FUN_1400cb790(KeywordArray *, NiPointer<TESObjectREFR>) throw();

// src: PC_PDB_2019 0x1400c8cd0
void ExtraAnimGraphPreload::BackgroundTaskFinishedLoading() throw() {
  NiPointer<Actor> pactor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hActor, pactor);
  BSAnimationGraphManager *spanimGraphMgr = 0;
  if (pactor && pRace && pactor->pCurrentProcess &&
      GetAnimationGraphManager(spanimGraphMgr) && spanimGraphMgr) {
    KeywordArray keywordBaseA;
    FUN_140f91c10(*pactor, *pRace, *spanimGraphMgr, 0, keywordBaseA, 3,
                  SubGraphHandleA[0], DefaultSubGraphID,
                  &DefaultIdleManagerRootsA);
    FUN_140e85020(*pactor, keywordBaseA);
    FUN_140f91c10(*pactor, *pRace, *spanimGraphMgr, 1, keywordBaseA, 3,
                  SubGraphHandleA[2], WeaponSubGraphID,
                  &WeaponIdleManagerRootsA);
    NiPointer<TESObjectREFR> pfurniture;
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hFurniture,
                                                                    pfurniture);
    if (pfurniture) {
      keywordBaseA.Clear();
      FUN_1400cb790(&keywordBaseA, pfurniture);
      FUN_140f91c10(*pactor, *pRace, *spanimGraphMgr, 2, keywordBaseA, 3,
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
}   // namespace f4m_1400c8cd0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
