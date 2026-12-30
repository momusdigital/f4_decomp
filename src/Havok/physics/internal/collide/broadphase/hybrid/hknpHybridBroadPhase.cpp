// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "types/BuildWorkStruct.h"
#include "types/hknpCollisionQuery.h"
#include "types/UpdateWorkStruct.h"

// @f4 0x1417939a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1852
namespace ns_hknpHybridBroadPhaseUtils_buildLeaf {
// Quantized 16-bit axis-aligned bounding box.
struct __declspec(align(16)) hkAabb16
{
    union
    {
        struct
        {
            hkUint16 m_min[3];
            hkUint16 m_key;
            hkUint16 m_max[3];
            hkUint16 m_key1;
        };
        // Q14: 16-byte vector member makes struct assignment emit aligned SSE movaps/movdqa.
        __m128i m_quad;
    };

    __forceinline void setKey(hkUint32 key)
    {
        m_key = static_cast<hkUint16>(key & 0xffff);
        m_key1 = static_cast<hkUint16>(key >> 16);
    }

    void setExtents(const hkAabb16* aabbsIn, int numAabbsIn);
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline bool operator()(const T& a, const T& b) const { return a.m_min[0] < b.m_min[0]; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int iSize)
    {
        quickSort(pArr, iSize, less<T>());
    }
}

struct hknpBodyIdBaseDiscriminant;


class hknpShape;
class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    unsigned short m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    unsigned int m_motionToBodyRotation;
    unsigned __int64 m_userData;
};

