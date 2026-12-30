// Functions of bspathfinding/BSPathingLOSGridMap in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSPathingLocation.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSPathingStreamRead.h"
#include "BSTArray_inst.h"
#include "types/BSPathingLOSMap.h"
#include "types/BSNavmeshInfo.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSPathingLOSGrid.h"
#include "types/BSPathingLOSGridCell.h"
#include "types/BSPathingStreamWrite.h"
#include "enums/BSContainer.h"

// @f4 0x14251b6d0  bspathfinding/BSPathingLOSGridMap.cpp:529
namespace ns_BSPathingLOSGridMap_SetLOSMapFromSeenTriangles {
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long references;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->references))
      delete mesh;
  }
};
extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *, unsigned);
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct MeshArena : BSTObjectArenaScrapAlloc {
  struct Page {
    MeshPointer meshes[32];
    Page *next;
  };
  Page *head, **appendLink, *tail, *freePages;
  MeshPointer *back, *front;
  unsigned count;
  MeshArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0),
        count(0) {}
  void Add(const MeshPointer &mesh) {
    if (!tail || back == tail->meshes + 32) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
        tail = page;
      } else
        tail = 0;
      back = reinterpret_cast<MeshPointer *>(tail);
      front = front ? front : back;
    }
    ++count;
    MeshPointer *slot = back++;
    if (slot)
      new (slot) MeshPointer(mesh);
  }
  void BSTObjectArena_dtor_BSNavmesh();
};
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *grid;
    Entry *next;
  };
  void *policy;
  unsigned hashPolicy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *p, Entry *end) { return p < end && !p->next; }
  struct Iterator {
    Entry *p, *end;
    Iterator(const GridTable &table) : p(0), end(0) {
      if (table.entries) {
        end = table.entries + table.capacity;
        p = table.entries;
        while (Empty(p, end))
          ++p;
      }
    }
    Iterator() : p(0), end(0) {}
  };
};
class BSPathingLOSGridMap {
public:
  void *methods;
  GridTable NavMeshToLOSGridMap;
  float fPercentSeen;
  char centerAndRadii[0x3c];
  BSReadWriteLock Lock;
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo *, MeshPointer &);
extern bool BSPathingLOSMap_Setup(BSPathingLOSMap *, const MeshArena &);
extern bool BSPathingLOSGrid_SetLOSMapFromSeenTriangles(BSPathingLOSGrid *,
                          BSTSmartPointer<BSPathingLOSMap> &);
// src: PC_PDB_2019 0x14251b6d0
bool BSPathingLOSGridMap::SetLOSMapFromSeenTriangles(
    BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
  BSReadWriteLock_LockForRead(&Lock);
  MeshArena loadedNavMeshes;
  GridTable::Iterator it;
  {
    GridTable::Iterator first(NavMeshToLOSGridMap);
    it.p = first.p;
    it.end = first.end;
    GridTable::Entry *bound = it.end;
    GridTable::Entry *&pos = it.p;
    while (it.p != NavMeshToLOSGridMap.End()) {
      BSPathingLOSGrid *grid = 0;
      if (it.p)
        grid = it.p->grid;
      MeshPointer spmesh;
      if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer(grid->pNavMeshInfo, spmesh))
        loadedNavMeshes.Add(spmesh);
      do {
        ++pos;
      } while (it.p < bound && !it.p->next);
    }
  }
  BSPathingLOSMap_Setup(aspLOSMap.ptr, loadedNavMeshes);
  GridTable::Iterator first(NavMeshToLOSGridMap);
  it.p = first.p;
  it.end = first.end;
  GridTable::Entry *bound = it.end;
  GridTable::Entry *&pos = it.p;
  while (it.p != NavMeshToLOSGridMap.End()) {
    BSPathingLOSGrid *grid = 0;
    if (it.p)
      grid = it.p->grid;
    MeshPointer spmesh;
    if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer(grid->pNavMeshInfo, spmesh))
      BSPathingLOSGrid_SetLOSMapFromSeenTriangles(grid, aspLOSMap);
    do {
      ++pos;
    } while (it.p < bound && !it.p->next);
  }
  BSReadWriteLock_UnlockRead(&Lock);
  loadedNavMeshes.BSTObjectArena_dtor_BSNavmesh();
  return true;
}
}   // namespace ns_BSPathingLOSGridMap_SetLOSMapFromSeenTriangles

