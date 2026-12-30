// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "shared/TESChildCell.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/PathingCellInfo.h"
#include "shared/NavMeshInfo.h"
#include "BSTArray_inst.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingDoor.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/TESObjectCELL.h"

// @f4 0x14074ee50  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1114
namespace ns_NavMeshInfoMap_GetAllNavMeshInfo {
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  void Clear() {
    if (data)
      size = 0;
    size = 0;
  }
  void Reserve(unsigned n) {
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(this, &functor, capacity, n, sizeof(T));
  }
  void Add(const T &value) {
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class ReadLockGuard {
  BSReadWriteLock *lock;

public:
  ReadLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BSNavmeshInfo;
struct Entry {
  unsigned key;
  BSNavmeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
};
struct Iterator {
  Entry *cur;
  Entry *end;
  bool atEmpty() const { return cur < end && !cur->next; }
  Iterator(const InfoTable &t) : cur(0), end(0) {
    if (t.entries) {
      cur = t.entries;
      end = t.entries + t.capacity;
      while (atEmpty())
        ++cur;
    }
  }
  void GetNext(BSNavmeshInfo *&value) {
    if (cur)
      value = cur->value;
    do {
      ++cur;
    } while (cur < end && !cur->next);
  }
};
class BSNavmeshInfoMap {
public:
  virtual void
  GetAllNavMeshInfo(BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *) = 0;
};
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
  char mapState[0x78];
  InfoTable InfoMap;
  char otherMaps[0x30];
  BSReadWriteLock MapLock;

public:
  virtual void GetAllNavMeshInfo(
      BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray);
};

// src: PC_PDB_2019 0x14074ee50
void NavMeshInfoMap::GetAllNavMeshInfo(
    BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray) {
  ReadLockGuard guard(MapLock);
  apReturnArray->Clear();
  apReturnArray->Reserve(InfoMap.capacity - InfoMap.freeCount);
  Iterator it(InfoMap);
  while (it.cur != InfoMap.end()) {
    BSNavmeshInfo *pinfo;
    it.GetNext(pinfo);
    apReturnArray->Add(pinfo);
  }
}
}   // namespace ns_NavMeshInfoMap_GetAllNavMeshInfo

// @f4 0x14074f3c0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1675
namespace ns_NavMeshInfoMap_ForEach {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}




class NavMeshInfo : public BSNavmeshInfo {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual ~IVisitor();
        virtual BSContainer::ForEachResult Visit(BSNavmeshInfo* info) = 0;
    };

    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*>* infos);
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo* start, BSTArray<BSNavmeshInfo*>* infos);
    virtual void ForEach(IVisitor& visitor);

private:
    unsigned char interfaceState[8];
};

template <class Key, class Value> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

