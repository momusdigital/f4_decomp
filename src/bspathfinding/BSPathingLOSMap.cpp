// Functions of bspathfinding/BSPathingLOSMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include "NiPoint3.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/Member38_Object.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14251f740  bspathfinding/BSPathingLOSMap.cpp:37
namespace ns_BSPathingLOSMap_ctor {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern char BSTScatterTableKernel_deadbeef[4];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct LOSMapHash {
    LOSMapHash() : unk0c(0), unk10(0), unk14(0), sentinel(BSTScatterTableKernel_deadbeef), unk28(0), unk30(0) {}
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    char* sentinel;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct LOSArray {
    LOSArray() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk4c;
};

class BSPathingLOSMap {
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);

    LOSMapHash map;
    LOSArray navMeshes;
    uint64_t unk50;
    uint32_t iTotalTrianglesUnseen;
    uint16_t unk5c;
    NiPoint3 center;
    float radius;
    uint32_t iRefCount;
};

// src: PC_PDB_2019 0x14251f740
BSPathingLOSMap::BSPathingLOSMap(NiPoint3 aCenter, float afRadius)
    : unk50(0), iTotalTrianglesUnseen(0), unk5c(0), center(aCenter), radius(afRadius), iRefCount(0)
{
}
}   // namespace ns_BSPathingLOSMap_ctor

// @f4 0x14251f7e0  bspathfinding/BSPathingLOSMap.cpp:43
namespace ns_BSPathingLOSMap_dtor {
struct BSPathingLOSMap;

struct Member8_Object
{
	char data[0x28];
};

struct BSPathingLOSMap
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 pTriangleScores;
	Member38_Object k38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void*);
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*);

void BSPathingLOSMap_dtor(BSPathingLOSMap* apThis)
{
	unsigned __int64 u302 = apThis->pTriangleScores;
	if (u302)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u302, false);
	}
	BSTArray_dtor_BSTSmartPointer_BSNavmesh(&apThis->k38);
	BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&apThis->k8);
}
}   // namespace ns_BSPathingLOSMap_dtor

// @f4 0x14251f850  bspathfinding/BSPathingLOSMap.cpp:52
namespace ns_BSPathingLOSMap_Setup {
class MemoryManager;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  long refCount;
  struct MeshDataArray : BSTArrayHeapAllocator, BSTArrayBase {};
  MeshDataArray Vertices;
  MeshDataArray Triangles;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
template <class T, class Alloc, int N> class BSTObjectArena {
public:
  struct Page {
    T elements[N];
    Page *next;
  };
  struct Iterator {
    T *entry;
    Page *page;
    Iterator(T *item, Page *block) : entry(item), page(block) {}
    void advance() {
      if (++entry >= page->elements + N) {
        page = page->next;
        if (page)
          entry = page->elements;
      }
    }
  };
  void *allocator;
  Page *first;
  Page **tailLink;
  Page *last;
  Page *freeBlocks;
  T *endPos;
  T *beginPos;
  Iterator end() const {
    T *limit = endPos;
    if (last && limit >= last->elements + N && last->next)
      limit = last->next->elements;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(first ? beginPos : 0, first);
  }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;
struct MeshOffsets {
  void *allocator;
  struct Kernel {
    struct NoOpPreviousValueFunctor {};
    size_t metadata[4];
    void *entries;
  } kernel;
};
struct MeshAllocatorCall {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
struct MeshArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(BSNavmesh *mesh) {
    MeshAllocatorCall functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = this->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        this->capacity, sizeof(MeshPtr));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      MeshPtr *slot = static_cast<MeshPtr *>(this->data) + index;
      if (slot) {
        slot->ptr = mesh;
        _InterlockedIncrement(&mesh->refCount);
      }
    }
  }
};
class BSPathingLOSMap {
public:
  MeshOffsets NavMeshToOffsetMap;
  char *pTriangleScores;
  MeshArray NavMeshes;
  unsigned iTotalTriangleCount;
  bool Setup(const MeshArena &);
};
inline MemoryManager *ScoreAllocator() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x14251f850
bool BSPathingLOSMap::Setup(const MeshArena &aNavMeshes) {
  iTotalTriangleCount = 0;
  MeshArena::Iterator cursor = aNavMeshes.begin();
  MeshArena::Iterator end = aNavMeshes.end();
  for (; cursor.entry != end.entry; cursor.advance()) {
    BSNavmesh *mesh = cursor.entry->ptr;
    if (mesh)
      _InterlockedIncrement(&mesh->refCount);
    unsigned id = mesh->QNavmeshID(), hash;
    BSCRC32_GenerateCRC_2(hash, id, 0);
    MeshOffsets::Kernel::NoOpPreviousValueFunctor previousValueHandler;
    MeshOffsets::Kernel &kernel = NavMeshToOffsetMap.kernel;
    const unsigned savedHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&kernel, kernel.entries, savedHash, id,
                          iTotalTriangleCount, &previousValueHandler))
      BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&kernel);
    iTotalTriangleCount += mesh->Triangles.size;
    NavMeshes.Append(mesh);
    if (_InterlockedDecrement(&mesh->refCount) == 0)
      delete mesh;
  }
  char *previous = pTriangleScores;
  if (previous)
    MemoryManager_Deallocate(ScoreAllocator(), previous, false);
  size_t count = iTotalTriangleCount;
  pTriangleScores =
      static_cast<char *>(MemoryManager_Allocate(ScoreAllocator(), count, 0, false));
  for (unsigned i = 0; i < iTotalTriangleCount; ++i)
    pTriangleScores[i] = 127;
  return true;
}
}   // namespace ns_BSPathingLOSMap_Setup