// @f4 0x14251b9a0  bspathfinding/BSPathingLOSGridMap.cpp:585
namespace ns_BSPathingLOSGridMap_SetSeenTrianglesFromLOSMap {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();

    BSNavmeshInfo* QNavmeshInfo();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

template <class T>
struct NavmeshArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class BSPathingLOSMap {
public:
    char pad00[0x38];
    NavmeshArray<BSNavmesh*> Navmeshes;
    uint32_t pad50;
    uint32_t uiSeen;
    uint32_t uiUnseen;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSNavmeshInfo* apInfo);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    char pad[0x28];
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Hash hash_policy;
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;

    void Rehash();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pTerminator;
    uint64_t unk18;
    entry_type* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int aHashValue, const key_type& aKey) const
    {
        const entry_type* result = 0;
        if (apTable) {
            const entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != this->pTerminator);
            }
        }
        return result;
    }
    entry_type* BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(entry_type* apTable);
    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int aHashValue, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor)
    {
        if (!apTable)
            return false;
        entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
        if (!entry->pNext) {
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
            --this->uiFree;
            return true;
        }
        entry_type* p = entry;
        do {
            if (p->key == aKey) {
                p->value = aValue;
                return true;
            }
            p = p->pNext;
        } while (p != this->pTerminator);
        entry_type* fresh = BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(apTable);
        if (!fresh)
            return false;
        unsigned int hash = Traits::hash_policy::CalculateHash(entry->key);
        entry_type* home = &apTable[hash & (this->uiSize - 1)];
        if (entry == home) {
            fresh->key = aKey;
            fresh->value = aValue;
            fresh->pNext = entry->pNext;
            entry->pNext = fresh;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
            home->pNext = fresh;
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
        }
        return true;
    }
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Kernel;

    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        const typename Kernel::entry_type* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    __forceinline void SetAt(Key aKey, const Value& aValue)
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pTable, hash, aKey, aValue, functor))
            this->Rehash();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BSPathingLOSGridMap {
public:
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    uint64_t unk00;
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

// src: PC_PDB_2019 0x14251b9a0
bool BSPathingLOSGridMap::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap)
{
    Lock.LockForWrite();
    for (uint32_t i = 0; i < aspLOSMap->Navmeshes.uiSize; ++i) {
        BSNavmesh* pnavmesh = aspLOSMap->Navmeshes.pData[i];
        if (pnavmesh)
            pnavmesh->IncRef();
        BSPathingLOSGrid* pgrid;
        if (!NavMeshToLOSGridMap.GetAt(pnavmesh->GetID(), pgrid)) {
            pgrid = new BSPathingLOSGrid(pnavmesh->QNavmeshInfo());
            NavMeshToLOSGridMap.SetAt(pnavmesh->GetID(), pgrid);
        }
        pgrid->SetSeenTrianglesFromLOSMap(aspLOSMap);
        pnavmesh->DecRef();
    }
    uint32_t total = aspLOSMap->uiUnseen + aspLOSMap->uiSeen;
    fPercentSeen = total ? (float)aspLOSMap->uiSeen / (float)total : 1.0f;
    Lock.UnlockWrite();
    return true;
}
}   // namespace ns_BSPathingLOSGridMap_SetSeenTrianglesFromLOSMap

// @f4 0x14251bea0  bspathfinding/BSPathingLOSGridMap.cpp:482
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGridMap_Setup {
#define BSTARRAY_SPECIAL_MEMBERS
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  // Slot zero takes a deletion flag and runs without a second null check.
  virtual void *ScalarDeletingDestructor(unsigned flags) = 0;
  virtual unsigned QNavmeshID() const = 0;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
};
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
template <class T, class A, unsigned N> class BSTObjectArena : private A {
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **append;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned count;

public:
  struct const_iterator {
    const T *pos;
    const Page *page;
    const_iterator(const T *p, const Page *b) : pos(p), page(b) {}
    const_iterator(const const_iterator &it)
        : pos(it.pos), page(it.page) {}
    const_iterator &operator++() {
      if (++pos >= page->entries + N) {
        page = page->next;
        if (page)
          pos = page->entries;
      }
      return *this;
    }
    const T &operator*() const { return *pos; }
    bool operator!=(const const_iterator &it) const { return pos != it.pos; }
  };
  const_iterator begin() const {
    return beginPos == endPos ? end()
                              : const_iterator(head ? beginPos : 0, head);
  }
  const_iterator end() const {
    const T *p = endPos;
    if (tail && p >= tail->entries + N && tail->next)
      p = tail->next->entries;
    return const_iterator(p, 0);
  }
};