public:
    class Iterator {
    public:
        Iterator(Entry* current, Entry* end) : current(current), end(end) {}
        explicit Iterator(Entry* end) : current(end), end(end) {}

        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator& operator++()
        {
            do {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        Value GetValue() const
        {
            Value value = nullptr;
            if (current)
                value = current->value;
            return value;
        }

    private:
        Entry* current;
        Entry* end;
    };

    Iterator begin() const
    {
        Entry* storage = entries;
        Entry* current = nullptr;
        Entry* limit = nullptr;
        if (storage) {
            current = storage;
            limit = storage + capacity;
            bool finished;
            do {
                finished = current >= limit || current->next != nullptr;
                if (!finished)
                    ++current;
            } while (!finished);
        }
        return Iterator(current, limit);
    }

    Iterator end() const { return Iterator(entries ? entries + capacity : nullptr); }

private:
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;
};

class PrecomputedNavmeshInfoPathMap {
    unsigned char state[0x48];
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
public:
    virtual void ForEach(IVisitor& visitor);

private:
    PrecomputedNavmeshInfoPathMap precomputedPaths;
    bool precomputedPathsReady;
    BSTArray<BSNavmeshInfo*> loadedInfos;
    unsigned char loadedInfoState[8];
    BSTHashMap<unsigned int, NavMeshInfo*> meshInfos;
    unsigned char cellKeyMap[0x30];
    BSReadWriteLock meshInfosLock;
    bool cellKeyMapReady;
};

// src: PC_PDB_2019 0x14074f3c0
void NavMeshInfoMap::ForEach(IVisitor& arVisitor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(meshInfosLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    auto it = meshInfos.begin();
    while (it != meshInfos.end() && result == BSContainer::kContinue) {
        result = arVisitor.Visit(it.GetValue());
        ++it;
    }
}
}   // namespace ns_NavMeshInfoMap_ForEach

// @f4 0x14074f4d0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:688
namespace ns_NavMeshInfoMap_AddNavMeshInfo {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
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

// @f4-second-body 0x140751d50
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo {
public:
    unsigned int GetID() const { return uiID; }

    unsigned int uiID;
};

class NavMeshInfo : public BSNavmeshInfo {
};

class NavMeshInfoMap {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetChanged(bool abChanged);

    void AddNavMeshInfo(NavMeshInfo* apNavMeshInfo);

private:
    void AddInfoToCellKeyMap(BSNavmeshInfo* apInfo);

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t AllPaths_pBuffer;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t InfoToIndexMap_pTerminator;
    uint64_t unk068;
    uint64_t InfoToIndexMap_pTable;
    uint64_t unk078;
    uint64_t StaleNavmeshInfos_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable> InfoMap;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t CKNavMeshInfoMap_pTerminator;
    uint64_t unk0E8;
    uint64_t CKNavMeshInfoMap_pTable;
    BSReadWriteLock MapLock;
    bool bInit;
};

// src: PC_PDB_2019 0x14074f4d0
void NavMeshInfoMap::AddNavMeshInfo(NavMeshInfo* apNavMeshInfo)
{
    AutoMemContext context(0x49);
    BSAutoWriteLock lock(MapLock);

    InfoMap.table.SetAt(apNavMeshInfo->GetID(), apNavMeshInfo);
    if (bInit)
        AddInfoToCellKeyMap(apNavMeshInfo);
    SetChanged(true);
}
}   // namespace ns_NavMeshInfoMap_AddNavMeshInfo

// @f4 0x14074f610  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:714
namespace ns_NavMeshInfoMap_RemoveNavMeshInfo {
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 73; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct WriteLockGuard {
  BSReadWriteLock *lock;
  explicit WriteLockGuard(BSReadWriteLock &l) : lock(&l) {
    BSReadWriteLock_LockForWrite(lock);
  }
  ~WriteLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class BSNavmeshInfo;
template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned size() const { return capacity - freeCount; }
};
class NavMeshInfoMap;
extern void NavMeshInfoMap_RemoveInfoFromCellKeyMap(NavMeshInfoMap *self, BSNavmeshInfo *apNavMeshInfo);
class NavMeshInfoMap {
  struct Methods {
    void *formMethods[41];
    void (*SetAltered)(NavMeshInfoMap *, bool);
  } *methods;
  char formAndStaleData[0x90];
  BSTHashMap<unsigned, BSNavmeshInfo *> InfoMap;
  BSTHashMap<unsigned __int64, void *> CKNavMeshInfoMap;
  BSReadWriteLock MapLock;

public:
  void RemoveNavMeshInfo(unsigned auiNavMeshID);
};

// src: PC_PDB_2019 0x14074f610
void NavMeshInfoMap::RemoveNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteLockGuard guard(MapLock);
  typedef BSTHashMap<unsigned, BSNavmeshInfo *>::Entry Entry;
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, auiNavMeshID, 0);
  Entry *found = 0;
  if (InfoMap.entries) {
    Entry *cursor = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiNavMeshID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != InfoMap.sentinel);
    }
  }
  bool hit = found != 0;
  BSNavmeshInfo *info;
  if (hit)
    info = found->value;
  if (hit) {
    unsigned eraseHash;
    BSCRC32_GenerateCRC_2(eraseHash, auiNavMeshID, 0);
    if (InfoMap.entries) {
      Entry *entry =
          InfoMap.entries + ((InfoMap.capacity - 1) & size_t(eraseHash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == auiNavMeshID) {
            Entry *next = entry->next;
            if (next == InfoMap.sentinel) {
              if (previous)
                previous->next = InfoMap.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++InfoMap.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != InfoMap.sentinel);
      }
    }
    if (CKNavMeshInfoMap.size())
      NavMeshInfoMap_RemoveInfoFromCellKeyMap(this, info);
    methods->SetAltered(this, true);
  }
}
}   // namespace ns_NavMeshInfoMap_RemoveNavMeshInfo

