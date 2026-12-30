// Functions of Havok/common/base/object/hkSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/HkReferencedObject.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"

// @f4 0x14175b610  Havok/common/base/object/hkSingleton.cpp:14


void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, hkStringMapOperations);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
hkSingletonInitNode* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, const char*, uint64_t);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, const char*, const hkSingletonInitNode*);

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int m_capacity;
    int m_pad;

    hkCachedHashMap(hkStringMapOperations ops = hkStringMapOperations())
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, ops);
    }
    ~hkCachedHashMap()
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(this);
    }
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void hkSingletonInitNode::populate(hkSingletonInitNode* dstBase, const hkSingletonInitNode* srcBase)
{
    hkCachedHashMap srcNodeFromName;
    if (srcBase != 0)
    {
        do
        {
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&srcNodeFromName, srcBase->m_name, srcBase);
            srcBase = srcBase->m_next;
        } while (srcBase != 0);
    }
    if (dstBase != 0)
    {
        do
        {
            hkSingletonInitNode* s = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&srcNodeFromName, dstBase->m_name, 0);
            if (s != 0)
            {
                *dstBase->m_value = *s->m_value;
                if (*dstBase->m_value != 0)
                {
                    HkAddReference(*dstBase->m_value);
                }
            }
            dstBase = dstBase->m_next;
        } while (dstBase != 0);
    }
}


// @f4 0x14175b6e0  Havok/common/base/object/hkSingleton.cpp:34
namespace ns_hkSingletonInitNode_depopulate {
typedef uint64_t hkUlong;


template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    // src: PC_PDB_2019 0x1417c88c0
    hkCachedHashMap(OPS ops);
    // src: PC_PDB_2019 0x1417c8910
    ~hkCachedHashMap();
    // src: PC_PDB_2019 0x1417c8ee0
    void insert(hkUlong key, hkUlong val);
    // src: PC_PDB_2019 0x1417c8e30
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    // src: PC_PDB_2019 0x14175b800
    hkStringMap() : m_map(hkStringMapOperations()) {}

    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    V getWithDefault(const char* key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};


struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    hkReferencedObject** m_value;

    // src: PC_PDB_2019 0x14175b6e0
    static void depopulate(hkSingletonInitNode* dstNodes, const hkSingletonInitNode* srcNodes);
};

// src: PC_PDB_2019 0x14175b6e0
void hkSingletonInitNode::depopulate(hkSingletonInitNode* dstBase, const hkSingletonInitNode* srcBase)
{
    hkStringMap<const hkSingletonInitNode*> srcNodeFromName;
    for (const hkSingletonInitNode* src = srcBase; src != 0; src = src->m_next)
    {
        srcNodeFromName.insert(src->m_name, src);
    }
    for (hkSingletonInitNode* dst = dstBase; dst != 0; dst = dst->m_next)
    {
        if (srcNodeFromName.getWithDefault(dst->m_name, 0))
        {
            if (*dst->m_value)
            {
                (*dst->m_value)->removeReference();
            }
            *dst->m_value = 0;
        }
    }
}
}   // namespace ns_hkSingletonInitNode_depopulate