template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        AabbType m_volume;
        unsigned int m_leafArrayIdx;
        unsigned int m_leafFlg;
        int m_totalNumberOfLeafs;

        __forceinline void setLeafData(unsigned int idx)
        {
            m_leafArrayIdx = idx;
            m_leafFlg = INVALID_IDX;
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        AabbType m_aabbs[31];

        __forceinline void clear()
        {
            m_numAabbs = 0;
            m_age = 0;
        }

        __forceinline void addFooter()
        {
            AabbType* f0 = &m_aabbs[m_numAabbs];
            f0->m_min[0] = 0xFFFF;
            f0->m_min[1] = 0x7FFF;
            f0->m_min[2] = 0x7FFF;
            f0->m_max[1] = 0;
            f0->m_max[2] = 0;
            f0->m_max[0] = 0;

            AabbType* f1 = &m_aabbs[m_numAabbs + 1];
            f1->m_min[0] = 0xFFFF;
            f1->m_min[1] = 0x7FFF;
            f1->m_min[2] = 0x7FFF;
            f1->m_max[1] = 0;
            f1->m_max[2] = 0;
            f1->m_max[0] = 0;
        }
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    __forceinline Node* getNode(unsigned int idx)
    {
        return &m_nodeManager.m_nodes[static_cast<int>(idx)];
    }

    __forceinline unsigned int allocateLeafDataIdx()
    {
        m_numLeaves++;
        if (m_freeLeafDataIdx.getSize() != 0)
        {
            unsigned int idx = m_freeLeafDataIdx.back();
            m_freeLeafDataIdx.popBack();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
        else
        {
            unsigned int idx = static_cast<unsigned int>(m_leafDatas.getSize());
            m_leafDatas.expandOne();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
    }

    static __forceinline void calcLeafAabb(Node* node, const LeafData* leafData)
    {
        node->m_volume.setExtents(leafData->m_aabbs, leafData->m_numAabbs);
    }

    static __forceinline void quickSortAabbs(AabbType* aabbs, int numAabbs)
    {
        hkAlgorithm::quickSort(aabbs, numAabbs);
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

class hknpHybridBroadPhaseUtils
{
public:
    static __forceinline void setTreeLeafIdx(hknpBody& body, unsigned int nodeIdx)
    {
        body.m_broadPhaseId = (body.m_broadPhaseId & 0xE0000000) | nodeIdx;
    }

    static void buildLeaf(
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int nodeIdx,
        hknpBody* bodies,
        hknpBodyId* ids,
        int numObjects);
};

// Populates a hybrid AABB tree leaf node from a batch of physics bodies, computes its bounds,
// writes the two sentinel footers, and sorts the leaf's AABBs along the X axis.
// src: PC_PDB_2019 0x1417939a0
void hknpHybridBroadPhaseUtils::buildLeaf(
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int nodeIdx,
    hknpBody* bodies,
    hknpBodyId* ids,
    int numObjects)
{
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    Tree::Node* node = tree->getNode(nodeIdx);
    unsigned int thisLeafIdx = tree->allocateLeafDataIdx();
    node->setLeafData(thisLeafIdx);

    // Q14: __restrict (HK_RESTRICT) allows the body AABB load to interleave with the broadPhaseId update.
    Tree::LeafData* __restrict leafData = &tree->m_leafDatas[static_cast<int>(thisLeafIdx)];
    leafData->m_numAabbs = numObjects;
    for (int i = 0; i < leafData->m_numAabbs; i++)
    {
        hknpBodyId idx = ids[i];
        hknpBody& body = bodies[idx.value()];
        leafData->m_aabbs[i] = body.m_aabb;
        leafData->m_aabbs[i].setKey(idx.value());
        setTreeLeafIdx(body, nodeIdx);
    }

    Tree::calcLeafAabb(node, leafData);
    leafData->addFooter();
    Tree::quickSortAabbs(leafData->m_aabbs, leafData->m_numAabbs);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_buildLeaf

// @f4 0x141794990  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:712
namespace ns_hknpHybridBroadPhaseUtils_removeFromLeaf {
struct __declspec(align(16)) hkAabb16 {
  hkUint16 m_min[3], m_key, m_max[3], m_key1;
  unsigned getKey() const { return (m_key1 << 16) | m_key; }
  void setEmpty() {
    m_min[0] = m_min[1] = m_min[2] = 0xffff;
    m_max[0] = m_max[1] = m_max[2] = 0;
    m_key = m_key1 = 0;
  }
  void setEndMarker() {
    m_min[0] = 0xffff;
    m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
  }
  unsigned containsDontTouch(const hkAabb16 &b) const {
    int x0 = m_max[0] - b.m_max[0] - 1;
    int y0 = m_max[1] - b.m_max[1] - 1;
    int z0 = m_max[2] - b.m_max[2] - 1;
    int x1 = b.m_min[0] - m_min[0] - 1;
    int y1 = b.m_min[1] - m_min[1] - 1;
    int z1 = b.m_min[2] - m_min[2] - 1;
    return ~((x0 | y0 | z0) | (x1 | y1 | z1)) & 0x8000;
  }
  void copyBounds(const hkAabb16 &bounds) {
    *this =
        bounds;
  }
  void set(const hkAabb16 &b) {
    hkVector4f v;
    v.load<4>(reinterpret_cast<const float *>(&b));
    v.store<4>(reinterpret_cast<float *>(this));
  }
  void includeAabb(const hkAabb16 &b) {
    m_max[0] = hkMath::max2(m_max[0], b.m_max[0]);
    m_max[1] = hkMath::max2(m_max[1], b.m_max[1]);
    m_max[2] = hkMath::max2(m_max[2], b.m_max[2]);
    m_min[0] = hkMath::min2(m_min[0], b.m_min[0]);
    m_min[1] = hkMath::min2(m_min[1], b.m_min[1]);
    m_min[2] = hkMath::min2(m_min[2], b.m_min[2]);
  }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
    void removeAtAndCopy(int location) {
      --m_numAabbs;
      for (int i = location; i < m_numAabbs; ++i)
        m_aabbs[i].copyBounds(m_aabbs[i + 1]);
      m_aabbs[m_numAabbs].setEndMarker();
    }
  };
  struct NodeManager {
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeNodes;
  } m_nodeManager;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *,
                             hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *,
                             unsigned);
};
// src: PC_PDB_2019 0x141794990
void hknpHybridBroadPhaseUtils::removeFromLeaf(
    hknpBodyId *idx, int numIdx, hknpBody *bodies,
    hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree,
    unsigned leafNodeIdx) {
  Tree::Node &thisLeaf =
      tree->m_nodeManager.m_nodes[static_cast<int>(leafNodeIdx)];
  Tree::LeafData &thisLeafData = tree->m_leafDatas[thisLeaf.m_leafData];
  int newLeafSize = thisLeafData.m_numAabbs - numIdx;
  tree->m_numObjects -= numIdx;
  if (!newLeafSize) {
    thisLeafData.m_numAabbs = 0;
    thisLeaf.m_volume.setEmpty();
    return;
  }
  for (int iIdx = 0; iIdx < numIdx; ++iIdx) {
    hknpBodyId bid = idx[iIdx];
    int location = -1;
    for (int i = 0; i < thisLeafData.m_numAabbs; ++i) {
      if (thisLeafData.m_aabbs[i].getKey() == bid.m_value) {
        location = i;
        break;
      }
    }
    unsigned contained =
        thisLeaf.m_volume.containsDontTouch(thisLeafData.m_aabbs[location]);
    thisLeafData.removeAtAndCopy(location);
    if (!contained) {
      hkAabb16 vol;
      vol.set(thisLeafData.m_aabbs[0]);
      for (int i = 1; i < thisLeafData.m_numAabbs; ++i)
        vol.includeAabb(thisLeafData.m_aabbs[i]);
      thisLeaf.m_volume.copyBounds(vol);
    }
  }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_removeFromLeaf

// @f4 0x14179a1b0
namespace ns_hknpHybridAabbTree_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hknpHybridAabbTree_scalar_deleting_dtor

// @f4 0x14179a200
namespace ns_hknpBroadPhase_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpBroadPhase_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBroadPhase_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpBroadPhase_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpBroadPhase_scalar_deleting_dtor

// @f4 0x14179a240
namespace ns_hknpHybridBroadPhase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridBroadPhase_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpHybridBroadPhase_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xa0);
    }
    return self;
}
}   // namespace ns_hknpHybridBroadPhase_scalar_deleting_dtor

// @f4 0x14179a290
namespace ns_hknpHybridBroadPhaseTaskContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridBroadPhaseTaskContext_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpHybridBroadPhaseTaskContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace ns_hknpHybridBroadPhaseTaskContext_scalar_deleting_dtor

// @f4 0x14179a2e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t numBytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, numBytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase

// @f4 0x14179a340  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2 {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t numBytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, numBytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2

// @f4 0x14179a3a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_BuildWorkStruct_clearAndDeallocate {
// src: PC_PDB_2019 0x14179a3a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_BuildWorkStruct_clearAndDeallocate

// @f4 0x14179a3f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_TraverseHelper {
// src: PC_PDB_2019 0x14179a3f0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_TraverseHelper

// @f4 0x14179a440  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_OptimizeStruct_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14179a440)


struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_OptimizeStruct_clearAndDeallocate

// @f4 0x14179a4a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRadixSort_SortData32_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkRadixSort_SortData32_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t numBytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, numBytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkRadixSort_SortData32_clearAndDeallocate

// @f4 0x14179a500  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_UpdateWorkStruct_clearAndDeallocate {
// src: PC_PDB_2019 0x14179a500

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_UpdateWorkStruct_clearAndDeallocate

// @f4 0x14179a550  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_BuildWorkStruct_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14179a550
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<BuildWorkStruct>;
}   // namespace ns_hkArrayBase_BuildWorkStruct_expandOne