// @f4 0x14074f7d0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:736
namespace ns_NavMeshInfoMap_DeleteNavMeshInfo {
class BSNavmeshInfo;
class NavMeshInfoMap;
class TESFile;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue);
extern void NavMeshInfoMap_RemoveInfoFromCellKeyMap(NavMeshInfoMap *self,
                          class BSNavmeshInfo *apNavMeshInfo);
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern bool TESFile_GetMaster(TESFile const *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);

extern __declspec(thread) unsigned etMemContextS;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 73; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *l) : lock(l) { BSReadWriteLock_LockForWrite(l); }
  ~WriteGuard() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct MeshPtr {
  NavMesh *ptr;
  MeshPtr() : ptr(0) {}
  ~MeshPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
  void Set(NavMesh *p) {
    if (p) {
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    }
  }
};
class BSNavmeshInfo {
public:
  char info[0x40];
  BSNavmesh *pNavMesh;
  void *pBounds, *spCell;
  bool GetNavMesh(MeshPtr &out) {
    if (pNavMesh)
      out.Set(static_cast<NavMesh *>(pNavMesh));
    return pNavMesh != 0;
  }
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  ~NavMeshInfo();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
struct Entry {
  unsigned key;
  NavMeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Lookup(unsigned key, NavMeshInfo *&value) {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & size_t(crc));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
};
struct MapMethods {
  void (*methods[0x148 / 8])();
  void (*SetAltered)(NavMeshInfoMap *, bool);
};
class NavMeshInfoMap {
  MapMethods *vtable;
  char formAndStale[0xa0 - 8];
  InfoTable InfoMap;
  char CKNavMeshInfoMap[0x30];
  BSReadWriteLock MapLock;

public:
  void DeleteNavMeshInfo(unsigned auiNavMeshID);
};
// src: PC_PDB_2019 0x14074f7d0
void NavMeshInfoMap::DeleteNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteGuard guard(&MapLock);
  NavMeshInfo *info;
  if (InfoMap.Lookup(auiNavMeshID, info)) {
    if (info->spCell)
      NavMeshInfoMap_RemoveInfoFromCellKeyMap(this, info);
    bool altered = false;
    MeshPtr mesh;
    if (info->GetNavMesh(mesh)) {
      TESFile *file = TESForm_GetFile(mesh.ptr, 0);
      if (file && TESFile_GetMaster(file))
        altered = true;
    }
    delete info;
    {
      unsigned crc;
      BSCRC32_GenerateCRC_2(crc, auiNavMeshID, 0);
      if (InfoMap.entries) {
        Entry *e = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(crc));
        if (e->next) {
          Entry *prev = 0;
          do {
            if (e->key == auiNavMeshID) {
              Entry *next = e->next;
              if (next == InfoMap.sentinel) {
                if (prev)
                  prev->next = InfoMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                next->next = 0;
              }
              ++InfoMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != InfoMap.sentinel);
        }
      }
    }
    if (altered)
      vtable->SetAltered(this, true);
  }
}
}   // namespace ns_NavMeshInfoMap_DeleteNavMeshInfo

// @f4 0x14074fa90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:770
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshInfoMap_Clear {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
};