typedef BSTObjectArena<MeshPointer, BSTObjectArenaScrapAlloc, 32> MeshArena;
class BSPathingLOSGrid {
public:
  virtual ~BSPathingLOSGrid();
  void Setup(const MeshPointer &);
  struct GridCells : BSTArrayHeapAllocator, BSTArrayBase {
  } LOSGridCells;
  BSNavmeshInfo *pNavMeshInfo;
  BSPathingLOSGrid(const MeshPointer &mesh) : pNavMeshInfo(0) {
    Setup(mesh);
  }
  // Allocation can return null, in which case construction is skipped.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *value;
    Entry *next;
  };
  struct NoOpPreviousValueFunctor {};
  static unsigned Hash(const unsigned &aKey) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, aKey, 0);
    return hash;
  }
  bool GetAt(const unsigned &key, BSPathingLOSGrid *&grid) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      grid = found->value;
    return valid;
  }
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

extern bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(
    GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue,
    const unsigned &aKey, BSPathingLOSGrid *const &aValue,
    GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSPathingLOSGrid(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
class BSPathingLOSGridMap {
  virtual ~BSPathingLOSGridMap();
  BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable>
      NavMeshToLOSGridMap;
  float fPercentSeen;
  BSPathingLocation Center;
  float fRadius;
  float fSightRadius;
  BSReadWriteLock Lock;
  unsigned iRefCount;

protected:
  bool Setup(const MeshArena &aNavMeshes);
};
// src: PC_PDB_2019 0x14251bea0
bool BSPathingLOSGridMap::Setup(const MeshArena &aNavMeshes) {
  BSReadWriteLock *lock = &Lock;
  BSReadWriteLock_LockForWrite(lock);
  for (const MeshPointer &entry : aNavMeshes) {
    MeshPointer spmesh(entry);
    BSPathingLOSGrid *pgrid;
    BSNavmesh *mesh = spmesh.pPtr;
    GridTable &table = NavMeshToLOSGridMap.table;
    if (table.GetAt(mesh->QNavmeshID(), pgrid)) {
      pgrid->Setup(spmesh);
    } else {
      pgrid = new BSPathingLOSGrid(spmesh);
      unsigned key = mesh->QNavmeshID();
      const unsigned hash = GridTable::Hash(key);
      GridTable::NoOpPreviousValueFunctor handler;
      while (!BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(&table, table.entries, hash, key, pgrid, handler))
        BSTScatterTableBase_Rehash_BSPathingLOSGrid(&table);
    }
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&mesh->uiRefCount)))
      spmesh.pPtr->ScalarDeletingDestructor(1);
  }
  BSReadWriteLock_UnlockWrite(lock);
  return true;
}
}   // namespace ns_BSPathingLOSGridMap_Setup
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251c1c0  bspathfinding/BSPathingLOSGridMap.cpp:267
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGrid_Setup_BSTSmartPointer {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingStreamWrite;

class BSNavmesh;
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* navMesh);

// src: PC_PDB_2019 0x1424b6fa0
class BSNavmesh {
public:
    uint32_t GetGridCellCount() const;
    BSNavmeshInfo* QNavmeshInfo() { return BSNavmesh_QNavmeshInfo(this); }
};

// src: PC_PDB_2019 0x14251c1c0
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x14251c1c0 and shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void SetAllocSize(uint32_t count)
    {
        const uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase::SetAllocSize(allocator, capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        uint32_t index;
        {
            const uint32_t capacity = this->capacity;
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
        }
        new (static_cast<T*>(this->data) + index) T(value);
    }
};

// src: PC_PDB_2019 0x14251dd60 (class and constructor), reasoned member names
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell(BSNavmeshInfo* navMeshInfo, uint32_t cellIndex)
    {
        hasSeenTriangles = false;
        pNavMeshInfo = navMeshInfo;
        index = cellIndex;
    }

    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

private:
    bool hasSeenTriangles;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* pNavMeshInfo;
    uint32_t index;
};

// src: PC_PDB_2019 0x14251c1c0
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    void Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh);