// @f4 0x14179a5a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_LeafData {
struct RecordArray;

struct Object
{
    uint8_t unk00[512];
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,RecordArray*,uint32_t);

Object* hkArrayBase_expandOne_LeafData(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (RecordArray*)array, 0x200);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_expandOne_LeafData

// @f4 0x14179a5f0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hknpHybridBroadPhase {


// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;


// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void constructWithCopy(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14179a5f0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	constructWithCopy(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, hknpHybridAabbTreeNode* const& e);
}   // namespace ns_hkArrayBase_pushBack_hknpHybridBroadPhase

// @f4 0x14179a640  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_OptimizeStruct_pushBack {
struct RecordArray;

struct OptimizeStruct
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    OptimizeStruct* data;
    int32_t size;
    uint32_t capacity;
};

void hkArrayUtil_reserveMore(void*,RecordArray*,uint32_t);

void hkArrayBase_OptimizeStruct_pushBack(EntryArray* array, void* alloc, const OptimizeStruct* t)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (RecordArray*)array, 0x20);

    OptimizeStruct* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_OptimizeStruct_pushBack

// @f4 0x14179a6a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_UpdateWorkStruct_pushBack {
struct RecordArray;

struct UpdateWorkStruct {
    uint32_t m_nodeIdx;
    uint32_t m_bufferStartIdx;
    uint32_t m_numValidEntries;
    uint32_t m_bufferSize;
    uint32_t m_writeIdxBufferIdx;
    uint32_t m_tHelperIdx;
};

struct EntryArray {
    UpdateWorkStruct* items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,RecordArray*,uint32_t);

void hkArrayBase_UpdateWorkStruct_pushBack(EntryArray* array, void* alloc, const UpdateWorkStruct* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (RecordArray*)array, 0x18);

    UpdateWorkStruct* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->m_nodeIdx = t->m_nodeIdx;
        slot->m_bufferStartIdx = t->m_bufferStartIdx;
        slot->m_numValidEntries = t->m_numValidEntries;
        slot->m_bufferSize = t->m_bufferSize;
        slot->m_writeIdxBufferIdx = t->m_writeIdxBufferIdx;
        slot->m_tHelperIdx = t->m_tHelperIdx;
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_UpdateWorkStruct_pushBack

// @f4 0x14179a720  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hknpHybridBroadPhase {
struct HashSlotCopy;
struct HashTableCopy;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlotCopy*,void*,HashTableCopy*,int,int);

LocalHashSlot* hkArrayBase_reserve_hknpHybridBroadPhase(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((HashSlotCopy*)slot, alloc, (HashTableCopy*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpHybridBroadPhase

// @f4 0x14179a770  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_BuildWorkStruct_reserve {
struct HashSlotCopy;
struct HashTableCopy;
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlotCopy*,void*,HashTableCopy*,int,int);

HashSlot* hkArrayBase_BuildWorkStruct_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((HashSlotCopy*)(slot), alloc, (HashTableCopy*)(table), n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_BuildWorkStruct_reserve

// @f4 0x14179a7c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_TraverseHelper {
struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlotCopy* slot, void* key, HashTableCopy* table, int capacity, int mode);

HashSlotCopy* hkArrayBase_reserve_TraverseHelper(HashTableCopy* table, HashSlotCopy* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_TraverseHelper

// @f4 0x14179a810  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRadixSort_SortData32_reserve {
struct HashSlotCopy;
struct HashTableCopy;
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlotCopy*,void*,HashTableCopy*,int,int);

HashSlot* hkArrayBase_hkRadixSort_SortData32_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((HashSlotCopy*)(slot), alloc, (HashTableCopy*)(table), n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRadixSort_SortData32_reserve

// @f4 0x14179a870  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hknpHybridBroadPhase {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a870
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpHybridBroadPhase

// @f4 0x14179a8d0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_TraverseHelper {
struct Elem {
    uint8_t unk00[20];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a8d0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_TraverseHelper

// @f4 0x14179a930  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkRadixSort_SortData32_setSize {
class hkMemoryAllocator;


class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem);
};

class hkRadixSort {
public:
    struct SortData32 {
        uint32_t m_key;
        uint32_t m_userData;
    };
};

template <typename T>
class hkArrayBase {
public:
    void _setSize(hkMemoryAllocator& alloc, int size);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x14179a930
template <>
void hkArrayBase<hkRadixSort::SortData32>::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkRadixSort::SortData32));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkRadixSort_SortData32_setSize

// @f4 0x14179a9f0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?allocateLeafDataIdx@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAIXZ
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[31];
	};
	unsigned int allocateLeafDataIdx();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