// @f4 0x14251fb30  bspathfinding/BSPathingLOSMap.cpp:111
namespace ns_BSPathingLOSMap_GetNavMeshAndTriangleForIndex {
extern "C" long _InterlockedIncrement(long volatile* Addend);
extern "C" long _InterlockedDecrement(long volatile* Addend);

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, uint32_t auiVal, uint32_t auiInit);
}

class BSIntrusiveRefCounted {
public:
    volatile long m_uiRefCount;
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pPtr;

    BSTSmartPointer& operator=(T* p) {
        if (p != m_pPtr) {
            T* old = m_pPtr;
            if (p) {
                p->IncRef();
            }
            m_pPtr = p;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct BSTScatterTableEntry {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry* next;
};

class OffsetTable {
public:
    uint8_t unk00[0x0c];
    uint32_t m_uiSize;
    uint8_t unk10[0x18 - 0x10];
    BSTScatterTableEntry* m_pSentinel;
    uint8_t unk20[0x28 - 0x20];
    BSTScatterTableEntry* m_pEntries;
    uint8_t unk30[0x38 - 0x30];

    bool GetAt(uint32_t key, uint32_t& outVal) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        BSTScatterTableEntry* entry = nullptr;
        if (m_pEntries) {
            BSTScatterTableEntry* cur = &m_pEntries[crc & (m_uiSize - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        entry = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_pSentinel);
            }
        }
        bool found = (entry != nullptr);
        if (found) {
            outVal = entry->value;
        }
        return found;
    }
};

class BSPathingLOSMap {
public:
    OffsetTable m_offsets;
    BSNavmesh** m_pNavmeshes;
    uint64_t unk40;
    uint32_t m_uiNumNavmeshes;

    bool GetNavMeshAndTriangleForIndex(uint32_t uiIndex, BSTSmartPointer<BSNavmesh>& spNavmesh, uint16_t& rusTri) const;
};

bool BSPathingLOSMap::GetNavMeshAndTriangleForIndex(uint32_t aiIndex, BSTSmartPointer<BSNavmesh>& aRetNavMesh, uint16_t& aRetTriangle) const {
    if (m_uiNumNavmeshes == 0) {
        return false;
    }
    uint32_t prevOffset = 0;
    uint32_t i = 0;
    for (; i < m_uiNumNavmeshes; ++i) {
        uint32_t navId = m_pNavmeshes[i]->GetNavmeshID();
        uint32_t startOffset = 0;
        if (!m_offsets.GetAt(navId, startOffset)) {
            return false;
        }
        if (startOffset > aiIndex) {
            break;
        }
        prevOffset = startOffset;
    }
    aRetTriangle = static_cast<uint16_t>(aiIndex - prevOffset);
    aRetNavMesh = m_pNavmeshes[i - 1];
    return true;
}
}   // namespace ns_BSPathingLOSMap_GetNavMeshAndTriangleForIndex

// @f4 0x14251fc60  bspathfinding/BSPathingLOSMap.cpp:149
namespace ns_BSPathingLOSMap_GetUnseenNavMeshAndTriangle {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual unsigned GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                next->IncRef();
            pointer = next;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
private:
    T* pointer;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSPathingLOSMap {
public:
    bool GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, unsigned short& triangle) const;

private:
    BSTHashMap<unsigned, unsigned> offsets;
    bool GetNavMeshAndTriangle(unsigned index, BSTSmartPointer<BSNavmesh>& navmesh,
                              unsigned short& triangle) const {
        if (!navmeshes.size)
            return false;
        unsigned previousOffset = 0;
        unsigned meshIndex = 0;
        for (; meshIndex < navmeshes.size; ++meshIndex) {
            unsigned offset;
            if (!offsets.GetAt(navmeshes[meshIndex]->GetNavmeshID(), offset))
                return false;
            if (offset > index)
                break;
            previousOffset = offset;
        }
        triangle = static_cast<unsigned short>(index - previousOffset);
        navmesh = navmeshes[meshIndex - 1];
        return true;
    }
    signed char* visibility;
    BSTArray<BSTSmartPointer<BSNavmesh> > navmeshes;
    unsigned visibilityCount;
};

// src: PC_PDB_2019 0x14251fc60
bool BSPathingLOSMap::GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& aRetNavMesh,
                                                unsigned short& aRetTriangle) const {
    if (!navmeshes.size)
        return false;

    for (unsigned index = 0; index < visibilityCount; ++index) {
        if (visibility[index] <= 0 && GetNavMeshAndTriangle(index, aRetNavMesh, aRetTriangle))
            return true;
    }
    return false;
}
}   // namespace ns_BSPathingLOSMap_GetUnseenNavMeshAndTriangle