private:
    BSTArray<BSPathingLOSGridCell*> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// src: PC_PDB_2019 0x14251c1c0
void BSPathingLOSGrid::Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
    const uint32_t cellCount = aspNavMesh->GetGridCellCount();
    if (pNavMeshInfo && LOSGridCells.size == cellCount)
        return;

    LOSGridCells.Clear();
    LOSGridCells.SetAllocSize(cellCount);
    uint32_t cellIndex = 0;
    if (cellCount) {
        do {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager& manager = MemoryManager_Instance_cbuffer;
            void* memory = manager.Allocate(sizeof(BSPathingLOSGridCell), 0, false);
            LOSGridCells.Add(new (memory) BSPathingLOSGridCell(
                aspNavMesh->QNavmeshInfo(), cellIndex));
        } while (++cellIndex < cellCount);
    }
    pNavMeshInfo = aspNavMesh->QNavmeshInfo();
}
}   // namespace ns_BSPathingLOSGrid_Setup_BSTSmartPointer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251c400  bspathfinding/BSPathingLOSGridMap.cpp:304
namespace ns_BSPathingLOSGrid_SetLOSMapFromSeenTriangles {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { T::Release(pointer); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    static void Release(BSNavmesh* navmesh)
    {
        if (navmesh && _InterlockedDecrement(&navmesh->refCount) == 0)
            delete navmesh;
    }
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned gridIndex) const;

private:
    volatile long refCount;
};

class BSNavmeshInfo {
public:
    unsigned navmeshID;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;
};

struct BSPathingLOSGridCell {
    virtual ~BSPathingLOSGridCell();
    bool allSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    unsigned gridIndex;
};


class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map);

private:
    BSTArray<BSPathingLOSGridCell*> cells;
};

// src: PC_PDB_2019 0x14251c400
bool BSPathingLOSGrid::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& aspLOSMap)
{
    for (unsigned i = 0; i < cells.size; ++i) {
        const BSPathingLOSGridCell* cell = cells[i];
        char* visibility = aspLOSMap->GetArrayForNavMesh(cell->navmeshInfo->navmeshID);
        if (!visibility)
            continue;

        const BSNavmeshInfo* info = cell->navmeshInfo;
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!info->GetNavMesh(navmesh))
            continue;

        const BSTArray<unsigned short>* triangles = navmesh->GetTrianglesForGridCell(cell->gridIndex);
        if (!triangles)
            continue;

        const unsigned seenCount = cell->seenTriangles.size;
        if (seenCount != 0) {
            const unsigned triangleCount = triangles->size;
            const unsigned count = seenCount < triangleCount ? seenCount : triangleCount;
            for (unsigned j = 0; j < count; ++j)
                visibility[(*triangles)[j]] = cell->seenTriangles[j];
        } else if (cell->allSeen) {
            for (unsigned j = 0; j < triangles->size; ++j)
                visibility[(*triangles)[j]] = 3;
        } else {
            for (unsigned j = 0; j < triangles->size; ++j) {
                const unsigned short triangle = (*triangles)[j];
                if (visibility[triangle] == 0x7f)
                    visibility[triangle] = 0;
            }
        }
    }
    return true;
}
}   // namespace ns_BSPathingLOSGrid_SetLOSMapFromSeenTriangles

// @f4 0x14251c580  bspathfinding/BSPathingLOSGridMap.cpp:316
namespace ns_BSPathingLOSGrid_SetSeenTrianglesFromLOSMap {
// Reference count of an intrusively counted object.  src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14251f360 (for T = char)
    bool SetSize(uint32_t newSize);

    void Clear(bool freeMemory)
    {
        if (this->data) {
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// A navigation mesh.  src: RTTI
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);

    // src: PC_PDB_2019 0x1424b6fb0
    const BSTArray<uint16_t>* GetTrianglesForGridCell(uint32_t cellIndex) const;
};

// Identifies a navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    // src: PC_PDB_2019 0x14250edb0
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};