unsigned int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::allocateLeafDataIdx()
{
    ++m_numLeaves;
    unsigned int freeIdx;
    if (m_freeLeafDataIdx.getSize() != 0) {
        freeIdx = m_freeLeafDataIdx.back();
        m_freeLeafDataIdx.popBack();
        LeafData& leaf = m_leafDatas[(int)freeIdx];
        leaf.m_numAabbs = 0;
        leaf.m_age = 0;
        return freeIdx;
    }
    freeIdx = m_leafDatas.getSize();
    m_leafDatas.expandOne();
    LeafData& leaf = m_leafDatas[(int)freeIdx];
    leaf.m_numAabbs = 0;
    leaf.m_age = 0;
    return freeIdx;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179af80  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:476
namespace ns_buildLeafIncremental {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void hkAlgorithm_insertionSort_hkAabb16(void*, int);
void hkAabb16_setExtents(void*, void*, int);

void buildLeafIncremental(void* leaf, Object* leafData)
{
    hkAabb16_setExtents(leaf, &leafData->m10, leafData->m0);
    hkAlgorithm_insertionSort_hkAabb16(&leafData->m10, leafData->m0);
}
}   // namespace ns_buildLeafIncremental

// @f4 0x14179afd0  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:55
namespace ns_hknpShapeQueryInterface_castRay_hknpCollisionQueryContext {
// src: PC_PDB_2019 0x14179afd0

extern "C" unsigned long hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct hkMonitorStreamCommand
{
	const char* m_commandAndMonitor;
	unsigned int m_time0;
	unsigned int m_pad;
};

struct hkMonitorStream
{
	char m_pad0[8];
	hkMonitorStreamCommand* m_cur;
	char m_pad1[8];
	hkMonitorStreamCommand* m_end;
};

static __forceinline void timer_begin(hkMonitorStream* tls, const char* name)
{
	if (tls->m_cur < tls->m_end)
	{
		hkMonitorStreamCommand* cur = tls->m_cur;
		cur->m_commandAndMonitor = name;
		unsigned long long stamp = __rdtsc();
		cur->m_time0 = (unsigned int)stamp;
		tls->m_cur = cur + 1;
	}
}


class hknpCollisionQueryCollector;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
};


struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkFlags<int, unsigned int> m_flags;
};

class hknpCollisionQueryCollector
{
public:
	char m_pad[0x10];
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShape : public hkReferencedObject
{
public:
	virtual int getType() const { return 0; }
	virtual int calcSize() const { return 0; }
	virtual void calcAabb() const {}
	virtual void* getMutationSignals() { return 0; }
	virtual int getNumberOfSupportVertices() const { return 0; }
	virtual const void* getSupportVertices(void*, int) const { return 0; }
	virtual void getSupportingVertex() const {}
	virtual void convertVertexIdsToVertices() const {}
	virtual int getNumberOfFaces() const { return 0; }
	virtual void getFaceInfo() const {}
	virtual int getFaceVertices() const { return 0; }
	virtual int getSupportingFace() const { return 0; }
	virtual float calcMinAngleBetweenFaces() const { return 0; }
	virtual void getSignedDistances() const {}
	virtual int getSignedDistanceContacts() const { return 0; }
	virtual void* createShapeKeyMask() const { return 0; }
	virtual int getShapeKeys() const { return 0; }
	virtual int getLeafShapes() const { return 0; }
	virtual void castRayImpl(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* __restrict collector) const = 0;
};

static __forceinline void hknpShapeQueryInterface_setEOT(hkSimdFloat32 const& frac, hkSimdFloat32* eot)
{
	eot->setMin(*eot, frac);
}

class hknpShapeQueryInterface
{
public:
	static void castRay(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpShape const& targetShape,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(
	hknpCollisionQueryContext* queryContext,
	hknpRayCastQuery const& query,
	hknpShape const& targetShape,
	hknpQueryFilterData const& targetShapeFilterData,
	hknpShapeQueryInfo const& targetShapeInfo,
	hknpCollisionQueryCollector* collector)
{
	hknpCollisionQueryCollector* __restrict c = collector;
	hkMonitorStream* _timerStreamPtr56 = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
	timer_begin(_timerStreamPtr56, "TtCastRay");
	hknpShapeQueryInterface_setEOT(query.m_ray.getFraction(), &c->m_earlyOutThreshold);
	targetShape.castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, c);
	timer_begin(_timerStreamPtr56, str_Et);
}
}   // namespace ns_hknpShapeQueryInterface_castRay_hknpCollisionQueryContext

// @f4 0x14179bb90  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:128
namespace ns_hknpShapeQueryInterface_castShape_hknpShapeQueryInfo {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
};
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    unsigned __int64 m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }
};
struct hknpShapeCastQuery
{
    char filterData[0x20];
    const hknpShape *m_shape;
    hkVector4f m_origin, m_direction;
};
class hknpCollisionQueryCollector
{
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
extern void hknpCollisionQueryDispatcherBase_castShape(const hknpCollisionQueryDispatcherBase *, hknpCollisionQueryContext *,
                          const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                          const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
class hknpShapeQueryInterface
{
  public:
    static void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &,
                          const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179bb90
void hknpShapeQueryInterface::castShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                        const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                                        const hknpQueryFilterData &targetShapeFilterData,
                                        const hknpShapeQueryInfo &targetShapeInfo,
                                        hknpCollisionQueryCollector *collector,
                                        hknpCollisionQueryCollector *startCollector)
{
    Monitor *_timerStreamPtr129 = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    _timerStreamPtr129->timer("TtCastShape");
    hkTransformf queryShapeToWorldFullTransform;
    queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
    queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_origin);
    hknpShapeQueryInfo queryShapeInfoWithFullTransform(queryShapeInfo);
    queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_direction.getComponent<3>());
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    hknpCollisionQueryDispatcherBase_castShape(queryContext->m_dispatcher, queryContext, query, queryShapeInfoWithFullTransform, &targetShape,
                  targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);
    _timerStreamPtr129->timer(str_Et);
}
}   // namespace ns_hknpShapeQueryInterface_castShape_hknpShapeQueryInfo

