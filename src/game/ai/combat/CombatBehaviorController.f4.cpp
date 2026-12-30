// Functions of game/ai/combat/CombatBehaviorController in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/ScrapHeap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x1410bfd60  game/ai/combat/CombatBehaviorController.cpp:166
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorController_AddThreads {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class CombatBehaviorThread;
class CombatController;

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    uint32_t QAllocSize() const { return TAllocator::QAllocSize(); }

    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(QBuffer())[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    // Q14: out-parameter Find preserves the in-loop item load and register assignment for uiIndex.
    void Find(const T& arItem, uint32_t& aruiResult) const
    {
        aruiResult = 0xffffffffu;
        for (uint32_t i = 0; i < size && aruiResult == 0xffffffffu; ++i)
        {
            if (static_cast<const T*>(QBuffer())[i] == arItem)
                aruiResult = i;
        }
    }

    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), auiAllocSize, sizeof(T));
    }

    // Q14: const-reference helper keeps capacity loaded once and preserves the addition operand order.
    void EnsureCapacityFor(const BSTArray<T, TAllocator>& arOther)
    {
        if (QSize() + arOther.QSize() > QAllocSize())
            SetAllocSize(QSize() + arOther.QSize());
    }

    bool Insert(uint32_t auiIndex, const T& arValue)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
            new (&(*this)[auiIndex]) T(arValue);
        return bInserted;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QBuffer(), QAllocSize(),
                                                 auiIndex, sizeof(T));
    }
};

// Thread-local current CombatBehaviorThread pointer (TLS offset 0x8F0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController
{
public:
    void AddThreads(const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>& arThreadArray);
    void QueueThread(CombatBehaviorThread* apThread);

    // ResourceMap (48 bytes, untouched here).
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk20;
    uint64_t ResourceMap_pTable;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: PC_PDB_2019 0x1410bfd60
void CombatBehaviorController::AddThreads(const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>& arThreadArray)
{
    uint32_t uiIndex;
    if (CombatBehaviorController_pCurrentThread)
        ThreadArray.Find(CombatBehaviorController_pCurrentThread, uiIndex);
    else
        uiIndex = 0xffffffffu;

    uint32_t uiInsertIndex = ThreadArray.QSize() - 1;
    if (uiIndex < uiInsertIndex)
        uiInsertIndex = uiIndex;

    ThreadArray.EnsureCapacityFor(arThreadArray);

    for (uint32_t uiThread = 0; uiThread < arThreadArray.QSize(); ++uiThread)
        ThreadArray.Insert(uiInsertIndex + 1 + uiThread, arThreadArray[uiThread]);

    if (CombatBehaviorController_pCurrentThread)
    {
        for (int iThread = static_cast<int>(arThreadArray.QSize()) - 1; iThread >= 0; --iThread)
            QueueThread(arThreadArray[iThread]);
    }
}
}   // namespace ns_CombatBehaviorController_AddThreads
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1410c00d0  game/ai/combat/CombatBehaviorController.cpp:232
namespace ns_CombatBehaviorController_GetResource {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// src: PC_PDB_2019 0x1410c00d0
// Game/AI/Combat/CombatBehaviorController.cpp

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};




class CombatBehaviorController;

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID);

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    unsigned int uiNextThreadID;
};

bool CombatBehaviorController::GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource)
{
    CombatBehaviorResource* pResource;
    if (ResourceMap.GetValue(arResourceID, pResource))
        arspResource = pResource;
    else
        arspResource = new CombatBehaviorResource(this, arResourceID);
    return true;
}
}   // namespace ns_CombatBehaviorController_GetResource

// @f4 0x1410c0570  game/ai/combat/CombatBehaviorController.cpp:302
namespace ns_CombatBehaviorController_LoadGame {
class CombatBehaviorController;
class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
  bool operator==(const BSFixedString &other) const {
    return data == other.data;
  }
};
class BSFixedStringCS : public BSFixedString {};
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer *, BSFixedStringCS &);
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);

public:
  ScrapHeap *GetThreadScrapHeap();
  void *Allocate(size_t, unsigned, bool);
  static MemoryManager *Get();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
inline MemoryManager *MemoryManager::Get() {
  if (MemoryManager_Instance_uiinitFence != 2)
    UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
class CombatBehaviorThread {
public:
  CombatBehaviorThread(CombatBehaviorController *, CombatBehaviorThread *);
  static void Load(BGSLoadFormBuffer *, CombatBehaviorThread *);
  char stackAndContext[0x138];
  const CombatBehaviorTreeNode *pCurrentNode;
  char stateAndChildren[0x58];
};
class CombatBehaviorResource {
public:
  CombatBehaviorResource(CombatBehaviorController *, const BSFixedString &);
  void LoadGame(BGSLoadFormBuffer *);
  char resourceState[0x58];
};
extern void BuildThreadMap(void *, CombatBehaviorThread *);
extern void BSTScatterTableBase_dtor_CombatBehaviorThread(void *);
extern void BSTScatterTableBase_Rehash_CombatBehaviorResource(void *);
extern bool BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetSize(void *, unsigned);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
} // namespace BSCRC32
inline unsigned HashKey(unsigned key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, key, 0);
  return crc;
}
inline unsigned HashKey(const BSFixedString &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
  return crc;
}