template<class T> struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSNavmeshInfo;
class NavMeshInfo {
public:
    ~NavMeshInfo();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> InfoArray;
extern void ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(InfoArray&, bool);
extern void BSTScatterTableKernel_NoOpFunctor_NavMeshInfo(unsigned const&, NavMeshInfo* const&);
extern void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo(uint64_t const&, InfoArray* const&);

template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    struct Entry { K key; V value; Entry* next; };
    uint64_t allocatorState;
    unsigned reserved, capacity, freeCount, freeOffset;
    const Entry* sentinel;
    uint64_t allocator;
    Entry* entries;

    Entry* End() const { return entries ? entries + capacity : 0; }

    struct Iterator {
        Entry* current;
        Entry* end;
        explicit Iterator(const BSTHashMap& table) : current(0), end(0) {
            if (table.entries) {
                current = table.entries;
                end = table.End();
                SkipEmpty();
            }
        }
        bool AtEmpty() const { return current < end && !current->next; }
        void SkipEmpty() { while (AtEmpty()) ++current; }
        void Next(V& value) {
            if (current) value = current->value;
            do {
                ++current;
            } while (AtEmpty());
        }
    };
    void Clear(void (*visit)(const K&, const V&)) {
        Entry* entry = entries;
        if (entry) {
            for (unsigned remaining = capacity; remaining; ++entry) {
                --remaining;
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = 0;
                }
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }
};

class NavMeshInfoMap : public TESForm {
public:
    char navmeshMapBases[88];
    bool bUpdateAll;
    InfoArray StaleNavmeshInfos;
    typedef BSTHashMap<unsigned, NavMeshInfo*, BSTDefaultScatterTable> InfoTable;
    InfoTable InfoMap;
    typedef BSTHashMap<uint64_t, InfoArray*, BSTDefaultScatterTable> ArrayTable;
    ArrayTable CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;
    void Clear();
};

// src: PC_PDB_2019 0x14074fa90
void NavMeshInfoMap::Clear() {
    MemoryContext context(0x49);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(MapLock);
        ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(StaleNavmeshInfos, true);
        NavMeshInfo* pinfo;
        for (InfoTable::Iterator it(InfoMap); it.current != InfoMap.End();) {
            it.Next(pinfo);
            delete pinfo;
        }
        InfoMap.Clear(BSTScatterTableKernel_NoOpFunctor_NavMeshInfo);
        InfoArray* parray;
        for (ArrayTable::Iterator it(CKNavMeshInfoMap); it.current != CKNavMeshInfoMap.End();) {
            it.Next(parray);
            delete parray;
        }
        CKNavMeshInfoMap.Clear(BSTScatterTableKernel_NoOpFunctor_BSTArray_BSNavmeshInfo);
        SetAltered(true);
    }
}
}   // namespace ns_NavMeshInfoMap_Clear
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140750c90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1206
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshInfoMap_AddInfoToCellKeyMap {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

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

// @f4-second-body 0x140751ec0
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

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (static_cast<T*>(array.data)[i] == item)
            found = i;
    }
    return found;
}

// @f4-second-body 0x1407514d0
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t index = Find(arArray, arItem);
    if (index == 0xffffffff)
        index = arArray.Add(arItem);
    return index;
}


class TESWorldSpace : public TESForm {
};



class PathingCell : public BSPathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;

    PathingCellInfo Info;
};

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};


class NavMeshInfoMap {
public:
    typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> InfoArray;

    void AddInfoToCellKeyMap(BSNavmeshInfo* apNavMeshInfo);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t AllPaths_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t InfoToIndexMap_pTerminator;
    uint64_t unk68;
    uint64_t InfoToIndexMap_pTable;
    uint64_t unk78;
    uint64_t StaleNavmeshInfos_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t InfoMap_pTerminator;
    uint64_t unkB8;
    uint64_t InfoMap_pTable;
    BSTHashMap<unsigned __int64, InfoArray*, BSTDefaultScatterTable> CKNavMeshInfoMap;
};