// @f4 0x14179bee0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_int_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bee0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_int_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14179bf40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bf40)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14179bfa0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bfa0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase

// @f4 0x14179c000  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c000)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2

// @f4 0x14179c060  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_hkAabb16_Node_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c060)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_hkAabb16_Node_hkContainerTempAllocator

// @f4 0x14179c0c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c0c0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14179c120  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TraverseHelper {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c120)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_TraverseHelper

// @f4 0x14179c180  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_OptimizeStruct_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c180)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_OptimizeStruct_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14179c1e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRadixSort_SortData32_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c1e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkRadixSort_SortData32_hkContainerHeapAllocator

// @f4 0x14179c240  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_UpdateWorkStruct_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c240)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_UpdateWorkStruct_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14179c310  Havok/common/base/types/geometry/intspaceutil/hkIntSpaceUtil.inl:115
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// hkIntSpaceUtil::convert4IntToFloatAabbIntSpaceTransposed  // src: PC_PDB_2019 0x14179c310
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h and .inl,
// Common/Base/Types/Geometry/Aabb16/hkAabb16.h).
// Converts four 16-bit integer AABBs to float, transposed: minXYZOut[0..2] get the x, y and z of the four minimum
// corners, maxXYZOut[0..2] those of the four maximum corners.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first


// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one member this file
// defines); a private stand-in until include/ has the class
class hkIntSpaceUtil
{
public:
    static void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16* aabbI, hkVector4* minXYZOut, hkVector4* maxXYZOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl
void hkIntSpaceUtil::convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16* aabbI, hkVector4* __restrict minXYZOut, hkVector4* __restrict maxXYZOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb0; intAabb0.load<4>((const hkUint32*)&aabbI[0]);
    hkIntVector intAabb1; intAabb1.load<4>((const hkUint32*)&aabbI[1]);
    hkIntVector intAabb2; intAabb2.load<4>((const hkUint32*)&aabbI[2]);
    hkIntVector intAabb3; intAabb3.load<4>((const hkUint32*)&aabbI[3]);

    // the minimum corners: interleave the four boxes, then widen each axis to 32 bits
    hkIntVector min_xxyyzz01; min_xxyyzz01.setMergeHead16(intAabb0, intAabb1);
    hkIntVector min_xxyyzz23; min_xxyyzz23.setMergeHead16(intAabb2, intAabb3);
    hkIntVector min_xxxxyyyy04; min_xxxxyyyy04.setMergeHead32(min_xxyyzz01, min_xxyyzz23);
    hkIntVector min_zzzz04; min_zzzz04.setMergeTail32(min_xxyyzz01, min_xxyyzz23);

    hkIntVector min_x04; min_x04.setCombineHead16To32(iZero, min_xxxxyyyy04);
    hkIntVector min_y04; min_y04.setCombineTail16To32(iZero, min_xxxxyyyy04);
    hkIntVector min_z04; min_z04.setCombineHead16To32(iZero, min_zzzz04);

    min_x04.convertS32ToF32(minXYZOut[0]);
    min_y04.convertS32ToF32(minXYZOut[1]);
    min_z04.convertS32ToF32(minXYZOut[2]);

    // the maximum corners, the same way
    hkIntVector max_xxyyzz01; max_xxyyzz01.setMergeTail16(intAabb0, intAabb1);
    hkIntVector max_xxyyzz23; max_xxyyzz23.setMergeTail16(intAabb2, intAabb3);
    hkIntVector max_xxxxyyyy04; max_xxxxyyyy04.setMergeHead32(max_xxyyzz01, max_xxyyzz23);
    hkIntVector max_zzzz04; max_zzzz04.setMergeTail32(max_xxyyzz01, max_xxyyzz23);

    hkIntVector max_x04; max_x04.setCombineHead16To32(iZero, max_xxxxyyyy04);
    hkIntVector max_y04; max_y04.setCombineTail16To32(iZero, max_xxxxyyyy04);
    hkIntVector max_z04; max_z04.setCombineHead16To32(iZero, max_zzzz04);

    max_x04.convertS32ToF32(maxXYZOut[0]);
    max_y04.convertS32ToF32(maxXYZOut[1]);
    max_z04.convertS32ToF32(maxXYZOut[2]);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179c400  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:69
namespace ns_hknpHybridAabbTree_deallocateLeafDataIdx {
struct RecordArray;

struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    IntArray array;
    uint32_t unk50;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,RecordArray*,uint32_t);

void hknpHybridAabbTree_deallocateLeafDataIdx(Owner* owner, int32_t idx)
{
    IntArray* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (RecordArray*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = idx;
    array->unk08++;
    owner->unk24--;
}
}   // namespace ns_hknpHybridAabbTree_deallocateLeafDataIdx

// @f4 0x14179c4b0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_expandOne {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14179c4b0 (struct BuildWorkStruct & hkArray<struct BuildWorkStruct,struct hkContainerTempAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template BuildWorkStruct& hkArray<BuildWorkStruct, hkContainerTempAllocator>::expandOne();
}   // namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_expandOne