// One cell of a line-of-sight grid.  src: RTTI
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();

    // src: PC_PDB_2019 0x14251cbc0
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
    {
        char* losValues = losMap.object->GetArrayForNavMesh(navmeshInfo->navmeshID);
        if (!losValues) {
            return false;
        }
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!navmeshInfo->GetNavMesh(navmesh)) {
            return false;
        }
        const BSTArray<uint16_t>* triangles = navmesh.object->GetTrianglesForGridCell(gridCellIndex);
        if (!triangles) {
            return false;
        }
        seenTriangles.Clear(false);
        seenTriangles.SetSize(triangles->size);
        allSeen = true;
        for (uint32_t i = 0; i < triangles->size; ++i) {
            seenTriangles[i] = losValues[(*triangles)[i]];
            if (seenTriangles[i] <= 0 || seenTriangles[i] >= 0x7F) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.Clear(true);
        }
        return true;
    }

    bool allSeen;                  // 08
    BSTArray<char> seenTriangles;  // 10
    BSNavmeshInfo* navmeshInfo;    // 28
    uint32_t gridCellIndex;        // 30
};

// A grid of line-of-sight cells.  src: RTTI
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    // src: PC_PDB_2019 0x14251c580
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    BSTArray<BSPathingLOSGridCell*> cells;  // 08
};

// src: PC_PDB_2019 0x14251c580
bool BSPathingLOSGrid::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    for (uint32_t i = 0; i < cells.size; ++i) {
        cells[i]->SetSeenTrianglesFromLOSMap(losMap);
    }
    return true;
}
}   // namespace ns_BSPathingLOSGrid_SetSeenTrianglesFromLOSMap

// @f4 0x14251ca80  bspathfinding/BSPathingLOSGridMap.cpp:52
namespace ns_BSPathingLOSGridCell_SetLOSMapFromSeenTriangles {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned int cellID) const;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& mesh) const;
    unsigned int navmeshID;
};


class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& losMap);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251ca80
bool BSPathingLOSGridCell::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& aspLOSMap) {
    const unsigned int navmeshID = navmesh->navmeshID;
    char* visibility = aspLOSMap->GetArrayForNavMesh(navmeshID);
    if (!visibility)
        return false;

    BSTSmartPointer<BSNavmesh> spmesh;
    if (!navmesh->GetNavMesh(spmesh))
        return false;

    const BSTArray<unsigned short>* triangles = spmesh->GetTrianglesForGridCell(cellID);
    if (!triangles)
        return false;

    enum { kUnseen = 0, kSeen = 3, kUnknown = 0x7f };
    if (seenTriangles.size) {
        const unsigned int count = seenTriangles.size < triangles->size ? seenTriangles.size : triangles->size;
        for (unsigned int index = 0; index < count; ++index)
            visibility[(*triangles)[index]] = seenTriangles[index];
    } else if (allTrianglesSeen) {
        for (unsigned int index = 0; index < triangles->size; ++index)
            visibility[(*triangles)[index]] = kSeen;
    } else {
        for (unsigned int index = 0; index < triangles->size; ++index) {
            const unsigned short triangle = (*triangles)[index];
            if (visibility[triangle] == kUnknown)
                visibility[triangle] = kUnseen;
        }
    }
    return true;
}
}   // namespace ns_BSPathingLOSGridCell_SetLOSMapFromSeenTriangles

// @f4 0x14251cbc0  bspathfinding/BSPathingLOSGridMap.cpp:106
namespace ns_BSPathingLOSGridCell_SetSeenTrianglesFromLOSMap {
// Fills a grid cell's per-triangle seen values from a line-of-sight map.

// The engine's dynamic array.  src: PC_PDB_2019 (template name and members)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize);

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->data) {
            size = 0;
        }
    }

    void FreeMemory()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// A navigation mesh.  src: PC_PDB_2019
class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);

    const BSTArray<uint16_t, BSTArrayHeapAllocator>* GetTrianglesForGridCell(uint32_t cell) const;

    long refCount;
};

// The handle of a loaded navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};



// One navmesh's part of a line-of-sight grid.  src: PC_PDB_2019
class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    bool allSeen;
    BSTArray<char, BSTArrayHeapAllocator> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t gridCell;
};