// src: PC_PDB_2019 0x140750c90
void NavMeshInfoMap::AddInfoToCellKeyMap(BSNavmeshInfo* apNavMeshInfo)
{
    AutoMemContext context(0x49);

    TESObjectCELL* pInterior = static_cast<PathingCell*>(apNavMeshInfo->spCell.get())->GetInteriorCell();
    uint32_t uiCellID = pInterior ? pInterior->iFormID : static_cast<PathingCell*>(apNavMeshInfo->spCell.get())->Info.uiCellID;
    PathingCell* pCell = static_cast<PathingCell*>(apNavMeshInfo->spCell.get());
    uint32_t uiSpaceID = 0;
    if (!pCell->GetInteriorCell())
        uiSpaceID = pCell->GetWorldSpace()->iFormID;
    unsigned __int64 uikey = ((unsigned __int64)uiSpaceID << 32) | uiCellID;

    InfoArray* thearray;
    if (CKNavMeshInfoMap.GetAt(uikey, thearray)) {
        AddUnique(*thearray, apNavMeshInfo);
    } else {
        thearray = new InfoArray;
        thearray->Add(apNavMeshInfo);
        CKNavMeshInfoMap.SetAt(uikey, thearray);
    }
}
}   // namespace ns_NavMeshInfoMap_AddInfoToCellKeyMap
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140750ee0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1238
namespace ns_NavMeshInfoMap_RemoveInfoFromCellKeyMap {
class TESObjectCELL {
public:
  char form[0x14];
  unsigned formID;
};
class TESWorldSpace {
public:
  char form[0x14];
  unsigned formID;
};
class PathingCell {
public:
  char state[0x14];
  unsigned cellKey;
};
class BSNavmeshInfo {
public:
  char navmeshData[0x50];
  PathingCell *spCell;
};
extern TESObjectCELL *PathingCell_GetInteriorCell(const PathingCell *);
extern TESWorldSpace *PathingCell_GetWorldSpace(const PathingCell *);
typedef unsigned __int64 CellKey;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, CellKey, unsigned);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 73; }
  ~MemoryContext() { etMemContextS = previous; }
};
class InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
extern void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Remove(InfoArray *, unsigned, unsigned);
extern void *BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(InfoArray *, unsigned);
struct Entry {
  CellKey key;
  InfoArray *value;
  Entry *next;
};
struct CellKeyMap {
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(CellKey key) const {
    unsigned crc;
    BSCRC32_GenerateCRC_uint64(crc, key, 0);
    if (!entries)
      return 0;
    return entries + ((capacity - 1) & size_t(crc));
  }
};
class NavMeshInfoMap {
  char formAndNavmeshMaps[0xc8];
  CellKeyMap CKNavMeshInfoMap;
  void RemoveInfoFromCellKeyMap(BSNavmeshInfo *);
};
// src: PC_PDB_2019 0x140750ee0
void NavMeshInfoMap::RemoveInfoFromCellKeyMap(BSNavmeshInfo *apNavMeshInfo) {
  MemoryContext context;
  TESObjectCELL *interior = PathingCell_GetInteriorCell(apNavMeshInfo->spCell);
  unsigned cell = interior ? interior->formID : apNavMeshInfo->spCell->cellKey;
  PathingCell *p = apNavMeshInfo->spCell;
  if (!p)
    return;
  unsigned world;
  if (PathingCell_GetInteriorCell(p))
    world = 0;
  else {
    TESWorldSpace *space = PathingCell_GetWorldSpace(p);
    if (!space)
      return;
    world = space->formID;
  }
  CellKey key = (CellKey(world) << 32) | cell;
  CellKeyMap &map = CKNavMeshInfoMap;
  Entry *e = [&]() -> Entry * {
    Entry *cursor = map.bucket(key);
    if (!cursor || !cursor->next)
      return 0;
    do {
      if (cursor->key == key)
        break;
      cursor = cursor->next;
      if (!cursor)
        break;
      if (cursor == map.sentinel)
        return 0;
    } while (cursor);
    return cursor;
  }();
  if (e) {
    InfoArray *arr = e->value;
    if (arr) {
      int index = -1;
      for (unsigned i = 0; i < arr->size && index == -1; ++i)
        if (static_cast<BSNavmeshInfo **>(arr->data)[i] == apNavMeshInfo)
          index = i;
      if (index != -1) {
        BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Remove(arr, index, 1);
        if (!arr->size) {
          unsigned crc;
          BSCRC32_GenerateCRC_uint64(crc, key, 0);
          if (map.entries) {
            Entry *e = map.entries + ((map.capacity - 1) & size_t(crc));
            if (e->next) {
              Entry *prev = 0;
              do {
                if (e->key == key) {
                  arr = e->value;
                  Entry *next = e->next;
                  if (next == map.sentinel) {
                    if (prev)
                      prev->next = map.sentinel;
                    e->next = 0;
                  } else {
                    e->next = 0;
                    memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                  }
                  ++map.freeCount;
                  break;
                }
                prev = e;
                e = e->next;
              } while (e != map.sentinel);
            }
          }
          if (arr)
            BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(arr, 1);
        }
      }
    }
  }
}
}   // namespace ns_NavMeshInfoMap_RemoveInfoFromCellKeyMap