// @f4 0x14179c500  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_LeafData {
struct Record
{
    uint64_t unk00;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
};

struct RecordArray
{
    Record* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, RecordArray* array, uint32_t count);

Record* hkArray_expandOne_hknpHybridAabbTree(RecordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x200);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_LeafData

// @f4 0x14179c570  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:396
namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_fillAndReturn {

// The allocator of temporary Havok containers.  src: PC_PDB_2019 (class name)

// Havok's dynamic array: data pointer, element count, capacity and flags.  src: PC_PDB_2019 (class name)
template <class T>
class hkArrayBase {
public:
    T* m_data;                 // src: reasoned name
    int m_size;                // src: reasoned name
    int m_capacityAndFlags;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

// A Havok array with room for N elements inside the object.  src: PC_PDB_2019 (class name)
template <class T, int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];  // src: reasoned name
};

// The bounding-volume tree of the hybrid broad phase.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree {
public:
    // One tree node: its box and the indices of its two children (the second is 0x7fffffff on a leaf).
    // src: PC_PDB_2019 (class name)
    struct Node {
        AabbType m_aabb;        // src: reasoned name
        int m_children[2];      // src: reasoned name
        uint64_t unk18;
    };

    hkArray<Node, hkContainerTempAllocator> m_nodes;  // src: reasoned name
};

// Flattens a tree into a list of levels and the leaves in visiting order.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class TraverseHelper {
public:
    typedef hknpHybridAabbTree<KeyType, ValueType, AabbType> Tree;
    typedef typename Tree::Node Node;

    // One visited node: its first leaf, the leaf counts and level indices of its two subtrees.
    // src: PC_PDB_2019 (class name)
    struct LevelData {
        int m_firstLeaf;     // src: reasoned name
        int m_leftCount;     // src: reasoned name
        int m_rightCount;    // src: reasoned name
        int m_leftLevel;     // src: reasoned name
        int m_rightLevel;    // src: reasoned name
    };

    int fillAndReturn(Node* node, int& levelIndex, int leafIndex);

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_levels;    // src: reasoned name
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves; // src: reasoned name
    Tree* m_tree;                                                          // src: reasoned name
};

// Records the node at the next level and its leaves from leafIndex on; returns the index after its last leaf.
// src: PC_PDB_2019 0x14179c570
template <class KeyType, class ValueType, class AabbType>
int TraverseHelper<KeyType, ValueType, AabbType>::fillAndReturn(Node* node, int& dataLocation, int leafLocation)
{
    LevelData& myData = m_levels.m_data[dataLocation];
    if (node->m_children[1] == 0x7fffffff) {
        myData.m_firstLeaf = leafLocation;
        myData.m_leftCount = 0;
        myData.m_rightCount = 0;
        ++dataLocation;
        m_leaves.m_data[leafLocation] = node;
        return leafLocation + 1;
    }
    myData.m_firstLeaf = leafLocation;
    ++dataLocation;
    myData.m_leftLevel = dataLocation;
    int rightLocation = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[0]], dataLocation, leafLocation);
    myData.m_leftCount = rightLocation - leafLocation;
    myData.m_rightLevel = dataLocation;
    int nextLeafLocation = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[1]], dataLocation, rightLocation);
    myData.m_rightCount = nextLeafLocation - rightLocation;
    return nextLeafLocation;
}

template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::fillAndReturn(Node* node, int& levelIndex, int leafIndex);
}   // namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_fillAndReturn

// @f4 0x14179c6b0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:224
namespace ns_DirtyBodyDispatcher_256_flush {
struct FunctionState
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[0x404];
    void* unk420;
};

void hknpHybridBroadPhaseInternals_assignBodiesToTrees(void* arg1, void* arg2, void* arg3, uint32_t arg4, uint64_t arg5);

void DirtyBodyDispatcher_256_flush(FunctionState* function)
{
    uint64_t arg5 = function->unk08;
    uint32_t arg4 = function->unk18;
    void* arg2 = function->unk10;
    void* arg3 = &function->unk420;
    void* arg1 = function->unk00;
    hknpHybridBroadPhaseInternals_assignBodiesToTrees(arg1, arg2, arg3, arg4, arg5);
    function->unk18 = 0;
}
}   // namespace ns_DirtyBodyDispatcher_256_flush

