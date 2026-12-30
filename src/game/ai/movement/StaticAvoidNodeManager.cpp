// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTEventSink.h"
#include <float.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HashMap.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "BSTEventSource.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/CellAttachDetachEvent.h"
#include "types/BSNavmeshInfo.h"
#include "types/StaticAvoidNodeArray.h"
#include "types/StaticAvoidNode.h"
#include "types/ScrapHeap.h"
#include "NiPoint3.h"

// @f4 0x140f4d2e0  game/ai/movement/StaticAvoidNodeManager.cpp:43
namespace ns_StaticAvoidNodeManager_ctor {
struct AvoidMapTraits {};
struct AvoidHashPolicy {};
class AvoidMapKernel : public AvoidMapTraits, public AvoidHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    AvoidMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct AvoidMapAllocator {};
class AvoidScatterTable : public AvoidMapKernel, public AvoidMapAllocator {
public:
    void* pTable;
    AvoidScatterTable(void* terminator) : AvoidMapKernel(terminator), pTable(0) {}
};
struct AvoidHashMapTraits {};
class AvoidIdSet : public AvoidHashMapTraits, public AvoidScatterTable {
public:
    AvoidIdSet(void* terminator) : AvoidScatterTable(terminator) {}
};
class IStaticAvoidNodeManager;
class StaticAvoidNodeManager;
extern IStaticAvoidNodeManager* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;
extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
template<class T> class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS = static_cast<T*>(this); }
};
class IStaticAvoidNodeManager : public BSTSingletonExplicit<IStaticAvoidNodeManager> {
public:
    virtual ~IStaticAvoidNodeManager();
};
struct CellAttachDetachEvent;
struct AvoidSingletonTraits {};
struct AvoidSingletonStaticBuffer {};
template<class T> class AvoidSingleton : public AvoidSingletonTraits, public AvoidSingletonStaticBuffer {
public:
    AvoidSingleton() { BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = static_cast<T*>(this); }
};
extern unsigned int BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray;
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent>, public AvoidSingleton<StaticAvoidNodeManager> {
public:
    AvoidIdSet AvoidNodeMap;
    BSSpinLock Lock;
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};
// src: PC_PDB_2019 0x140f4d2e0
StaticAvoidNodeManager::StaticAvoidNodeManager() : AvoidNodeMap(&BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray)
{
    Lock.owningThread = 0;
    Lock.lockCount = 0;
    Lock;
}
}   // namespace ns_StaticAvoidNodeManager_ctor

// @f4 0x140f4d380  game/ai/movement/StaticAvoidNodeManager.cpp:49
namespace ns_StaticAvoidNodeManager_dtor {

template <class T>
struct BSTEventSink {
    virtual void OnEvent(T*) {}
};

struct SubObject {};

struct StaticAvoidNodeManager {
    virtual void vf0() {}
    virtual void AddAvoidNode() {}
    virtual void RemoveAvoidNode() {}
    virtual void GetAvoidNodesForNavmesh() {}
    virtual void vf4() {}
    virtual void vf5() {}

    void* field8;
    char pad[0x10];
    SubObject sub;

    StaticAvoidNodeManager(int) {}
};

extern "C" void BSTScatterTableBase_dtor_StaticAvoidNodeArray(SubObject* p);
extern "C" void IStaticAvoidNodeManager_dtor(void* p);
extern void* StaticAvoidNodeManager_vftable_BSTEventSink;
extern void* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;

void StaticAvoidNodeManager_dtor(StaticAvoidNodeManager* self) {
    StaticAvoidNodeManager tmp(0);
    *(void**)self = *(void**)&tmp;
    self->field8 = &StaticAvoidNodeManager_vftable_BSTEventSink;
    BSTScatterTableBase_dtor_StaticAvoidNodeArray(&self->sub);
    BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = 0;
    BSTEventSink<CellAttachDetachEvent> sink;
    self->field8 = *(void**)&sink;
    IStaticAvoidNodeManager_dtor(self);
}
}   // namespace ns_StaticAvoidNodeManager_dtor

