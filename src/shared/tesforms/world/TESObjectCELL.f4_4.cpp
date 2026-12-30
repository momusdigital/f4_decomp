// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"

// @f4 0x1403b8990  shared/tesforms/world/TESObjectCELL.cpp:12478
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace ns_TESObjectCELL_GetDestructibleObjectList {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager instance
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager init fence
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

extern __declspec(thread) unsigned int etMemContextS;   // thread memory context

class MemoryContext {
public:
  explicit MemoryContext(unsigned int context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() throw() { etMemContextS = previous; }
  unsigned int previous;
};

static inline void *MemAlloc(unsigned __int64 aSize) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
}


#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)

class TESFileArray;
class TESObjectREFR {
public:
  V16(0) V16(1) V16(2) V16(3) V16(4) V16(5) V16(6) V16(7)
  V4(80) V4(81) V4(82)
  virtual NiAVObject *Get3D() const;   // 0x8c

  TESFileArray* pSourceFiles;
  uint32_t iFormFlags;
  uint32_t iFormID;
  char pad18[8];
  BSHandleRefObject handleRef;   // 0x20

  bool IsDestructible() const { return (iFormFlags & 0x1000000) != 0; }
  void IncRefCount() throw() { handleRef.IncRefCount(); }
  void DecRefCount() throw() { handleRef.DecRefCount(); }
};

template <class T> class NiPointer {
public:
  T *m_pObject;

  NiPointer(T *apObject) throw() : m_pObject(apObject) {
    if (apObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

template <class T>
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int i) const { return static_cast<T *>(data)[i]; }
};

typedef BSSimpleList<TESObjectREFR *> RefList;

static __forceinline RefList *InitRefList(RefList *apNode, TESObjectREFR *apItem) throw() {
  apNode->m_item = apItem;
  apNode->m_pkNext = 0;
  return apNode;
}

static __forceinline RefList *NewRefList(TESObjectREFR *apItem) throw() {
  void *pMem = MemAlloc(sizeof(RefList));
  return pMem ? InitRefList(static_cast<RefList *>(pMem), apItem) : 0;
}

static __forceinline void AddHead(RefList *apList, TESObjectREFR *apItem) throw() {
  if (apList->m_item) {
    void *pMem = MemAlloc(sizeof(RefList));
    RefList *pNode = pMem ? InitRefList(static_cast<RefList *>(pMem), apList->m_item) : 0;
    pNode->m_pkNext = apList->m_pkNext;
    apList->m_pkNext = pNode;
  }
  apList->m_item = apItem;
}

extern void TESObjectCELL_CellRefLockEnter(class TESObjectCELL *self) throw();

class TESObjectCELL {
public:
  virtual ~TESObjectCELL();
  char pad08[0x68];
  RefArray<NiPointer<TESObjectREFR> > ReferencesA;   // 0x70
  char pad88[0x38];
  BSSpinLock kSpinLock;                              // 0xc0

  void CellRefLockEnter() throw() { TESObjectCELL_CellRefLockEnter(this); }
  void CellRefLockExit() throw() { kSpinLock.Unlock(); }
  BSSimpleList<TESObjectREFR *> *GetDestructibleObjectList();
};

// src: PC_PDB_2019 0x1403b8990
BSSimpleList<TESObjectREFR *> *TESObjectCELL::GetDestructibleObjectList() {
  MemoryContext kContext(0x64);
  CellRefLockEnter();
  RefList *pList = NewRefList(0);
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> spRef(ReferencesA[i].m_pObject);
    if (spRef) {
      if (spRef->IsDestructible() && spRef->Get3D())
        AddHead(pList, spRef);
    }
  }
  CellRefLockExit();
  return pList;
}
}   // namespace ns_TESObjectCELL_GetDestructibleObjectList
#pragma pop_macro("V16")
#pragma pop_macro("V4")