// @f4 0x14179d650  Havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl:203
namespace ns_hkcdIntersectRayAabbBundle {
// src: name from the game PDB 1.10.155 (hkcdIntersectRayAabbBundle); hkcdRay layout from the PDB
// hkcdIntersectRayAabbBundle (0x14179d650); follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:176-207 and Common/Base/Math/Vector/hkFourTransposedPointsf.inl (setSub/setMulC/setMin/setMax)


class hkFourTransposedPointsf
{
public:
	// default constructor left implicit (the SDK ctor at hkFourTransposedPointsf.h:28 zeroes the vertices; the game function does not)
	inline void setSub(const hkFourTransposedPointsf& v, const hkVector4f& a);
	inline void setMulC(const hkFourTransposedPointsf& v, const hkVector4f& a);
	inline void setMin(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a);
	inline void setMax(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a);
	hkVector4f m_vertices[3];
};

// hkFourTransposedPointsf.inl:84-93
inline void hkFourTransposedPointsf::setSub(const hkFourTransposedPointsf& v, const hkVector4f& a)
{
	hkVector4f ax; ax.setAll(a.getComponent<0>());
	hkVector4f ay; ay.setAll(a.getComponent<1>());
	hkVector4f az; az.setAll(a.getComponent<2>());
	m_vertices[0].setSub(v.m_vertices[0], ax);
	m_vertices[1].setSub(v.m_vertices[1], ay);
	m_vertices[2].setSub(v.m_vertices[2], az);
}

// hkFourTransposedPointsf.inl:123-132
inline void hkFourTransposedPointsf::setMulC(const hkFourTransposedPointsf& v, const hkVector4f& a)
{
	hkVector4f ax; ax.setAll(a.getComponent<0>());
	hkVector4f ay; ay.setAll(a.getComponent<1>());
	hkVector4f az; az.setAll(a.getComponent<2>());
	m_vertices[0].setMul(v.m_vertices[0], ax);
	m_vertices[1].setMul(v.m_vertices[1], ay);
	m_vertices[2].setMul(v.m_vertices[2], az);
}

// hkFourTransposedPointsf.inl:155-160
inline void hkFourTransposedPointsf::setMin(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
{
	m_vertices[0].setMin(v.m_vertices[0], a.m_vertices[0]);
	m_vertices[1].setMin(v.m_vertices[1], a.m_vertices[1]);
	m_vertices[2].setMin(v.m_vertices[2], a.m_vertices[2]);
}

// hkFourTransposedPointsf.inl:162-167
inline void hkFourTransposedPointsf::setMax(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
{
	m_vertices[0].setMax(v.m_vertices[0], a.m_vertices[0]);
	m_vertices[1].setMax(v.m_vertices[1], a.m_vertices[1]);
	m_vertices[2].setMax(v.m_vertices[2], a.m_vertices[2]);
}

// hkcdIntersectRayAabb.inl:166-188
inline hkVector4fComparison hkcdRayDirectionAabbBundleIntersect(const hkVector4f& rayInvDirection, const hkFourTransposedPointsf& aabbMin, const hkFourTransposedPointsf& aabbMax, const hkVector4f& fraction)
{
	hkFourTransposedPointsf dNearTemp;	dNearTemp.setMulC(aabbMin, rayInvDirection);
	hkFourTransposedPointsf dFarTemp;	dFarTemp.setMulC(aabbMax, rayInvDirection);

	hkFourTransposedPointsf dNear;	dNear.setMin(dNearTemp, dFarTemp);
	hkFourTransposedPointsf dFar;	dFar.setMax(dNearTemp, dFarTemp);

	hkVector4f nearYZ;	nearYZ.setMax(dNear.m_vertices[1], dNear.m_vertices[2]);
	hkVector4f farYZ;	farYZ.setMin(dFar.m_vertices[1], dFar.m_vertices[2]);
	hkVector4f nearX;	nearX.setMax(dNear.m_vertices[0], hkVector4f::getZero());
	hkVector4f farX;	farX.setMin(dFar.m_vertices[0], fraction);

	nearX.setMax(nearX, nearYZ);
	farX.setMin(farX, farYZ);

	return nearX.lessEqual(farX);
}

// hkcdIntersectRayAabb.inl:200-207
hkVector4fComparison hkcdIntersectRayAabbBundle(const hkcdRay& ray, const hkFourTransposedPointsf& aabbMin, const hkFourTransposedPointsf& aabbMax, const hkVector4f& fraction)
{
	hkFourTransposedPointsf relMin; relMin.setSub(aabbMin, ray.m_origin);
	hkFourTransposedPointsf relMax; relMax.setSub(aabbMax, ray.m_origin);
	return hkcdRayDirectionAabbBundleIntersect(ray.m_invDirection, relMin, relMax, fraction);
}
}   // namespace ns_hkcdIntersectRayAabbBundle

// @f4 0x14179d8c0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:484
namespace ns_includeCentersToAabb {
// src: PC_PDB_2019 0x14179d8c0

struct Aabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;

    static inline uint16_t max2(uint16_t a, uint16_t b) { return a > b ? a : b; }
    static inline uint16_t min2(uint16_t a, uint16_t b) { return a < b ? a : b; }

    inline void includePoint(const uint32_t (&p)[3]) {
        uint16_t x = (uint16_t)p[0];
        uint16_t y = (uint16_t)p[1];
        uint16_t z = (uint16_t)p[2];
        m_max[0] = max2(m_max[0], x);
        m_max[1] = max2(m_max[1], y);
        m_max[2] = max2(m_max[2], z);
        m_min[0] = min2(m_min[0], x);
        m_min[1] = min2(m_min[1], y);
        m_min[2] = min2(m_min[2], z);
    }
};

struct CenterElem {
    uint32_t unk00;
    uint32_t c[3];
};

void target(const CenterElem* idxStart, int numIdx, Aabb16* aabbInOut) {
    for (int i = 0; i < numIdx; ++i) {
        uint32_t center[3];
        center[0] = idxStart[i].c[0] >> 1;
        center[1] = idxStart[i].c[1] >> 1;
        center[2] = idxStart[i].c[2] >> 1;
        aabbInOut->includePoint(center);
    }
}
}   // namespace ns_includeCentersToAabb

// @f4 0x14179db30  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:210
namespace ns_DirtyBodyDispatcher_256_onBitSet {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x404];
    unsigned char m420; // +0x420
};

struct Object2
{
    int m0; // +0x0
};

void* hknpHybridBroadPhaseInternals_assignBodiesToTrees(void*, void*, void*, int, void*);

