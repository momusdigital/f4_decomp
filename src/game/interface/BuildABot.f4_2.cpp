// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "types/BGSObjectInstanceExtra.h"

// @f4 0x1409e8be0  game/interface/BuildABot.cpp:1515
class NiAVObject;
class TESObjectREFR;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple() {}
  BSTTuple(const A &a, const B &b) : first(a), second(b) {}
};
typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  unsigned int uiRefCount;
};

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

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class BSAutoReadLock {
public:
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  BSExtraData* pHead;
  void *pTail;
  void *pFlags;
};
class ExtraDataList {
public:
  void *pRefCount;
  BaseExtraList kExtraData;
  mutable BSReadWriteLock kLock;
  BSExtraData *GetExtraData(unsigned char acType) const {
    BSAutoReadLock kLocker(kLock);
    return kExtraData.GetExtraData(acType);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  virtual void Form1(); virtual void Form2(); virtual void Form3(); virtual void Form4();
  virtual void Form5(); virtual void Form6(); virtual void Form7(); virtual void Form8();
  virtual void Form9(); virtual void Form10(); virtual void Form11(); virtual void Form12();
  virtual void Form13(); virtual void Form14(); virtual void Form15(); virtual void Form16();
  virtual void Form17(); virtual void Form18(); virtual void Form19(); virtual void Form20();
  virtual void Form21(); virtual void Form22(); virtual void Form23(); virtual void Form24();
  virtual void Form25(); virtual void Form26(); virtual void Form27(); virtual void Form28();
  virtual void Form29(); virtual void Form30(); virtual void Form31(); virtual void Form32();
  virtual void Form33(); virtual void Form34(); virtual void Form35(); virtual void Form36();
  virtual void Form37(); virtual void Form38(); virtual void Form39(); virtual void Form40();
  virtual void Form41(); virtual void Form42(); virtual void Form43(); virtual void Form44();
  virtual void Form45(); virtual void Form46(); virtual void Form47(); virtual void Form48();
  virtual void Form49(); virtual void Form50(); virtual void Form51(); virtual void Form52();
  virtual void Form53(); virtual void Form54(); virtual void Form55(); virtual void Form56();
  virtual void Form57(); virtual void Form58(); virtual void Form59(); virtual void Form60();
  virtual void Form61(); virtual void Form62(); virtual void Form63(); virtual void Form64();
  virtual void Form65(); virtual void Form66(); virtual void Form67(); virtual void Form68();
  virtual void Form69(); virtual void Form70(); virtual void Form71(); virtual void Form72();
  virtual void Form73(); virtual void Form74(); virtual void Form75(); virtual void Form76();
  virtual void Form77(); virtual void Form78(); virtual void Form79(); virtual void Form80();
  virtual void Form81(); virtual void Form82(); virtual void Form83(); virtual void Form84();
  virtual void Form85(); virtual void Form86(); virtual void Form87(); virtual void Form88();
  virtual void Form89(); virtual void Form90(); virtual void Form91(); virtual void Form92();
  virtual void Form93(); virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void Form97(); virtual void Form98(); virtual void Form99(); virtual void Form100();
  virtual void Form101(); virtual void Form102(); virtual void Form103(); virtual void Form104();
  virtual void Form105(); virtual void Form106(); virtual void Form107(); virtual void Form108();
  virtual void Form109(); virtual void Form110(); virtual void Form111(); virtual void Form112();
  virtual void Form113(); virtual void Form114(); virtual void Form115(); virtual void Form116();
  virtual void Form117(); virtual void Form118(); virtual void Form119(); virtual void Form120();
  virtual void Form121(); virtual void Form122(); virtual void Form123(); virtual void Form124();
  virtual void Form125(); virtual void Form126(); virtual void Form127(); virtual void Form128();
  virtual void Form129(); virtual void Form130(); virtual void Form131(); virtual void Form132();
  virtual void Form133(); virtual void Form134(); virtual void Form135(); virtual void Form136();
  virtual void Form137(); virtual void Form138(); virtual void Form139();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual NiAVObject *Get3D() const;
  char refData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;
  unsigned count;
  BSTObjectArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena() throw();
};
typedef BSTObjectArena<ModAndIndex, BSTObjectArenaScrapAlloc, 32> ModArena;

class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate() throw();
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    struct Functor {
      const void *const *methods;
      BSScrapArrayAllocator *allocator;
    };
    Functor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (pBuffer) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

namespace BuildABot {
class ModTreeNode;
void CollectModsUnderNode(const ModTreeNode &arModNode, BSScrapArray<ModAndIndex> &arModAndIdxA) throw();
namespace VATSHighlightUtils {
void ClearHighlightedMod() throw();
bool UpdateGeometry(const BGSMod::Attachment::Mod *apSelectedMod, unsigned char ucModIndex);
}
} // namespace BuildABot

struct ExcludedModTable {
  unsigned pad0;
  unsigned capacity;
  unsigned freeCount;
  bool empty() const { return capacity - freeCount == 0; }
};
extern ExcludedModTable BuildABot_SelectionExcludedMods_at_8;
extern ObjectRefHandle BuildABot_hBuildRobot;
extern BuildABot::ModTreeNode *BuildABot_pModRootNode;

struct ExcludeCurrentMods {
  BSScrapArray<ModAndIndex> &currentModsAndIndx;
  ModArena &selectionExcludedMods;
  ExcludeCurrentMods(BSScrapArray<ModAndIndex> &arModAndIdxA, ModArena &arExcluded)
      : currentModsAndIndx(arModAndIdxA), selectionExcludedMods(arExcluded) {}
};
struct ExcludeCurrentModsRef {
  const ExcludeCurrentMods *functor;
  ExcludeCurrentModsRef(const ExcludeCurrentMods &arFunctor) : functor(&arFunctor) {}
};
extern void BSTScatterTableBase_ForEachImpl_BGSMod(ExcludedModTable *, const ExcludeCurrentModsRef &) throw();

struct HighlightModGeometry {
  ModAndIndex mod;
  BGSObjectInstanceExtra *extra;
  bool *geometryHighlighted;
  ModArena *selectionExcludedMods;
  HighlightModGeometry(const BGSMod::Attachment::Mod *apMod, unsigned char ucIndex,
                       BGSObjectInstanceExtra *apExtra, bool &arHighlighted, ModArena &arExcluded)
      : mod(apMod, ucIndex), extra(apExtra), geometryHighlighted(&arHighlighted), selectionExcludedMods(&arExcluded) {}
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(NiAVObject *, const HighlightModGeometry &) throw();

// src: PC_PDB_2019 0x1409e8be0
bool BuildABot::VATSHighlightUtils::UpdateGeometry(const BGSMod::Attachment::Mod *apSelectedMod,
                                                   unsigned char ucModIndex) {
  bool geometryHighlighted = false;
  ClearHighlightedMod();
  NiPointer<TESObjectREFR> sprobot;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
      ObjectRefHandle(BuildABot_hBuildRobot), sprobot);
  BGSObjectInstanceExtra *extra =
      reinterpret_cast<BGSObjectInstanceExtra *>(sprobot->pExtraList->GetExtraData(0x35));
  ModArena selectionExcludedMods;
  if (!BuildABot_SelectionExcludedMods_at_8.empty()) {
    BSScrapArray<ModAndIndex> currentModsAndIndx(20);
    CollectModsUnderNode(*BuildABot_pModRootNode, currentModsAndIndx);
    BSTScatterTableBase_ForEachImpl_BGSMod(&BuildABot_SelectionExcludedMods_at_8,
                  ExcludeCurrentModsRef(ExcludeCurrentMods(currentModsAndIndx, selectionExcludedMods)));
  }
  BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(sprobot->Get3D(), HighlightModGeometry(apSelectedMod, ucModIndex, extra,
                                                        geometryHighlighted, selectionExcludedMods));
  return geometryHighlighted;
}