// @f4 0x140f4d3e0  game/ai/movement/StaticAvoidNodeManager.cpp:58
namespace ns_StaticAvoidNodeManager_ProcessEvent {
enum BSEventNotifyControl { kContinue, kStop };
class TESObjectCELL;

struct CellAttachDetachEvent {
    enum EVENT_TYPE { kDetach = 2 };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { return static_cast<T const*>(data)[i]; }
};
class NavMeshInfoMap {
public:
    const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(TESObjectCELL* cell);
};
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* tes_2;
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t GetHash(const K& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class T> class BSTScatterTableKernel {
    uint32_t unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchExtractValueFunctor {
        typename T::Value& result;
        bool operator()(typename T::Value& value) const { result = value; return true; }
    };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, uint32_t hash, const typename T::Key& key, F& match) {
        typedef typename T::Entry Entry;
        if (!table) return false;
        Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        Entry* next = entry->next;
        entry->next = 0;
        entry->~Entry();
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
        } else {
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool Remove(const typename T::Key& key, typename T::Value& result) {
        AlwaysMatchExtractValueFunctor extract = { result };
        return ConditionalRemoveAt(entries, T::HashPolicy::GetHash(key), key, extract);
    }
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>, BSTScatterTableHeapAllocator<AvoidEntry>, 8> AvoidTraits;
class IStaticAvoidNodeManager { public: virtual ~IStaticAvoidNodeManager(); };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*);
    char pad10[8];
    struct {
        void* unk00;
        BSTScatterTableKernel<AvoidTraits> kernel;
    } AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d3e0
BSEventNotifyControl StaticAvoidNodeManager::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    if (arEvent.eType == CellAttachDetachEvent::kDetach) {
        const BSTArray<BSNavmeshInfo*>* infos = tes_2->GetNavMeshInfoMap()->FindNavMeshInfoForCell(&arEvent.rCell);
        if (infos) {
            StaticAvoidNodeArray* pignore;
            for (uint32_t i = 0; i < infos->size; ++i) {
                AvoidNodeMap.kernel.Remove((*infos)[i], pignore);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_StaticAvoidNodeManager_ProcessEvent

// @f4 0x140f4d800  game/ai/movement/StaticAvoidNodeManager.cpp:178
namespace ns_StaticAvoidNodeManager_RemoveAvoidNode {
// src: PC_PDB_2019 0x140f4d800

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSPathingLocation {
    float x;
    float y;
    float z;
};

struct SphereQuery {
    float x;
    float y;
    float z;
    float radius;
    uint32_t id;
};

struct NodeMapEntry {
    void* key;
    void* val;
    NodeMapEntry* next;
};

extern "C" {
    bool BSPathingLocation_ResolveNavMeshInfoOnly(const BSPathingLocation& a_loc);
    void* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation& a_loc);
    void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
    extern float fNodeDistanceThresholdSC_uValue_str;
    int32_t Find_StaticAvoidNode(void* a_cellNodes, const SphereQuery* a_query, uint32_t a_unk, const float* a_rSq);
    void BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove(void* a_cellNodes, int32_t a_idx, uint32_t a_count);
}

struct NodeMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    NodeMapEntry* sentinel;
    uint64_t unk20;
    NodeMapEntry* entries;

    bool Find(void* a_key, void*& a_out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
        NodeMapEntry* entries = this->entries;
        NodeMapEntry* found = nullptr;
        if (entries) {
            NodeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct StaticAvoidNodeManager {
    uint64_t unk00[0x10 / 8];
    NodeMap nodeMap;
    BSSpinLock m_lock;

    virtual ~StaticAvoidNodeManager();
    virtual bool RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id);
};

bool StaticAvoidNodeManager::RemoveAvoidNode(BSPathingLocation& arLocation, float afRadius, uint32_t auiFlags) {
    bool removed = false;
    if (BSPathingLocation_ResolveNavMeshInfoOnly(arLocation)) {
        LockGuard guard(&m_lock);
        void* key = BSPathingLocation_GetBestNavMeshInfo(arLocation);
        void* cellNodes;
        if (key && nodeMap.Find(key, cellNodes)) {
            SphereQuery searchNode;
            searchNode.x = arLocation.x;
            searchNode.y = arLocation.y;
            searchNode.z = arLocation.z;
            searchNode.radius = afRadius;
            searchNode.id = auiFlags;
            float findPrevNode = fNodeDistanceThresholdSC_uValue_str * fNodeDistanceThresholdSC_uValue_str;
            int32_t idx = Find_StaticAvoidNode(cellNodes, &searchNode, 0, &findPrevNode);
            if (idx != -1) {
                BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove(cellNodes, idx, 1);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace ns_StaticAvoidNodeManager_RemoveAvoidNode

// @f4 0x140f4d990  game/ai/movement/StaticAvoidNodeManager.cpp:221
namespace ns_StaticAvoidNodeManager_GetAvoidNodesForNavmesh {
namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}



// A dynamic array of T; CopyTo hands the elements to an array with another allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDest) const;
};

// A dynamic array whose block goes away with it.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// One bucket of the map: the key, the value, and the next entry of the bucket's chain.
struct AvoidNodeMapEntry {
    const BSNavmeshInfo* key;
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* value;
    AvoidNodeMapEntry* next;
};

// BSTHashMap<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTDefaultScatterTable>.
struct AvoidNodeHashMap {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint8_t pad10[0x08];
    AvoidNodeMapEntry* sentinel;
    uint8_t pad20[0x08];
    AvoidNodeMapEntry* entries;

    // Looks the key up by the CRC of its address, then walks that bucket's chain until the
    // sentinel. The value is written only when an entry was found.
    bool GetAt(const BSNavmeshInfo* const& key, BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>*& outVal) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
        AvoidNodeMapEntry* table = entries;
        AvoidNodeMapEntry* found = 0;
        if (table) {
            AvoidNodeMapEntry* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next != 0) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) outVal = found->value;
        return ok;
    }
};

// Holds the avoid nodes of every navmesh that has them.
class StaticAvoidNodeManager {
public:
    virtual void GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes);
    uint8_t pad08[0x10];
    AvoidNodeHashMap AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d990
void StaticAvoidNodeManager::GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes) {
    BSSpinLock* pLock = &Lock;
    pLock->Lock();
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* arr;
    if (AvoidNodeMap.GetAt(&arNavmeshInfo, arr)) {
        arr->CopyTo(arOutStaticNodes);
    }
    if (pLock) pLock->Unlock();
}
}   // namespace ns_StaticAvoidNodeManager_GetAvoidNodesForNavmesh

// @f4 0x140f4da60  game/ai/movement/StaticAvoidNodeManager.cpp:237
namespace ns_StaticAvoidNodeManager_IsLocationInAvoidNode {
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct TableGuard {
  BSSpinLock *lock;
  TableGuard(BSSpinLock &value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
  ~TableGuard() {
    if (lock) {
      lock->Unlock();
    }
  }
};
struct Sphere {
  NiPoint3 center;
  float radius;
  unsigned flags;
  bool contains(const NiPoint3 &point) const {
    float x = center.x - point.x, y = center.y - point.y,
          z = center.z - point.z;
    return x * x + y * y + z * z <= radius * radius;
  }
};
struct StaticAvoidNodeArray {
  Sphere *AvoidNodes_pBuffer;
  unsigned long long allocation;
  unsigned AvoidNodes_iSize;
};
struct Entry {
  void *key;
  StaticAvoidNodeArray *spheres;
  Entry *next;
  bool occupied() const { return next != 0; }
};
struct StaticAvoidNodeManager;
struct Iterator {
  enum Position { First, End };
  Iterator(const StaticAvoidNodeManager &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->occupied(); }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};
// src: RTTI, manager singleton constructor
struct StaticAvoidNodeManager {
  char managerData[0x24];
  unsigned capacity, freeCount;
  char mapState[0x14];
  Entry *entries;
  BSSpinLock lock;
    bool IsLocationInAvoidNode(const NiPoint3 &point);
};
inline Iterator::Iterator(const StaticAvoidNodeManager &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

bool StaticAvoidNodeManager::IsLocationInAvoidNode(const NiPoint3 &arLocation) {
  bool found = false;
  if (capacity - freeCount) {
    TableGuard guard(lock);
    for (Iterator it(*this, Iterator::First);
         it != Iterator(*this, Iterator::End) && !found; ++it) {
      StaticAvoidNodeArray *set = 0;
      if (it.operator->())
        set = it->spheres;
      for (unsigned i = 0; i < set->AvoidNodes_iSize && !found; ++i)
        found = set->AvoidNodes_pBuffer[i].contains(arLocation);
    }
  }
  return found;
}
}   // namespace ns_StaticAvoidNodeManager_IsLocationInAvoidNode

// @f4 0x140f4df70  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSNavmeshInfo_StaticAvoidNodeManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSNavmeshInfo_StaticAvoidNodeManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140f4df90  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSNavmeshInfo_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSNavmeshInfo_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSNavmeshInfo_BSIntToType

// @f4 0x140f4dfb0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray

// @f4 0x140f4e090  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_StaticAvoidNode_BSScrapArrayAllocator {
struct StaticAvoidNode {
    float x, y, z, radius;
    unsigned flags;
    StaticAvoidNode(const StaticAvoidNode& other)
        : x(other.x), y(other.y), z(other.z), radius(other.radius), flags(other.flags) {}
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140f4e090
void BSTArray<StaticAvoidNode, BSScrapArrayAllocator>::ConstructItems<const StaticAvoidNode&>(
    unsigned aiStartIndex, unsigned aiCount, const StaticAvoidNode& aP0)
{
    StaticAvoidNode* next = static_cast<StaticAvoidNode*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) StaticAvoidNode(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_StaticAvoidNode_BSScrapArrayAllocator

// @f4 0x140f4e1d0  bscore/BSTArray.inl:1352
struct Element20
{
    Element20(const Element20& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10)
    {
    }

    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
};

struct Element20Array
{
    Element20* data;
};

void BSTArray_ConstructItems_StaticAvoidNode(Element20Array* array, uint32_t start, uint32_t count, const Element20& value)
{
    Element20* dst = array->data + start;
    for (uint32_t i = 0; i < count; ++i, ++dst)
    {
        new (dst) Element20(value);
    }
}

// @f4 0x140f4e310  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_StaticAvoidNode {
struct NiPoint3
{
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct StaticAvoidNode
{
    NiPoint3 kPoint;
    uint32_t fRadius;
    uint32_t uiFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140f4e310
template <>
template <>
bool BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::CopyTo<StaticAvoidNode, BSScrapArrayAllocator>(BSTArray<StaticAvoidNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(StaticAvoidNode)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_StaticAvoidNode

// @f4 0x140f4e6e0  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_StaticAvoidNodeManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_StaticAvoidNodeManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x140f4e750  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_StaticAvoidNodeArray {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_StaticAvoidNodeArray(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_StaticAvoidNodeArray

// @f4 0x140f4e810  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_StaticAvoidNodeArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StaticAvoidNodeArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor

// @f4 0x140f4e980  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_StaticAvoidNodeArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_StaticAvoidNodeArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableKernel

// @f4 0x140f4ea10  bscore/BSTArray.inl:43
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ctor

// @f4 0x140f4ecb0  game/ai/movement/StaticAvoidNodeManager.h:55
namespace ns_StaticAvoidNodeArray_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint8_t unknown14[4];
    void* rNavmeshInfo;
};
// Constructs the array and stores the associated pointer.
StaticAvoidNodeArray* StaticAvoidNodeArray_ctor(StaticAvoidNodeArray* self, void* arNavmeshInfo)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->rNavmeshInfo = arNavmeshInfo;
    return self;
}
}   // namespace ns_StaticAvoidNodeArray_ctor

// @f4 0x140f4ece0  bscore/BSTArray.inl:155
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_dtor

// @f4 0x140f4ed60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_StaticAvoidNodeArray {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_StaticAvoidNodeArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_StaticAvoidNodeArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_StaticAvoidNodeArray(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_StaticAvoidNodeArray

// @f4 0x140f4eeb0
namespace ns_StaticAvoidNodeArray_dtor {
struct StaticAvoidNodeArray : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(StaticAvoidNodeArray* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void StaticAvoidNodeArray_dtor(StaticAvoidNodeArray* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_StaticAvoidNodeArray_dtor

// @f4 0x140f4efe8
namespace ns_StaticAvoidNodeManager_vector_deleting_dtor {
// src: RTTI StaticAvoidNodeManager and its two base vtables
struct CellAttachDetachEvent;

class IStaticAvoidNodeManager
{
public:
    virtual ~IStaticAvoidNodeManager();
};

// src: PC_PDB_2019 0x140f4efe8
// The event sink's destructor dispatches to the complete manager.
class StaticAvoidNodeManager : public IStaticAvoidNodeManager,
                               public BSTEventSink<CellAttachDetachEvent>
{
public:
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};

StaticAvoidNodeManager::StaticAvoidNodeManager()
{
}
}   // namespace ns_StaticAvoidNodeManager_vector_deleting_dtor

// @f4 0x140f4f000
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Heap object holding a non-owning pointer at 0x10.
struct PointerHolder
{
    void* vtable;
    uint64_t unk08;
    void* target;  // 0x10

    PointerHolder* BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray(uint32_t flags);
};

// Deleting destructor: clears the pointer and frees the object when asked to.
PointerHolder* PointerHolder::BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray(uint32_t flags)
{
    target = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StaticAvoidNodeArray

// @f4 0x140f4f050
struct MenuShaderTarget;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IStaticAvoidNodeManager_dtor(MenuShaderTarget* target);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

MenuShaderTarget* IStaticAvoidNodeManager_scalar_deleting_dtor(MenuShaderTarget* target, uint32_t flags)
{
    IStaticAvoidNodeManager_dtor(target);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, target, false);
    }
    return target;
}

// @f4 0x140f4f0b0
namespace ns_StaticAvoidNodeArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator allocator;
    uint32_t AvoidNodes_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* StaticAvoidNodeArray_scalar_deleting_dtor(StaticAvoidNodeArray* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->AvoidNodes_iSize = 0;
    }
    BSTArrayBase_dtor(&object->AvoidNodes_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StaticAvoidNodeArray_scalar_deleting_dtor

// @f4 0x140f4f130
namespace ns_StaticAvoidNodeManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// StaticAvoidNodeManager (src: RTTI)
struct StaticAvoidNodeManager {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x10];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@UCellAttachDetachEvent@@@@6B@
extern const void* const BSTEventSink_CellAttachDetachEvent_vftable[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B@
extern const void* const StaticAvoidNodeManager_vftable_IStaticAvoidNodeManager[];
// src: RTTI vtable ??_7StaticAvoidNodeManager@@6B?$BSTSingletonExplicit@VIStaticAvoidNodeManager@@@@@
extern const void* const StaticAvoidNodeManager_vftable_BSTEventSink[];
extern void* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
void BSTScatterTableBase_dtor_StaticAvoidNodeArray(void* object);
void IStaticAvoidNodeManager_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the StaticAvoidNodeManager vtable)
StaticAvoidNodeManager* StaticAvoidNodeManager_ScalarDeletingDestructor(StaticAvoidNodeManager* object, uint32_t flags)
{
    object->vtable = StaticAvoidNodeManager_vftable_IStaticAvoidNodeManager;
    object->vtable08 = StaticAvoidNodeManager_vftable_BSTEventSink;
    BSTScatterTableBase_dtor_StaticAvoidNodeArray(object->member20);
    BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = 0;
    object->vtable08 = BSTEventSink_CellAttachDetachEvent_vftable;
    IStaticAvoidNodeManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StaticAvoidNodeManager_scalar_deleting_dtor

// @f4 0x140f4f1c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_Add {
// StaticAvoidNode
struct StaticAvoidNode {
    StaticAvoidNode(const StaticAvoidNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const StaticAvoidNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t StaticAvoidNodeArrayScrap::Add(const StaticAvoidNode& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(StaticAvoidNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<StaticAvoidNode*>(data)[index]) StaticAvoidNode(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_Add

// @f4 0x140f4f250  bscore/BSTArray.inl:584
struct ArrayRecord
{
    uint32_t key;
    uint32_t value;
    uint32_t flags;
    uint32_t firstIndex;
    uint32_t lastIndex;
};

struct RecordArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Add(const ArrayRecord& record);
};

uint32_t RecordArray::BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Add(const ArrayRecord& record)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t index = count.AddUninitialized(functor, capacity, sizeof(ArrayRecord));
    if (index != uint32_t(-1)) {
        ArrayRecord* slot = static_cast<ArrayRecord*>(storage.data) + index;
        if (slot) {
            slot->key = record.key;
            slot->value = record.value;
            slot->flags = record.flags;
            slot->firstIndex = record.firstIndex;
            slot->lastIndex = record.lastIndex;
        }
    }
    return index;
}

// @f4 0x140f4f2d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_StaticAvoidNode_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 20);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140f4f310  bscore/BSTArray.inl:731
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_AddUninitialized {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t StaticAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(StaticAvoidNode) */);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140f4f350  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_StaticAvoidNodeArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_StaticAvoidNodeArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_StaticAvoidNodeArray

// @f4 0x140f4f420  bscore/BSTArray.inl:1188
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_StaticAvoidNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}

// @f4 0x140f4f450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Clear {
struct StaticAvoidNode;  // StaticAvoidNode

// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>
struct StaticAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void StaticAvoidNodeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Clear

// @f4 0x140f4f4e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_StaticAvoidNodeArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_StaticAvoidNodeArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_StaticAvoidNodeArray

// @f4 0x140f4f5e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_StaticAvoidNodeManager_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_StaticAvoidNodeManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_StaticAvoidNodeManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_StaticAvoidNodeManager_2

// @f4 0x140f4f660  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_StaticAvoidNodeArray {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_StaticAvoidNodeArray(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_StaticAvoidNodeArray

// @f4 0x140f4f700  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSNavmeshInfo*, StaticAvoidNodeArray*>: one slot of the hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntry {
    void* key;
    void* value;
    BSNavmeshInfoStaticAvoidNodeArrayEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshInfo* and values StaticAvoidNodeArray*: the counts of a hash table.
struct BSNavmeshInfoStaticAvoidNodeArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoStaticAvoidNodeArrayEntry* GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshInfoStaticAvoidNodeArrayEntry* BSNavmeshInfoStaticAvoidNodeArrayEntryKernel::GetNewEntry(BSNavmeshInfoStaticAvoidNodeArrayEntry* entries)
{
    BSNavmeshInfoStaticAvoidNodeArrayEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140f4f7a0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshInfo_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSNavmeshInfo_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshInfo_Hash

// @f4 0x140f4f830  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize14(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x14);
}

// @f4 0x140f4f860  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_StaticAvoidNodeArray()
{
}

// @f4 0x140f4f870  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_StaticAvoidNode_BSScrapArrayAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}

// @f4 0x140f4f880  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_StaticAvoidNodeArray {
extern char BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_StaticAvoidNodeArray() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_StaticAvoidNodeArray() const
{
    return &BSTScatterTableKernel_deadbeef_StaticAvoidNodeArray;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_StaticAvoidNodeArray

// @f4 0x140f4f890  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_StaticAvoidNodeArray {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_StaticAvoidNodeArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_StaticAvoidNodeArray() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_StaticAvoidNodeArray

// @f4 0x140f4f9a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove {
void BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (aiHowMany == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), aiIndex, aiIndex + aiHowMany, base->size - aiIndex - aiHowMany, 0x14);
        base->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_Remove

// @f4 0x140f4fa00  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_StaticAvoidNodeArray {
// BSTHashMapBase_RemoveAt_StaticAvoidNodeArray: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_StaticAvoidNodeArray(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_StaticAvoidNodeArray(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_StaticAvoidNodeArray

// @f4 0x140f4fa60  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_StaticAvoidNodeArray {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_StaticAvoidNodeArray(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_StaticAvoidNodeArray

// @f4 0x140f4fa90  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_StaticAvoidNodeArray {
// The lookup owner keeps its bucket table at offset 0x20.  src: reasoned name
struct LookupOwner {
    void* owner;
    uint64_t generation;
    uint64_t reserved;
    uint64_t checksum;
    void* table;
};

// Hashes the key into the 32-bit value written through out.  src: modding community
void BSCRC32_GenerateCRC_uint64(uint32_t* out, const void* key, int flags, uint64_t seed);

// One table operation using the precomputed hash and an in/out result slot.  src: reasoned name
void BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(LookupOwner* self, void* table, uint32_t hash, const void* key, uint64_t* slot);

// Hash the key, then run one table operation with the hash and caller-supplied slot.
// src: reasoned name (no RTTI or string binds this address, Q9)
void BSTScatterTableBase_RemoveAtImpl_StaticAvoidNodeArray(LookupOwner* self, const void** aKey, uint64_t initial, uint64_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0, seed);

    uint64_t slot = initial;
    BSTScatterTableKernel_ConditionalRemoveAt_StaticAvoidNodeArray(self, self->table, hash, aKey, &slot);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_StaticAvoidNodeArray

// @f4 0x140f4faf0  bscore/BSTArray.inl:451
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 20);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140f4fb40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_StaticAvoidNodeArray(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StaticAvoidNodeArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator

// @f4 0x140f4fc90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_StaticAvoidNodeArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_StaticAvoidNodeArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshInfo_StaticAvoidNodeArray_BSTScatterTableHeapAllocator

// @f4 0x140f4fd20  bscore/BSTArray.inl:380
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetSize {
struct StaticAvoidNode;  // StaticAvoidNode
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
struct StaticAvoidNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool StaticAvoidNodeArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 20  /* sizeof(StaticAvoidNode) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 20  /* sizeof(StaticAvoidNode) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_SetSize

// @f4 0x142ab16c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager

// @f4 0x142ab16d0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager);
}

// @f4 0x142be6530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_StaticAvoidNodeManager

// @f4 0x142be6540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_StaticAvoidNodeManager

// @f4 0x142be6550


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fNodeDistanceThresholdSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNodeDistanceThreshold:Pathfinding" (the key of the setting at fNodeDistanceThresholdSC)
void DestroyINISetting_fNodeDistanceThreshold_Pathfinding()
{
	fNodeDistanceThresholdSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fNodeDistanceThresholdSC));
	Setting_dtor(&fNodeDistanceThresholdSC);
}