// src: PC_PDB_2019 0x14251cbc0
bool BSPathingLOSGridCell::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& aspLOSMap)
{
    uint32_t navmeshID = navmeshInfo->navmeshID;
    char* losValues = aspLOSMap->GetArrayForNavMesh(navmeshID);
    if (!losValues) {
        return false;
    }

    bool result;
    BSTSmartPointer<BSNavmesh> spmesh;
    const BSTArray<uint16_t, BSTArrayHeapAllocator>* triangles;
    if (navmeshInfo->GetNavMesh(spmesh) && (triangles = spmesh.get()->GetTrianglesForGridCell(gridCell)) != 0) {
        seenTriangles.Clear();
        seenTriangles.SetSize(triangles->GetSize());
        allSeen = true;
        for (uint32_t i = 0; i < triangles->GetSize(); ++i) {
            seenTriangles.GetData()[i] = losValues[triangles->GetData()[i]];
            if (static_cast<uint8_t>(seenTriangles.GetData()[i] - 1) > 125) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.FreeMemory();
        }
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSPathingLOSGridCell_SetSeenTrianglesFromLOSMap

// @f4 0x14251cdb0  bspathfinding/BSPathingLOSGridMap.cpp:174
namespace ns_BSPathingLOSGridCell_SetLocationSeen {
// A reference-counted object (count at +8) deleted through its virtual destructor.
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long refCount;      // 0x08
};

// Strong pointer to a Shared object.
struct SharedPtr
{
    BSNavmesh* object;

    SharedPtr() : object(0) {}
    ~SharedPtr()
    {
        BSNavmesh* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

// BSTArray<uint16_t>.
struct IdArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// BSTArray<int8_t>.
struct FlagArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

struct BSPathingLocation
{
    char pad00[0x28];
    uint16_t id;                 // 0x28
};

struct Source;
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(Source* source, SharedPtr* result);
IdArray* BSNavmesh_GetTrianglesForGridCell(BSNavmesh* object, uint32_t id);
void BSTArray_char_BSTArrayHeapAllocator_SetSize(FlagArray* array, uint32_t count);

struct BSPathingLOSGridCell
{
    void* vtable;                // 0x00
    bool bAllSeen;                // 0x08
    char pad09[7];
    FlagArray flags;   // 0x10
    Source* pNavMeshInfo;    // 0x28
    uint32_t id;                 // 0x30

    bool BSPathingLOSGridCell_SetLocationSeen(BSPathingLocation* key, bool set);
};

// Updates the flag of key (-1 = key, 1 = other; set gives 1). When rebuild is pending, the flag array is rebuilt from
// the source's id list instead, unless set is true. Returns false when the source has no list or key is absent.
bool BSPathingLOSGridCell::BSPathingLOSGridCell_SetLocationSeen(BSPathingLocation* arLocation, bool abSeen)
{
    SharedPtr spmesh;
    if (!BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pNavMeshInfo, &spmesh))
        return false;
    IdArray* ids = BSNavmesh_GetTrianglesForGridCell(spmesh.object, id);
    if (bAllSeen)
    {
        if (abSeen)
            return true;
        bAllSeen = false;
        BSTArray_char_BSTArrayHeapAllocator_SetSize(&flags, ids->base.size);
        for (uint32_t i = 0; i < ids->base.size; ++i)
        {
            if (((uint16_t*)ids->allocator.data)[i] == arLocation->id)
                ((int8_t*)flags.allocator.data)[i] = -1;
            else
                ((int8_t*)flags.allocator.data)[i] = 1;
        }
        return true;
    }
    if (ids->base.size != flags.base.size)
        return false;
    for (uint32_t i = 0; i < ids->base.size; ++i)
    {
        if (((uint16_t*)ids->allocator.data)[i] == arLocation->id)
        {
            ((int8_t*)flags.allocator.data)[i] = abSeen ? 1 : -1;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingLOSGridCell_SetLocationSeen

// @f4 0x14251d070  bspathfinding/BSPathingLOSGridMap.cpp:291
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGridMap_lambda_cf1976af_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingLOSGridCell;

// src: reasoned name for the heap-backed storage of the triangle visibility flags.
struct SeenTriangleArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PC_PDB_2019 0x14251d320 (BSTArray<char, BSTArrayHeapAllocator>::CopyTo).
bool BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(const SeenTriangleArray* source, SeenTriangleArray* destination);

// src: RTTI. Member names describe the visibility state and its navmesh cell.
class BSPathingLOSGridCell
{
public:
    BSPathingLOSGridCell()
    {
        allSeen = false;
        navmeshInfo = nullptr;
        navmeshCellIndex = UINT32_MAX;
    }

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool allSeen;
    SeenTriangleArray seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t navmeshCellIndex;
};

// src: reasoned name for the array of cell pointers owned by the grid.
struct LOSGridCellArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Add(BSPathingLOSGridCell* const& cell)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(cell));
        if (index != UINT32_MAX)
            new (static_cast<BSPathingLOSGridCell**>(data) + index) BSPathingLOSGridCell*(cell);
        return index;
    }
};

// src: RTTI.
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251d070
struct LOSGridCellCopy
{
    BSPathingLOSGrid* destination;
};

int BSPathingLOSGridMap_lambda_cf1976af_operator_call(const LOSGridCellCopy* copier, BSPathingLOSGridCell* apLOSGridCell)
{
    BSPathingLOSGridCell* cell = new BSPathingLOSGridCell;
    BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(&apLOSGridCell->seenTriangles, &cell->seenTriangles);
    cell->allSeen = apLOSGridCell->allSeen;
    cell->navmeshInfo = apLOSGridCell->navmeshInfo;
    cell->navmeshCellIndex = apLOSGridCell->navmeshCellIndex;
    copier->destination->cells.Add(cell);
    return BSContainer::Continue;
}
}   // namespace ns_BSPathingLOSGridMap_lambda_cf1976af_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251dc90  bspathfinding/BSPathingLOSGridMap.h:250
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGrid_ctor_BSNavmeshInfo {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14251dc90 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, slots, layouts)


// src: PDB 1.10.155 (member, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0); a private stand-in until include/ has it
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PDB 1.10.155 (member, constructor, destructor); the intrusive count is let go at the end, and the object
// deleted with the last reference
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (GetNavMesh and its parameter); a private stand-in until include/ has it
class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aReturnNavMeshPtr) const;
};