void DirtyBodyDispatcher_256_onBitSet(Object* apArg1, int bitIndex)
{
    if (((*(int*)((uint8_t*)apArg1->m8 + (((__int64)bitIndex * 9) + ((__int64)bitIndex * 9)) * 8 + 0x6c)) + 1) != 0)
    {
        if (((uint8_t*)apArg1->m10 + (__int64)apArg1->m18 * 4) != 0)
        {
            Object2* sub = (Object2*)((uint8_t*)apArg1->m10 + (__int64)apArg1->m18 * 4);
            sub->m0 = bitIndex;
        }
        ++apArg1->m18;
        if (apArg1->m18 == 0x100)
        {
            hknpHybridBroadPhaseInternals_assignBodiesToTrees(apArg1->m0, apArg1->m10, &apArg1->m420, 0x100, apArg1->m8);
            apArg1->m18 = 0;
        }
    }
}
}   // namespace ns_DirtyBodyDispatcher_256_onBitSet

// @f4 0x14179dba0  Havok/physics/physics/collide/broadphase/hknpBroadPhase.h:95

class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodyBuffer);
};

// src: PC_PDB_2019 0x14179dba0
void hknpBroadPhase::optimize(hknpBody* bodyBuffer)
{
}

// @f4 0x14179dbb0  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_popBack_hknpHybridAabbTree {
// src: PC_PDB_2019 0x14179dbb0  void hkArrayBase<OptimizeStruct>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_popBack_hknpHybridAabbTree

// @f4 0x14179dbc0  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_BuildWorkStruct_popBack {
// src: PC_PDB_2019 0x14179dbc0  void hkArrayBase<BuildWorkStruct>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_BuildWorkStruct_popBack

// @f4 0x14179dbd0  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_OptimizeStruct_popBack {
// src: PC_PDB_2019 0x14179dbd0  void hkArrayBase<UpdateWorkStruct>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_OptimizeStruct_popBack

// @f4 0x14179dbe0  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_UpdateWorkStruct_popBack {
// src: PC_PDB_2019 0x14179dbe0  void hkArrayBase<UpdateWorkStruct>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_UpdateWorkStruct_popBack

// @f4 0x14179dbf0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14179dbf0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerTempAllocator>::pushBack(unsigned int const& e);
}   // namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_pushBack

// @f4 0x14179dc40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpHybridBroadPhase {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hknpHybridBroadPhase

// @f4 0x14179dca0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_OptimizeStruct_hkContainerTempAllocator_pushBack {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct OptimizeStruct
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    OptimizeStruct* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_OptimizeStruct_hkContainerTempAllocator_pushBack(EntryArray* array, const OptimizeStruct* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, 0x20);

    OptimizeStruct* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_OptimizeStruct_hkContainerTempAllocator_pushBack

// @f4 0x14179dd00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_UpdateWorkStruct_hkContainerTempAllocator_pushBack {
struct RecordArray;


struct EntryArray {
    UpdateWorkStruct* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint32_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,RecordArray*,uint32_t);

void hkArray_UpdateWorkStruct_hkContainerTempAllocator_pushBack(EntryArray* array, const UpdateWorkStruct* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (RecordArray*)array, 0x18);

    UpdateWorkStruct* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->m_nodeIdx = e->m_nodeIdx;
        slot->m_bufferStartIdx = e->m_bufferStartIdx;
        slot->m_numValidEntries = e->m_numValidEntries;
        slot->m_bufferSize = e->m_bufferSize;
        slot->m_writeIdxBufferIdx = e->m_writeIdxBufferIdx;
        slot->m_tHelperIdx = e->m_tHelperIdx;
    }
    ++array->size;
}
}   // namespace ns_hkArray_UpdateWorkStruct_hkContainerTempAllocator_pushBack

// @f4 0x14179dd80  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:273

struct Node16 {
    hkAabb16 m_aabb;
    unsigned int m_data;
    unsigned int m_next;
    unsigned int m_pad[2];
};
struct HybridTree {
    Node16* m_nodes;
    unsigned char m_pad[24];
    unsigned int m_rootNodeIdx;
    unsigned char m_pad2[84 - 36];
};

// hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_queryAabb: static queryAabb of the hybrid AABB tree
void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_queryAabb(const HybridTree* tree, unsigned int rootNodeIdx, const hkAabb16& queryVolume,
                   hkArray<unsigned int, hkContainerHeapAllocator>& leafIdxOut) throw()
{
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        return;
    }
    hkInplaceArray<unsigned int, 128> stack;
    int iIdx = rootNodeIdx;
    for (;;) {
        const Node16& node = tree->m_nodes[iIdx];
        unsigned int d0 = (unsigned int)queryVolume.m_max[2] - node.m_aabb.m_min[2];
        unsigned int d1 = (unsigned int)node.m_aabb.m_max[2] - queryVolume.m_min[2];
        unsigned int d2 = *(const unsigned int*)&node.m_aabb.m_max[0] - *(const unsigned int*)&queryVolume.m_min[0];
        unsigned int d3 = *(const unsigned int*)&queryVolume.m_max[0] - *(const unsigned int*)&node.m_aabb.m_min[0];
        if (((d0 | d1 | d2 | d3) & 0x80008000) == 0) {
            iIdx = node.m_next;
            if (iIdx != 0x7fffffff) {
                unsigned int child = node.m_data;
                stack.pushBack(child);
                continue;
            }
            leafIdxOut.pushBack(node.m_data);
        }
        if (stack.isEmpty()) {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
