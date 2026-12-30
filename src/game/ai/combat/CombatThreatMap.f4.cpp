// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "BSTSingletonSDM.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatThreatData.h"
#include "types/BSPathingRequest.h"
#include "types/CombatPathingRequest.h"

// @f4 0x1410a6300  game/ai/combat/CombatThreatMap.cpp:133
namespace ns_CombatThreat_Update {

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}





// A combat object.  src: PC_PDB_2019 CombatObject
class CombatObject : public NiRefObject {
public:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};


// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// Something dangerous an actor in combat should avoid.  src: PC_PDB_2019 CombatThreat
class CombatThreat : public CombatObject {
public:
    bool Update();

protected:
    virtual void Initialize(const CombatThreatData& arData);
    virtual bool CheckValid(TESObjectREFR* apThreatRef) const;
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3& arLocation, float afRadius) const;
    virtual void CalculateLocationData(const TESObjectREFR* apThreatRef);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR* apThreatRef) const;

    // src: f4decomp_symbols.json (CombatThreat::UpdateCachedLinearVelocity)
    void UpdateCachedLinearVelocity(TESObjectREFR* apThreatRef) const;

public:
    unsigned int iThreatID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;
    NiPoint3 ThreatLocation;
    NiPoint3 ThreatAngle;
    float fRadius;
    float fDamage;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    float fStartTimeStamp;
    float fEndTimeStamp;
    CombatFlagsT<int> Flags;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    NiPoint3 CachedLinearVelocity;
    AITimer CachedLinearVelocityTimer;
};

// Refreshes the threat from its reference while it is valid; otherwise reports whether it has expired.
// src: PC_PDB_2019 0x1410a6300
bool CombatThreat::Update()
{
    bool bexpired = false;
    NiPointer<TESObjectREFR> spthreat;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hThreatRef, spthreat);
    if (CheckValid(spthreat)) {
        CalculateLocationData(spthreat);
        UpdateCachedLinearVelocity(spthreat);
    } else if (CheckExpired()) {
        bexpired = true;
    }
    return bexpired;
}
}   // namespace ns_CombatThreat_Update

// @f4 0x1410a7ae0  game/ai/combat/CombatThreatMap.cpp:527
namespace ns_CombatThreatMap_UpdateThreats {
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis();
  volatile long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (count == 0)
      DeleteThis();
  }
};
class CombatThreat : public CombatObject {
public:
  unsigned iThreatID;
};
extern bool CombatThreat_Update(CombatThreat *);
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);

template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      ptr->AddRef();
  }
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<unsigned, NiPointer<CombatThreat>, BSTDefaultScatterTable>
    ThreatTable;

template <>
class BSTHashMap<unsigned, NiPointer<CombatThreat>, BSTDefaultScatterTable> {
public:
  struct Entry {
    unsigned key;
    NiPointer<CombatThreat> value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      CombatThreat *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<CombatThreat>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
    void advance() {
      do {
        ++current;
      } while (current < limit && !current->next);
    }
  };
  unsigned size() const { return capacity - freeCount; }
  Entry *end() const { return entries ? entries + capacity : 0; }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};
class CombatThreatMap {
  char singletonState[8];
  ThreatTable ThreatMap;
  BSReadWriteLock Lock;
  float fLastThreatAddedTimeStamp;

public:
  void UpdateThreats();
};

// src: PC_PDB_2019 0x1410a7ae0
void CombatThreatMap::UpdateThreats() {
  if (ThreatMap.size() == 0)
    return;
  BSWriteLockGuard guard(Lock);
  ThreatTable::Iterator first = ThreatMap.begin();
  ThreatTable::Iterator it = {first.current, first.limit};
  while (it.current != ThreatMap.end()) {
    NiPointer<CombatThreat> threat;
    if (it.current && it.current->value.get())
      threat = it.current->value;
    if (CombatThreat_Update(threat.get())) {
      threat.get()->iThreatID = 0;
      typedef ThreatTable::Entry Entry;
      Entry *const &slot = it.current;
      Entry *next = slot;
      if (slot) {
        Entry *vacated = slot->next;
        if (vacated) {
          if (vacated == ThreatMap.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
            Entry *previous =
                ThreatMap.entries + (hash & (ThreatMap.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = ThreatMap.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            slot->key = vacated->key;
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++ThreatMap.freeCount;
        }
        while (ThreatTable::isEmpty(next, it.limit))
          ++next;
      }
      it.current = next;
    } else {
      it.advance();
    }
  }
}
}   // namespace ns_CombatThreatMap_UpdateThreats

// @f4 0x1410a7d50  game/ai/combat/CombatThreatMap.cpp:553
namespace ns_CombatThreatMap_RemoveThreat {
extern "C" {
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSCRC32_GenerateCRC_2(uint32_t*, uint32_t, uint32_t);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(void*, void*, uint32_t, uint32_t*, void*);
}


struct BSAutoWriteLock {
    BSReadWriteLock* lock;
    BSAutoWriteLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct CombatThreat {
    virtual void pad0();
    virtual void DeleteThis();
    volatile long refCount;
    uint32_t pad0c;
    uint32_t val10;
};

struct ThreatPtr {
    CombatThreat* ptr;
    ThreatPtr() : ptr(0) {}
    ~ThreatPtr() {
        CombatThreat* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis();
        }
    }
};

struct TESForm {
    uint64_t m00[2];
    uint32_t iFormFlags;
    uint32_t formID14;
};

struct ThreatMap {
    uint8_t m00[0x20];
    void* table;
    bool Remove(uint32_t formID, ThreatPtr& spthreat) {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, formID, 0);
        ThreatPtr* pOut = &spthreat;
        return BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(this, table, hash, &formID, &pOut);
    }
};

struct CombatThreatMap {
    uint64_t m00[2];
    ThreatMap map10;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410a7d50
void LocalFn(CombatThreatMap* self, TESForm* apForm) {
    BSAutoWriteLock guard(&self->Lock);
    ThreatPtr spthreat;
    if (self->map10.Remove(apForm->formID14, spthreat)) {
        spthreat.ptr->val10 = 0;
    }
}
}   // namespace ns_CombatThreatMap_RemoveThreat

// @f4 0x1410a92f0  game/ai/combat/CombatThreatMap.cpp:935
namespace ns_CombatThreatMap_SetupPathingRequest {
// BSAutoReadLock: scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock, 8 bytes: pLock)
class BSAutoReadLock {
public:
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class CombatThreat;

namespace BSPathingAvoidNode {
enum AVOID_NODE_TYPE { kThreat = 4 };
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

struct BSTSingletonSDMBase {};


class CombatThreatMap : public BSTSingletonSDM<CombatThreatMap, BSTSingletonSDMOpStaticBuffer> {
public:
  // The SetupPathingRequest lambda (captures the request by reference); its call operator is out of line.
  struct AddAvoidNodeFunctor {
    BSContainer::ForEachResult CombatThreatMap_lambda_6945c082_operator_call(unsigned int auiThreatID, NiPointer<CombatThreat> &arspThreat) const;
    BSContainer::ForEachResult operator()(unsigned int auiThreatID, NiPointer<CombatThreat> &arspThreat) const {
      return CombatThreatMap_lambda_6945c082_operator_call(auiThreatID, arspThreat);
    }
    CombatPathingRequest **ppRequest;
  };

  void SetupPathingRequest(CombatPathingRequest *apRequest) const;

  BSTHashMap<unsigned int, NiPointer<CombatThreat> > ThreatMap;
  mutable BSReadWriteLock Lock;
  AITimeStamp fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a92f0
void CombatThreatMap::SetupPathingRequest(CombatPathingRequest *apRequest) const {
  apRequest->RemoveAvoidNodes(BSPathingAvoidNode::kThreat);
  if (ThreatMap.QSize()) {
    AddAvoidNodeFunctor kFunctor = {&apRequest};
    BSAutoReadLock kLock(Lock);
    ThreatMap.ForEach(kFunctor);
  }
}
}   // namespace ns_CombatThreatMap_SetupPathingRequest

// @f4 0x142abb0e0  game/ai/combat/CombatThreatMap.cpp:62
namespace ns_init_bDebugCombatThreats {
// src: PC_PDB_2019 0x142abb0e0: bDebugCombatThreats. One definition, two functions: its dynamic initializer 0x142abb0e0 and its atexit
// destructor 0x142beafb0.
SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);
}   // namespace ns_init_bDebugCombatThreats

// @f4 0x142beafb0
// src: PC_PDB_2019 0x142abb0e0: bDebugCombatThreats. One definition, two functions: its dynamic initializer 0x142abb0e0 and its atexit
// destructor 0x142beafb0.
SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);