template <class Key, class V> struct ScatterTable {
  struct Entry {
    Key key;
    V value;
    Entry *next;
    Entry(const Key &k, V v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool GetAt(const Key &key, V &out) const {
    unsigned hash = HashKey(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[size_t(hash) & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool hit = found != 0;
    if (hit)
      out = found->value;
    return hit;
  }

  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  __forceinline bool Insert(Entry *cells, unsigned h, const Key &key,
                            const V &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key == key) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->next = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(const Key &key, const V &value) {
    unsigned h = HashKey(key);
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_CombatBehaviorResource(this);
  }
};

struct ThreadMap {
  void *mapState;
  typedef ScatterTable<unsigned, CombatBehaviorThread *> Table;
  Table kernel;
  ThreadMap() {
    kernel.capacity = 0;
    kernel.freeCount = 0;
    kernel.freeIndex = 0;
    kernel.sentinel = reinterpret_cast<Table::Entry *>(&BSTScatterTableKernel_deadbeef_CombatBehaviorThread);
    kernel.allocator = MemoryManager::Get()->GetThreadScrapHeap();
    kernel.entries = 0;
  }
  ~ThreadMap() { BSTScatterTableBase_dtor_CombatBehaviorThread(&kernel); }
};
struct ThreadList : public BSTArrayHeapAllocator, public BSTArrayBase {
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void SetSize(unsigned aiNewSize) { BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetSize(this, aiNewSize); }
  CombatBehaviorThread **Items() {
    return static_cast<CombatBehaviorThread **>(data);
  }

  void RemoveAt(unsigned index, unsigned itemSize) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, itemSize);
      --size;
    }
  }
};

struct ResourceTable {
  void *mapState;
  ScatterTable<BSFixedString, CombatBehaviorResource *> kernel;
};
class CombatBehaviorController {
public:
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  ResourceTable ResourceMap;
  ThreadList ThreadArray;
  ThreadList CurrentThreadStack;
  CombatBehaviorThread *pDefaultThread;
  CombatController *pCombatController;
  unsigned uiNextThreadID;
};

// src: PC_PDB_2019 0x1410c0570
void CombatBehaviorController::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  apLoadGameBuffer->LoadDataEndian(&uiNextThreadID, 4, 4);
  bool bhasDefaultThread = true;
  apLoadGameBuffer->LoadDataEndian(&bhasDefaultThread, 1, 1);
  ThreadMap threadMap;
  if (bhasDefaultThread) {
    void *memory =
        MemoryManager::Get()->Allocate(sizeof(CombatBehaviorThread), 0, false);
    pDefaultThread = memory ? new (memory) CombatBehaviorThread(this, 0) : 0;
    CombatBehaviorThread::Load(apLoadGameBuffer, pDefaultThread);
    BuildThreadMap(&threadMap, pDefaultThread);
  }
  unsigned uiSize = apLoadGameBuffer->LoadVariableSizedValue();
  ThreadArray.SetSize(uiSize);
  for (unsigned i = 0; i < uiSize; ++i) {
    CombatBehaviorThread *&thread = ThreadArray.Items()[i];
    unsigned uithreadID = 0;
    apLoadGameBuffer->LoadDataEndian(&uithreadID, 4, 4);
    if (!threadMap.kernel.GetAt(uithreadID, thread) || !thread->pCurrentNode) {
      ThreadArray.RemoveAt(i, sizeof(thread));
      --uiSize;
      --i;
    }
  }
  unsigned uiCount = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < uiCount; ++i) {
    BSFixedStringCS resourceID;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, resourceID);
    CombatBehaviorResource *resource;
    if (!ResourceMap.kernel.GetAt(resourceID, resource)) {
      void *memory = MemoryManager::Get()->Allocate(
          sizeof(CombatBehaviorResource), 0, false);
      resource =
          memory ? new (memory) CombatBehaviorResource(this, resourceID) : 0;
    }
    resource->LoadGame(apLoadGameBuffer);
    ResourceMap.kernel.SetAt(resourceID, resource);
  }
  CurrentThreadStack.Clear();
}
}   // namespace ns_CombatBehaviorController_LoadGame

// @f4 0x1410c0ca0  game/ai/combat/CombatBehaviorController.cpp:423
namespace ns_CombatBehaviorController_GetCurrentAttacker {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    static Actor* GetCurrentAttacker();
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410c0ca0
Actor* CombatBehaviorController::GetCurrentAttacker()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
}
}   // namespace ns_CombatBehaviorController_GetCurrentAttacker
