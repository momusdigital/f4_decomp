// Functions of bspathfinding/BSPathingLOSGridMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14251c770  bspathfinding/BSPathingLOSGridMap.cpp:345
namespace ns_BSPathingLOSGrid_SetLocationSeen {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T* begin() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int index) const { return begin()[index]; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    unsigned int GetGridIndicesForTriangle(unsigned short triangle, BSScrapArray<unsigned int>& indices) const;
};

class BSPathingLocation {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navMesh) const;
    unsigned short GetTriangleIndex() const { return triangleIndex; }

private:
    unsigned char locationData[0x28];
    unsigned short triangleIndex;
};

class BSPathingLOSGridCell {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);
};

class LOSGridCellArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    BSPathingLOSGridCell* const& operator[](unsigned int index) const {
        return static_cast<BSPathingLOSGridCell* const*>(data)[index];
    }
};

class BSPathingLOSGrid {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);

private:
    virtual ~BSPathingLOSGrid();
    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251c770
bool BSPathingLOSGrid::SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen) {
    BSTSmartPointer<BSNavmesh> spmesh;
    bool changed = false;
    if (arLocation.GetNavMesh(spmesh)) {
        BSScrapArray<unsigned int> gridCells;
        spmesh->GetGridIndicesForTriangle(arLocation.GetTriangleIndex(), gridCells);
        const unsigned int gridSize = cells.GetSize();
        for (unsigned int index = 0, count = gridCells.GetSize(); index < count; ++index) {
            const unsigned int cellIndex = gridCells[index];
            if (cellIndex < gridSize) {
                if (cells[cellIndex]->SetLocationSeen(arLocation, abSeen))
                    changed = true;
            }
        }
    }
    return changed;
}
}   // namespace ns_BSPathingLOSGrid_SetLocationSeen

// @f4 0x14251ebe0  bspathfinding/BSPathingLOSGridMap.cpp:654
namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Read {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct BSPathingLOSGridArray {
    BSPathingLOSGridArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSNavmeshInfo;
class BSPathingLOSGrid {
public:
    BSPathingLOSGrid()
    {
        pNavMeshInfo = 0;
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void Slot0();
    virtual void Initialize(void* owner);

    BSPathingLOSGridArray array;
    BSNavmeshInfo* pNavMeshInfo;
};

// Creates a line-of-sight grid from the pool, stores it in the output slot and initialises it with the owner.
bool BSPathingStream_Trait_BSPathingLOSGrid_Read(void* arStream, BSPathingLOSGrid** arpRetGrid)
{
    BSPathingLOSGrid* grid = new BSPathingLOSGrid;
    *arpRetGrid = grid;
    grid->Initialize(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Read

// @f4 0x14251ee20  bspathfinding/bspathingstreamhelper.h:289
namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGrid {
class BSPathingLOSGrid;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
};

struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
struct GridArray : Allocation, Count {};

class BSPathingLOSGrid {
public:
  BSPathingLOSGrid() : pData(0) {}
  virtual ~BSPathingLOSGrid();
  virtual bool Read(BSPathingStreamRead &arStream);
  static void *operator new(size_t bytes) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  GridArray Cells;
  BSNavmeshInfo* pData;
};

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
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern void BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid(const unsigned &, BSPathingLOSGrid *const &);
extern bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue, const unsigned &aKey,
                          BSPathingLOSGrid *const &aValue, GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSPathingLOSGrid(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable> GridMap;
template <> class BSPathingStream::Trait<GridMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, GridMap &arRetVal);
};

// src: PC_PDB_2019 0x14251ee20
bool BSPathingStream::Trait<GridMap>::Read(BSPathingStreamRead &arStream, GridMap &arRetVal) {
  GridTable &map = arRetVal.table;
  typedef GridTable::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned key;
    arStream.ReadUnsigned(key);
    BSPathingLOSGrid *val = new BSPathingLOSGrid;
    val->Read(arStream);
    const unsigned hash = GridTable::Hash(key);
    GridTable::NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(&map, map.entries, hash, key, val, functor))
      BSTScatterTableBase_Rehash_BSPathingLOSGrid(&map);
  }
  return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGrid
