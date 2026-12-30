// Functions of game/ai/combat/CombatCoverMap in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverSegment.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverReservation.h"

// @f4 0x141004670  game/ai/combat/CombatCoverMap.cpp:307
namespace ns_CombatCoverReservation_ReserveCover_CombatCoverLocation {
class Actor;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T> class NiPointer;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long m_uiRefCount;
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
};
extern float Actor_GetForwardLength(const Actor *self) throw();
extern float Actor_GetWidth(const Actor *self) throw();
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  if (aHandle.hHandle.uiHandle) {
    unsigned uiIndex = aHandle.hHandle.uiHandle & 0x1fffff;
    unsigned uiAge = aHandle.hHandle.uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.pPointer));
    if (!(rEntry.uiEntryData & 0x4000000) || (rEntry.uiEntryData & 0x3e00000) != uiAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiIndex)
      spSmartPointerOut.Set(0);
  } else
    spSmartPointerOut.Set(0);
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorPtr {
  NiPointer<Actor> spActor;
  Actor *pActor;
  explicit ActorPtr(ActorHandle ahActor) {
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
    pActor = spActor;
  }
  operator Actor *() const { return pActor; }
};
extern float fCombatCoverReservationRadius_uValue_str;
static const float fReservationEpsilon = 0.0001f;


struct BSNavmeshTriangleHandle {
  const void *meshInfo;
  unsigned short triangle;
};
struct BSNavmeshEdgeHandle {
  BSNavmeshTriangleHandle triangle;
  int edge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart[2];
  float fMinOffset;
  float fMaxOffset;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  ActorHandle hActor;
  int eActorStance;
  int Flags;
  float fCoverOffset;
  float fAttackOffset;
};

class CombatCoverUtilities {
public:
  static float CalculateReservationWidth(float afActorWidth) throw();
};

struct CombatCoverSegment {
  CombatCoverLocation *pCoverLocation;
  float fStart;
  float fEnd;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(T));
    new (static_cast<T *>(data) + index) T(item);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class CombatCoverReservation {
public:
  bool ReserveCover(CombatCoverLocation *apCoverLocation);

protected:
  void ReserveCoverSegment(CombatCoverLocation *apCoverLocation, unsigned int auiSegment, float afWidth) throw();

public:
  CombatCoverEdge CoverEdge;
  BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004670
bool CombatCoverReservation::ReserveCover(CombatCoverLocation *apCoverLocation) {
  bool bReserved = false;
  ActorPtr spactor(apCoverLocation->hActor);
  if (spactor) {
    float fWidth;
    if (apCoverLocation->CoverEdgeSegment.IsFlagSet(2)) {
      fWidth = apCoverLocation->CoverEdgeSegment.fStart[1] - apCoverLocation->CoverEdgeSegment.fStart[0];
    } else {
      float fLength = Actor_GetForwardLength(spactor) * 2.0f;
      float fDiameter = Actor_GetWidth(spactor);
      fWidth = fDiameter > fLength ? fDiameter : fLength;
    }
    fWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);
    if (SegmentArray.size == 0) {
      CombatCoverSegment segment;
      segment.pCoverLocation = 0;
      segment.fStart = -fCombatCoverReservationRadius_uValue_str;
      segment.fEnd = CoverEdge.fLength + fCombatCoverReservationRadius_uValue_str;
      SegmentArray.Add(segment);
    }
    for (unsigned int i = 0; i < SegmentArray.size; ++i) {
      CombatCoverSegment &rSegment = SegmentArray[i];
      if (!rSegment.pCoverLocation) {
        float fOffset = apCoverLocation->fCoverOffset;
        float fHalf = fWidth * 0.5f - fReservationEpsilon;
        if (fOffset - fHalf >= rSegment.fStart && !(fHalf + fOffset > rSegment.fEnd)) {
          ReserveCoverSegment(apCoverLocation, i, fWidth);
          bReserved = true;
          break;
        }
      }
    }
  }
  return bReserved;
}
}   // namespace ns_CombatCoverReservation_ReserveCover_CombatCoverLocation