// @f4 0x14251fde0  bspathfinding/BSPathingLOSMap.cpp:83
namespace ns_BSPathingLOSMap_GetArrayForNavMesh {
struct HashEntry
{
    uint32_t key;                     // 0x00
    uint32_t offset;                  // 0x04
    HashEntry* next;        // 0x08: null when the slot is empty
};

struct BSPathingLOSMap
{
    char pad00[0xc];
    uint32_t NavMeshToOffsetMap_uiSize;                // 0x0c: power of two
    char pad10[8];
    HashEntry* NavMeshToOffsetMap_pTerminator;    // 0x18
    char pad20[8];
    HashEntry* NavMeshToOffsetMap_pTable;     // 0x28
    char* pTriangleScores;                       // 0x30

    char* BSPathingLOSMap_GetArrayForNavMesh(uint32_t key);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry* Find(BSPathingLOSMap* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->NavMeshToOffsetMap_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->NavMeshToOffsetMap_pTerminator);
        }
    }
    return result;
}


char* BSPathingLOSMap::BSPathingLOSMap_GetArrayForNavMesh(uint32_t aNavMeshID)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aNavMeshID, 0);
    HashEntry* found = Find(this, NavMeshToOffsetMap_pTable, hash, &aNavMeshID);
    uint32_t offset = 0;
    bool ok = found != 0;
    if (ok)
        offset = found->offset;
    return ok ? pTriangleScores + offset : 0;
}
}   // namespace ns_BSPathingLOSMap_GetArrayForNavMesh

// @f4 0x14251fe70  bspathfinding/BSPathingLOSMap.cpp:100
namespace ns_BSPathingLOSMap_GetOffsetForNavMesh {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSPathingLOSMap {
    BSTHashMap<unsigned, unsigned> offsets;
public:
    bool GetOffsetForNavMesh(unsigned meshID, unsigned& offset);
};

// src: PC_PDB_2019 0x14251fe70
bool BSPathingLOSMap::GetOffsetForNavMesh(unsigned aNavMeshID, unsigned& aRetOffset) {
    return offsets.GetAt(aNavMeshID, aRetOffset);
}
}   // namespace ns_BSPathingLOSMap_GetOffsetForNavMesh

// @f4 0x14251ff00  bspathfinding/BSPathingLOSMap.cpp:237
// Raises every non-positive entry of the signed byte table at +0x30 (count at +0x50) to 127.
void BSPathingLOSMap_ClearUnseenTriangles(char* object)
{
    for (uint32_t i = 0; i < *reinterpret_cast<uint32_t*>(object + 0x50); ++i) {
        if ((*reinterpret_cast<signed char**>(object + 0x30))[i] <= 0) {
            (*reinterpret_cast<signed char**>(object + 0x30))[i] = 127;
        }
    }
}

// @f4 0x142520350  bspathfinding/BSPathingLOSMap.cpp:248
namespace ns_BSPathingLOSMap_IsNavMeshInMap {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, uint32_t aiNavMeshID)
{
    return table->table.find(aiNavMeshID) ? true : false;
}
}   // namespace ns_BSPathingLOSMap_IsNavMeshInMap