// @f4 0x140754de0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1822
namespace ns_ClearPrecomputedPathFlag_Visit {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
struct BSTSmartPointer {
    T* pPtr;
};


class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetAltered(bool abAltered);
};


template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

struct NavmeshInfoEntry {
    unsigned int uiKey;
    unsigned int uiPad04;
    NavMeshInfo* pValue;
    NavmeshInfoEntry* pNext;
};

class NavMeshInfoMap {
public:
    uint64_t ullBase[19];
    uint32_t uiUnk98;
    uint32_t uiUnk9C;
    uint32_t uiUnkA0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    NavmeshInfoEntry* pTerminator;
    uint64_t ullUnkB8;
    NavmeshInfoEntry* pTable;
    uint64_t ullUnkC8[6];
    BSReadWriteLock kLock;

    unsigned int CalcHash(unsigned int auiKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    NavmeshInfoEntry* FindEntryInChain(NavmeshInfoEntry* apEntry, unsigned int auiKey) const {
        NavmeshInfoEntry* pFound = 0;
        if (apEntry != 0 && apEntry->pNext != 0) {
            do {
                if (apEntry->uiKey == auiKey) {
                    pFound = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry != 0 && apEntry != pTerminator);
        }
        return pFound;
    }

    bool GetAt(unsigned int auiKey, NavMeshInfo*& arpValue) const {
        unsigned int uiHash = CalcHash(auiKey);
        if (pTable != 0) {
            NavmeshInfoEntry* pEntry = FindEntryInChain(&pTable[uiHash & (uiSize - 1)], auiKey);
            if (pEntry != 0) {
                arpValue = pEntry->pValue;
                return true;
            }
        }
        return false;
    }
};

class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_2;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo) = 0;
    };
};

namespace {

struct ClearPrecomputedPathFlag : BSNavmeshInfoMap::IVisitor {
    virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo);
};

// src: PC_PDB_2019 0x140754de0
BSContainer::ForEachResult ClearPrecomputedPathFlag::Visit(const BSNavmeshInfo& arInfo) {
    unsigned int uiKey = arInfo.NavMeshID;
    NavMeshInfo* pInfo = 0;
    NavMeshInfoMap* pMap = tes_2->GetNavMeshInfoMap();
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kGuard(pMap->kLock);
        pMap->GetAt(uiKey, pInfo);
    }
    if ((pInfo->uiFlags & 0x40) != 0) {
        pInfo->uiFlags &= ~0x40;
        pInfo->SetAltered(true);
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_ClearPrecomputedPathFlag_Visit