// @f4 0x1410050f0  game/ai/combat/CombatCoverMap.cpp:668
namespace ns_CombatCoverMap_ReserveCover_CombatCoverEdge {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1410063d0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatCoverEdge {
public:
    unsigned int GetID() const { return uiID; }

    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t fLength;
    unsigned int uiID;
    uint64_t unk50;
};

class CombatCoverLocation;
class CombatCoverSearch;

class CombatCoverReservation {
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    CombatCoverLocation* ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset);

    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t SegmentArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
};

class CombatCoverMap {
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset);

    uint64_t unk00;
    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410050f0
CombatCoverLocation* CombatCoverMap::ReserveCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset)
{
    BSAutoWriteLock lock(Lock);

    CombatCoverReservation* preservation;
    if (!CoverMap.GetAt(arCoverEdge.GetID(), preservation)) {
        preservation = new CombatCoverReservation(arCoverEdge);
        CoverMap.SetAt(arCoverEdge.GetID(), preservation);
    }
    return preservation->ReserveCover(arCoverEdgeSegment, apCoverSearch, afCoverOffset);
}
}   // namespace ns_CombatCoverMap_ReserveCover_CombatCoverEdge

// @f4 0x1410052a0  game/ai/combat/CombatCoverMap.cpp:685
namespace ns_CombatCoverMap_UnreserveCover {


namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}



struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    // GetAt, GetAtImpl, RemoveAt and RemoveImpl follow the symbol map; their bodies and parameters are reasoned.
    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class CombatObject : public NiRefObject
{
};


class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];  // the edge's two end points
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];

    unsigned int QCoverKey() const { return uiCoverKey; }   // accessor name is a guess (Q prefix as in CombatCoverLocation::QCoverType)
};

class CombatCoverLocation : public CombatObject
{
public:
    CombatCoverEdge CoverEdge;
};

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's static buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // the memory manager's init state


// BSTArrayBase and BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};


class CombatCoverReservation
{
public:
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    bool UnreserveCover(CombatCoverLocation* apCoverLocation);

    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;
};

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    void UnreserveCover(CombatCoverLocation* apCoverLocation);

    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410052a0
void CombatCoverMap::UnreserveCover(CombatCoverLocation* apCoverLocation)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(Lock);
    CombatCoverReservation* pReservation;
    if (CoverMap.GetAtImpl(apCoverLocation->CoverEdge.QCoverKey(), pReservation)
        && pReservation->UnreserveCover(apCoverLocation))
    {
        delete pReservation;
        CoverMap.RemoveImpl(apCoverLocation->CoverEdge.QCoverKey());
    }
}
}   // namespace ns_CombatCoverMap_UnreserveCover

// @f4 0x141005410  game/ai/combat/CombatCoverMap.cpp:705
namespace ns_CombatCoverMap_ReserveCover_CombatCoverLocation {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1410063d0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatCoverEdge {
public:
    unsigned int GetID() const { return uiID; }

    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t fLength;
    unsigned int uiID;
    uint64_t unk50;
};

class CombatCoverLocation {
public:
    const CombatCoverEdge& GetCoverEdge() const { return CoverEdge; }

    uint64_t unk00;
    uint64_t unk08;
    CombatCoverEdge CoverEdge;
};

class CombatCoverReservation {
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool ReserveCover(CombatCoverLocation* apCoverLocation);

    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t SegmentArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
};

class CombatCoverMap {
public:
    bool ReserveCover(CombatCoverLocation* apCoverLocation);

    uint64_t unk00;
    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141005410
bool CombatCoverMap::ReserveCover(CombatCoverLocation* apCoverLocation)
{
    BSAutoWriteLock lock(Lock);

    CombatCoverReservation* preservation;
    if (!CoverMap.GetAt(apCoverLocation->GetCoverEdge().GetID(), preservation)) {
        preservation = new CombatCoverReservation(apCoverLocation->GetCoverEdge());
        CoverMap.SetAt(apCoverLocation->GetCoverEdge().GetID(), preservation);
    }
    return preservation->ReserveCover(apCoverLocation);
}
}   // namespace ns_CombatCoverMap_ReserveCover_CombatCoverLocation

// @f4 0x1410055a0  game/ai/combat/CombatCoverMap.cpp:724
namespace ns_CombatCoverMap_FindUnreservedSegment {
namespace BSCRC32 {
    void GenerateCRC(uint32_t& aruiCRC, uint32_t auiData, uint32_t auiSeed);
}



class CombatCoverLocation;
class CombatCoverSegment;

class CombatCoverReservation {
public:
    void FindUnreservedSegment(float afOffset, CombatCoverSegment& arSegment) const;
};

class CombatCoverSegment {
public:
    CombatCoverSegment(float afStart = 0.0f, float afEnd = 0.0f)
        : pCoverLocation(0), fStart(afStart), fEnd(afEnd) {}

    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};


template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* pNext;
    };