// src: PDB 1.10.155 (members, the constructor, Setup's two overloads, the virtual functions); a private stand-in
// until include/ has it
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo);
    virtual ~BSPathingLOSGrid();

    void Setup(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavMesh);
    void Setup(BSNavmeshInfo* apNavMeshInfo);

    virtual void Read(BSPathingStreamRead& aStream);
    virtual void Write(BSPathingStreamWrite& aStream) const;

private:
    BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// Takes the navmesh info and builds the grid from its navmesh; without a navmesh the grid keeps no navmesh info.
void BSPathingLOSGrid::Setup(BSNavmeshInfo* apNavMeshInfo)
{
    pNavMeshInfo = apNavMeshInfo;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    if (!pNavMeshInfo->GetNavMesh(spmesh))
        pNavMeshInfo = 0;
    else
        Setup(spmesh);
}

// A line-of-sight grid over the navmesh of the given navmesh info.
BSPathingLOSGrid::BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo)
{
    Setup(apNavMeshInfo);
}
}   // namespace ns_BSPathingLOSGrid_ctor_BSNavmeshInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251e000  bspathfinding/BSPathingLOSGridMap.h:266
namespace ns_BSPathingLOSGrid_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};


class CellArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~CellArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


// src: PC_PDB_2019 0x14251e000
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    CellArray LOSGridCells;   // 0x08
    BSNavmeshInfo* pNavMeshInfo;        // 0x20
};

BSPathingLOSGrid::~BSPathingLOSGrid()
{
    for (uint32_t i = 0; i < LOSGridCells.size; i++)
    {
        BSPathingLOSGridCell* cell = ((BSPathingLOSGridCell**)LOSGridCells.data)[i];
        if (cell)
            delete cell;
    }
}
}   // namespace ns_BSPathingLOSGrid_dtor

// @f4 0x14251ec90  bspathfinding/BSPathingLOSGridMap.cpp:381
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Read {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;


class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    BSPathingLOSGridCell() { bAllSeen = false; pNavMeshInfo = 0; iNavMeshGridCellIndex = ~0u; }
    bool bAllSeen;
    BSTArray<char, BSTArrayHeapAllocator> SeenTriangleList;
    BSNavmeshInfo* pNavMeshInfo;
    unsigned int iNavMeshGridCellIndex;
};

class BSPathingStream {
public:
    template <class T> class Trait {
    public:
        static bool Read(BSPathingStreamRead& arStream, T& arpRetGridCell);
    };
};

// src: PC_PDB_2019 0x14251ec90
template <> bool BSPathingStream::Trait<BSPathingLOSGridCell*>::Read(BSPathingStreamRead& arStream, BSPathingLOSGridCell*& arpRetGridCell)
{
    arpRetGridCell = new BSPathingLOSGridCell;
    arpRetGridCell->Read(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Read
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
