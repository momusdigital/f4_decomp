// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include "types/BSNavmeshInfo.h"

// @f4 0x140f4d4a0  game/ai/movement/StaticAvoidNodeManager.cpp:120
namespace ns_StaticAvoidNodeManager_AddAvoidNode {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BSPathingLocation {
  public:
    NiPoint3 position;
    bool ResolveNavMeshInfoOnly();
    const BSNavmeshInfo *GetBestNavMeshInfo() const;
};
struct StaticAvoidNode {
    NiPoint3 center;
    float radius;
    unsigned flags;
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct StaticAvoidNodeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase nodes;
    const BSNavmeshInfo *info;
};
struct Bucket {
    const BSNavmeshInfo *key;
    StaticAvoidNodeArray *value;
    Bucket *next;
};
struct NodeMap {
    unsigned reserved, capacity;
    unsigned available, freeIndex;
    Bucket *sentinel;
    void *heap;
    Bucket *entries;
    bool find(const BSNavmeshInfo *, StaticAvoidNodeArray *&) const;
};
class StaticAvoidNodeManager {
    char managerState[0x18];
    NodeMap AvoidNodeMap;
    BSSpinLock Lock;

  public:
    virtual void AddAvoidNode(BSPathingLocation &, float, unsigned);
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(void *, Bucket *, unsigned, const BSNavmeshInfo *const &,
                          StaticAvoidNodeArray *const &, void *);
extern void BSTScatterTableBase_Rehash_StaticAvoidNodeArray(void *);
extern unsigned Find_StaticAvoidNode(void *, const StaticAvoidNode &, unsigned, void *);
extern float fNodeDistanceThresholdSC_uValue_str;
inline bool NodeMap::find(const BSNavmeshInfo *key, StaticAvoidNodeArray *&value) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(key), 0);
    Bucket *found = 0;
    if (entries) {
        Bucket *entry = &entries[hash & (capacity - 1)];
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
    bool present = found != 0;
    if (present)
        value = found->value;
    return present;
}
// src: PC_PDB_2019 0x140f4d4a0
void StaticAvoidNodeManager::AddAvoidNode(BSPathingLocation &arLocation, float afRadius,
                                          unsigned auiFlags) {
    if (!arLocation.ResolveNavMeshInfoOnly())
        return;
    BSAutoLock<BSSpinLock> guard(Lock);
    const BSNavmeshInfo *const storedKey = arLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo *pinfo = storedKey;
    if (!pinfo)
        return;
    NodeMap &map = AvoidNodeMap;
    StaticAvoidNodeArray *parray;
    StaticAvoidNodeArray *cached;
    bool found = map.find(pinfo, parray);
    if (found)
        cached = parray;
    else {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void *memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(StaticAvoidNodeArray), 0, false);
        StaticAvoidNodeArray *fresh = static_cast<StaticAvoidNodeArray *>(memory);
        if (fresh) {
            BSTArrayHeapAllocator_ctor(&fresh->allocator);
            BSTArrayBase_ctor(&fresh->nodes);
            fresh->info = pinfo;
            parray = fresh;
        } else
            parray = 0;
        cached = parray;
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(pinfo), 0);
        const unsigned keyHash = crc;
        struct PreviousValueHandler {
        } handler;
        while (!BSTScatterTableKernel_SetAt_BSNavmeshInfo_StaticAvoidNodeArray_NoOpPreviousValueFunctor(&map, map.entries, keyHash, storedKey, parray, &handler))
            BSTScatterTableBase_Rehash_StaticAvoidNodeArray(&map);
    }
    if (!cached)
        return;
    const NiPoint3 position(arLocation.position);
    const StaticAvoidNode newNode = {position, afRadius, auiFlags};
    float findPrevNode = fNodeDistanceThresholdSC_uValue_str * fNodeDistanceThresholdSC_uValue_str;
    unsigned index = Find_StaticAvoidNode(cached, newNode, 0, &findPrevNode);
    if (index == ~0u) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&cached->allocator);
        index = cached->nodes.AddUninitialized(functor, cached->allocator.capacity,
                                               sizeof(StaticAvoidNode));
        if (index != ~0u) {
            StaticAvoidNode *slot = static_cast<StaticAvoidNode *>(cached->allocator.data) + index;
            if (slot) {
                StaticAvoidNode copy = {position, afRadius, auiFlags};
                new (slot) StaticAvoidNode(copy);
            }
        }
    } else {
        StaticAvoidNode &old = static_cast<StaticAvoidNode *>(cached->allocator.data)[index];
        NiPoint3 delta = old.center;
        delta.x -= position.x;
        delta.y -= position.y;
        delta.z -= position.z;
        float radius = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) + afRadius;
        if (radius > old.radius)
            old.radius = radius;
    }
}
}   // namespace ns_StaticAvoidNodeManager_AddAvoidNode