    const Entry* GetEntryAt(const Entry* apEntries, uint32_t auiIndex) const {
        return apEntries ? &apEntries[auiIndex] : 0;
    }

    const Entry* GetAt(const Entry* apEntries, uint32_t auiHash, Key aKey) const {
        const Entry* pFound = 0;
        if (apEntries) {
            const Entry* pEntry = GetEntryAt(apEntries, auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext != 0) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(Key aKey, Value& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const Entry* pSentinel;
    uint64_t unk20;
    const Entry* pEntries;
};

class CombatCoverMap {
public:
    void FindUnreservedSegment(CombatCoverEdge const& arCoverEdge, float afOffset, CombatCoverSegment& arSegment) const;

    uint64_t unk00;
    BSTHashMap<uint32_t, CombatCoverReservation*> CoverMap;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410055a0
void CombatCoverMap::FindUnreservedSegment(CombatCoverEdge const& arCoverEdge, float afOffset, CombatCoverSegment& arSegment) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);
    arSegment = CombatCoverSegment(0.0f, arCoverEdge.fLength);
    CombatCoverReservation* pReservation = 0;
    if (CoverMap.GetAt(arCoverEdge.uiCoverKey, pReservation)) {
        pReservation->FindUnreservedSegment(afOffset, arSegment);
    }
}
}   // namespace ns_CombatCoverMap_FindUnreservedSegment

// @f4 0x141005690  game/ai/combat/CombatCoverMap.cpp:738
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatCoverMap_ValidateCoverEdges {
// src: PC_PDB_2019 0x141005690 (name, locals, class layouts of CombatCoverMap, CombatCoverEdge,
// CombatCoverReservation, BSTScatterTableBase and BSTScatterTableEntry)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
    void GenerateCRC(uint32_t& result, uint32_t data, uint32_t seed);   // src: PC_PDB_2019 0x141b107a0
}



// src: PC_PDB_2019 BSTScatterTableEntry<unsigned int,CombatCoverReservation *,BSTScatterTableDefaultKVStorage>
struct CoverMapEntry {
    uint32_t Key;
    CombatCoverReservation* Value;
    CoverMapEntry* pNext;
};

// An entry before the end whose chain link is null is a free slot.
static bool IsEmptySlot(const CoverMapEntry* entry, const CoverMapEntry* end)
{
    return entry < end && !entry->pNext;
}

struct CoverMapTable;

// BSTScatterTableKernel<...CombatCoverReservation *...>::SetAt<NoOpPreviousValueFunctor>  src: PC_PDB_2019 0x1410063d0
bool BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(CoverMapTable* table, CoverMapEntry* entries, uint32_t hash, const uint32_t& key,
                   CombatCoverReservation* const& value, NoOpPreviousValueFunctor& functor);
// BSTScatterTableBase<...CombatCoverReservation *...>::Rehash  src: PC_PDB_2019 0x141007800
void BSTScatterTableBase_Rehash_CombatCoverReservation(CoverMapTable* table);

// src: PC_PDB_2019 BSTScatterTableBase<...CombatCoverReservation *...> (0x28 bytes)
struct CoverMapTable {
    static uint32_t CalculateHash(uint32_t key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }

    void Insert(uint32_t key, CombatCoverReservation* value)
    {
        uint32_t hash = CalculateHash(key);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(this, pTable, hash, key, value, functor))
            BSTScatterTableBase_Rehash_CombatCoverReservation(this);
    }

    uint32_t pad00;
    uint32_t uiSize;                      // +0x04
    uint32_t uiFree;                      // +0x08
    uint32_t uiLastFree;                  // +0x0c
    CoverMapEntry* pTerminator;           // +0x10
    uint64_t pad18;
    CoverMapEntry* pTable;                // +0x20
};

// BSScrapArray<CombatCoverReservation *>
struct ReservationArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ReservationArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    CombatCoverReservation** begin()
    {
        CombatCoverReservation** first;
        if (!size)
            first = 0;
        else
            first = static_cast<CombatCoverReservation**>(data);
        return first;
    }
    CombatCoverReservation** end()
    {
        CombatCoverReservation** last;
        if (!size)
            last = 0;
        else
            last = static_cast<CombatCoverReservation**>(data) + size;
        return last;
    }
    void Add(CombatCoverReservation* const& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity,
                                          sizeof(CombatCoverReservation*));
        if (index != 0xffffffff)
            new (static_cast<CombatCoverReservation**>(data) + index) CombatCoverReservation*(item);
    }
};

// src: PC_PDB_2019 CombatCoverMap (0x40 bytes)
class CombatCoverMap {
public:
    void ValidateCoverEdges();

    void* pad00;                          // BSTSingletonSDM base
    void* pad08;                          // BSTHashMap head
    CoverMapTable CoverMap;               // +0x10
    void* Lock;                           // +0x38 BSReadWriteLock
};

void CombatCoverMap::ValidateCoverEdges()
{
    ReservationArray updatedReservationArray;
    CoverMapTable* coverMap = &CoverMap;

    // Walk the cover map; reservations whose edge changed are taken out and re-inserted under their new key below.
    CoverMapEntry* entry = 0;
    CoverMapEntry* tableEnd = 0;
    if (coverMap->pTable) {
        tableEnd = coverMap->pTable + coverMap->uiSize;
        entry = coverMap->pTable;
        while (IsEmptySlot(entry, tableEnd))
            ++entry;
    }

    while (entry != (coverMap->pTable ? coverMap->pTable + coverMap->uiSize : 0)) {
        CombatCoverReservation* reservation = 0;
        if (entry)
            reservation = entry->Value;
        if (reservation->ValidateCoverEdge()) {
            updatedReservationArray.Add(reservation);
            // Remove the entry at the walk position (the table's inline erase).
            if (entry) {
                CoverMapEntry* next = entry->pNext;
                if (next) {
                    CoverMapEntry* freed;
                    if (next == coverMap->pTerminator) {
                        // last in its chain: unlink it from the chain that starts at its home bucket
                        uint32_t hash;
                        BSCRC32::GenerateCRC(hash, entry->Key, 0);
                        CoverMapEntry* prev = &coverMap->pTable[hash & (coverMap->uiSize - 1)];
                        if (prev != entry) {
                            while (prev->pNext != entry)
                                prev = prev->pNext;
                            prev->pNext = coverMap->pTerminator;
                        }
                        freed = entry;
                        ++entry;
                    } else {
                        // pull the chain's next entry into this slot; stay here unless that entry was already visited
                        entry->Key = next->Key;
                        entry->Value = next->Value;
                        entry->pNext = next->pNext;
                        freed = next;
                        if (next < entry)
                            ++entry;
                    }
                    freed->pNext = 0;
                    ++coverMap->uiFree;
                }
                while (IsEmptySlot(entry, tableEnd))
                    ++entry;
            }
        } else {
            do {
                ++entry;
            } while (entry < tableEnd && !entry->pNext);
        }
    }

    // Re-insert under the current cover key, growing the table until the insert succeeds.
    for (CombatCoverReservation* reservation : updatedReservationArray)
        coverMap->Insert(reservation->CoverEdge.uiCoverKey, reservation);
}
}   // namespace ns_CombatCoverMap_ValidateCoverEdges
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142ab7c70  game/ai/combat/CombatCoverMap.cpp:21
namespace ns_init_bDebugCombatCoverReservations {
// src: PC_PDB_2019 0x142ab7c70: bDebugCombatCoverReservations. One definition, two functions: its dynamic initializer 0x142ab7c70 and its atexit
// destructor 0x142be9ff0.
SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);
}   // namespace ns_init_bDebugCombatCoverReservations

// @f4 0x142be9ff0
// src: PC_PDB_2019 0x142ab7c70: bDebugCombatCoverReservations. One definition, two functions: its dynamic initializer 0x142ab7c70 and its atexit
// destructor 0x142be9ff0.
SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);
