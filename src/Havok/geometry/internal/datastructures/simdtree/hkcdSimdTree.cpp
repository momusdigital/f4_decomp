// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/ByteBuffer.h"
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "hkAabb16.h"
#include "havok_base.h"
#include "shared/HeapAllocator.h"

// @f4 0x141837e30  Havok/common/base/math/functions/hkmathfuncs.h:100
void powf_2();

void hkMath_pow(void)
{
    powf_2();
    return;
}

// @f4 0x141837e40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:904
namespace ns_hkcdSimdTree_ctor_hkFinishLoadedObjectFlag {
struct hkcdSimdTree;

struct hkcdSimdTree
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char hkcdSimdTree_vftable[];
void hkcdSimdTree_clear(hkcdSimdTree*, int);

void* hkcdSimdTree_ctor(hkcdSimdTree* apArg1, int f)
{
    apArg1->m0 = hkcdSimdTree_vftable;
    if (f != 0)
    {
        if (apArg1->m10 < 2)
        {
            hkcdSimdTree_clear(apArg1, f);
        }
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTree_ctor_hkFinishLoadedObjectFlag

// @f4 0x141838590  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:923
namespace ns_hkcdSimdTree_buildFromAabbs_hkAabb {
class hkAabb;
struct hkcdSimdTree;
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromAabbs[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromAabbs(hkcdSimdTree* apArg1, void* buildContext, void* aabbs)
{
    StackObj20 refit;
    refit.m8 = aabbs;
    refit.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromAabbs;
    hkcdSimdTreeUtils_Build_build(buildContext, apArg1, &refit);
}
}   // namespace ns_hkcdSimdTree_buildFromAabbs_hkAabb

// @f4 0x1418385d0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:935
namespace ns_hkcdSimdTree_buildFromAabbs_hkIntSpaceUtil {
// hkcdSimdTree::buildFromAabbs, Havok SimdTree builder entry point.
// src: PC_PDB_2019 0x1418385d0

__declspec(align(16)) struct hkVector4f
{
    float x, y, z, w;
};



class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdSimdTree
{

    struct Node;
    struct BuildContext;

    void buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride);
};

class hkcdSimdTreeUtils
{
public:
    struct Build
    {
        struct IRefit
        {
            virtual void refitBranch(const hkVector4f* leaves, int numLeaves, unsigned int* keys, hkcdSimdTree::Node& node, int level, int numLevels) const = 0;
            virtual void refitNode(const hkVector4f* leaves, int numLeaves, const hkcdSimdTree::Node* nodes, unsigned int* keys, hkcdSimdTree::Node& out) const = 0;
        };

        struct GetLeafAabbFromAabbs16
        {
            hkIntSpaceUtil m_intSpace;
            const hkAabb16* m_aabbs;
            int m_stride;

            GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
                : m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
        };

        template<class T>
        struct RefitT : IRefit
        {
            T m_getLeaf;

            RefitT(const T& getLeaf) : m_getLeaf(getLeaf) {}

            virtual void refitBranch(const hkVector4f*, int, unsigned int*, hkcdSimdTree::Node&, int, int) const;
            virtual void refitNode(const hkVector4f*, int, const hkcdSimdTree::Node*, unsigned int*, hkcdSimdTree::Node&) const;
        };

        static void build(hkcdSimdTree::BuildContext& buildContext, hkcdSimdTree& tree, const IRefit* refit);
    };
};

void hkcdSimdTree::buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
{
    hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16 getLeafAabb(intSpace, aabbs, stride);
    hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> refit(getLeafAabb);
    hkcdSimdTreeUtils::Build::build(buildContext, *this, &refit);
}
}   // namespace ns_hkcdSimdTree_buildFromAabbs_hkIntSpaceUtil

// @f4 0x141838670  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:947
namespace ns_hkcdSimdTree_buildFromSpheres {
class hkVector4f;
struct hkcdSimdTree;
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromSpheres[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromSpheres(hkcdSimdTree* apArg1, void* buildContext, void* spheres)
{
    StackObj20 refit;
    refit.m8 = spheres;
    refit.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromSpheres;
    hkcdSimdTreeUtils_Build_build(buildContext, apArg1, &refit);
}
}   // namespace ns_hkcdSimdTree_buildFromSpheres

// @f4 0x1418386b0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:959
namespace ns_hkcdSimdTree_buildCustom {
struct hkcdSimdTree;
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromICustomRefit[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildCustom(hkcdSimdTree* apArg1, void* buildContext, void* customRefit)
{
    StackObj20 refit;
    refit.m8 = customRefit;
    refit.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable_GetLeafAabbFromICustomRefit;
    hkcdSimdTreeUtils_Build_build(buildContext, apArg1, &refit);
}
}   // namespace ns_hkcdSimdTree_buildCustom

// @f4 0x1418386f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1068
namespace ns_hkcdSimdTree_countLeaves_bool {
struct hkcdSimdTreeNode
{
    char pad[0x60];
    uint32_t m_data[4];             // 0x60
};



class hkcdSimdTree : public hkBaseObject
{
public:
    int countLeaves(int nodeIndex, bool recurse) const;

    hkArray<hkcdSimdTreeNode> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x1418386f0
int hkcdSimdTree::countLeaves(int nodeIndex, bool recurse) const
{
    const hkcdSimdTreeNode& node = m_nodes[nodeIndex];
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        uint32_t child = node.m_data[i];
        if (child & 1)
        {
            count++;
        }
        else if (child && recurse)
        {
            count += countLeaves(child >> 1, true);
        }
    }
    return count;
}
}   // namespace ns_hkcdSimdTree_countLeaves_bool

// @f4 0x141838770  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1087
namespace ns_hkcdSimdTree_countLeaves_hkArray {

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkArrayUtil
{
    hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }

    void _reserve(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
    }

    void setSize(int n, const T& fill)
    {
        _reserve(n);
        int old = m_size;
        int diff = n - old;
        T* p = m_data + old;
        for (int i = 0; i < diff; ++i)
            p[i] = fill;
        m_size = n;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct Node { char pad[0x70]; };

int hkcdSimdTreeUtils_countLeavesRecurse(const Node* nodes, int nodeIndex, int* counters);   // hkcdSimdTreeUtils::countLeavesRecurse


class hkcdSimdTree : public hkBaseObject
{
public:
    void countLeaves(hkArray<int>& counters) const;

    hkArray<Node> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x141838770
void hkcdSimdTree::countLeaves(hkArray<int>& counters) const
{
    counters.clear();
    int numNodes = m_nodes.m_size;
    counters.setSize(numNodes, 0);
    int* data = counters.begin();
    *data = hkcdSimdTreeUtils_countLeavesRecurse(m_nodes.m_data, 1, data);
}
}   // namespace ns_hkcdSimdTree_countLeaves_hkArray

// @f4 0x141838ac0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1140
namespace ns_hkcdDynamicSimdTree_clear {
struct HashSlot;
struct HashTable;

struct State {
    uint32_t* data;
    int32_t count;
    int32_t flags;
};

struct hkcdDynamicSimdTree {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    State* state;
    uint64_t unk240;
    uint32_t* array;
    int32_t arrayCount;
    uint32_t unk254;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint32_t unk280;
    void clear(bool flag);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_clear(hkcdDynamicSimdTree* owner);
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkcdDynamicSimdTree::clear(bool keepLeaves)
{
    hkcdSimdTree_clear(this);

    unk130 = 0;
    State* state = (State *)(&this->state);
    state->count = 0;

    int32_t flags = (&state->flags)[0] & 0x3fffffff;
    if (flags < 2) {
        int32_t doubled = flags * 2;
        int32_t count = 2;
        if (doubled > count)
            count = doubled;
        uint32_t local;
        hkArrayUtil_reserve((HashSlot*)&local, &hkContainerHeapAllocator_s_alloc, (HashTable*)state, count, 4);
    }

    (&state->count)[0] = 2;
    uint32_t* buffer = state->data;
    *buffer = 0;
    buffer = state->data;
    buffer[1] = 0;

    if (!keepLeaves) {
        arrayCount = 0;
        unk20 = 0;
    }

    for (int32_t i = 0; i < arrayCount; i++)
        array[i] = 0;

    unk280 = 0;
}
}   // namespace ns_hkcdDynamicSimdTree_clear

// @f4 0x141838ba0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1163
struct Elem70_838ba0 {
    char pad[0x70];
};

struct Obj {
    char pad[8];
    hkArray<Elem70_838ba0> m_arr8;
    char pad2[0x238 - 0x18];
    hkArray<int> m_arr238;
    hkArray<int> m_arr248;

    void hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag);
};

void Obj::hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag) {
    m_arr8.reserve(n + 2);
    m_arr238.reserve(m_arr8.getCapacity());
    int oldSize = m_arr248.getSize();
    if (resizeFlag) {
        m_arr248.setSize(n);
    } else {
        m_arr248.reserve(n);
    }
    for (int i = oldSize; i < m_arr248.getSize(); ++i) {
        m_arr248[i] = 0;
    }
}

// @f4 0x141838d00  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1179
namespace ns_hkcdDynamicSimdTree_allocateLeaf {
// src: PC_PDB_2019 0x141838d00

template <int N>
struct hkIntInplaceArray : hkArray<int, hkContainerHeapAllocator> {
    int storage[N];
};

struct hkcdDynamicSimdTree {
    char pad[0x18];
    hkIntInplaceArray<64> m_freeLeaves;
    hkIntInplaceArray<64> m_freeNodes;
    hkArray<int, hkContainerHeapAllocator> m_nodesParents;
    hkArray<int, hkContainerHeapAllocator> m_leavesLocations;

    int allocateLeaf();
};

int hkcdDynamicSimdTree::allocateLeaf()
{
    int index;
    if (m_freeLeaves.getSize()) {
        index = m_freeLeaves.back();
        m_freeLeaves.popBack();
    } else {
        index = m_leavesLocations.getSize();
        m_leavesLocations.expandOne();
    }
    m_leavesLocations[index] = 0;
    return index;
}
}   // namespace ns_hkcdDynamicSimdTree_allocateLeaf

// @f4 0x141838d90  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1197
namespace ns_hkcdDynamicSimdTree_releaseLeaf {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





class hkcdSimdTree {
public:
    void* m_nodes[2];
    int m_root;
    int m_pad;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    // Where a node or leaf sits in the tree: zero means nowhere.
    struct Location {
        void clear() { m_data = 0; }
        unsigned int m_data;
    };

    void releaseLeaf(int leaf);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 18
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    char m_allocationLock[0x28];                                                // 258
    int m_numAllocations;                                                       // 280
};

// src: PC_PDB_2019 0x141838d90
void hkcdDynamicSimdTree::releaseLeaf(int leaf)
{
    m_leavesLocations[leaf].clear();
    m_freeLeaves.pushBack(leaf);
}
}   // namespace ns_hkcdDynamicSimdTree_releaseLeaf

// @f4 0x141839460  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1296
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicSimdTree_insertLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const unsigned char __ImageBase[];
// Q14: The two lookup tables share a single image-relative base.
const unsigned int firstIndexRva = 0x2dcab80;
const unsigned int comparisonMaskRva = 0x2dcb6d0;

__forceinline int getIndexOfFirstComponentSet(const __m128& comparison)
{
    const unsigned char* firstIndex = __ImageBase + firstIndexRva;
    // Q14: Load the comparison separately from the empty-child test.
    return firstIndex[_mm_movemask_ps(_mm_load_ps(comparison.m128_f32))];
}

template <int Coordinate>
__forceinline void SetChildBound(hkVector4f& bound, const hkVector4f& value, hkLong maskOffset)
{
    const hkInt32* masks = reinterpret_cast<const hkInt32*>(__ImageBase + comparisonMaskRva);
    const __m128 blend = _mm_load_ps(reinterpret_cast<const float*>(masks + maskOffset));
    const __m128 lane = _mm_shuffle_ps(value.m_quad, value.m_quad, Coordinate * 0x55);
    bound.m_quad = _mm_or_ps(_mm_and_ps(lane, blend), _mm_andnot_ps(blend, bound.m_quad));
}

// src: PDB 1.10.155
struct hkcdFourAabb
{
    hkVector4f m_lx, m_hx;
    hkVector4f m_ly, m_hy;
    hkVector4f m_lz, m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];

        __forceinline void copyChildBounds(int child, const Node& source, int sourceChild)
        {
            m_lx.m_quad.m128_i32[child] = source.m_lx.m_quad.m128_i32[sourceChild];
            m_hx.m_quad.m128_i32[child] = source.m_hx.m_quad.m128_i32[sourceChild];
            m_ly.m_quad.m128_i32[child] = source.m_ly.m_quad.m128_i32[sourceChild];
            m_hy.m_quad.m128_i32[child] = source.m_hy.m_quad.m128_i32[sourceChild];
            m_lz.m_quad.m128_i32[child] = source.m_lz.m_quad.m128_i32[sourceChild];
            m_hz.m_quad.m128_i32[child] = source.m_hz.m_quad.m128_i32[sourceChild];
        }
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hkcdDynamicSimdTree : hkcdSimdTree
{
    struct ThreadContext : hkInplaceArray<int, 64, hkContainerHeapAllocator> {};

    struct Location
    {
        unsigned int m_node : 30;
        unsigned int m_child : 2;

        Location(int node, int child)
        {
            m_node = static_cast<unsigned int>(node);
            m_child = static_cast<unsigned int>(child);
        }
    };

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;

    int allocateNode(bool threaded);
    int insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext);

    __forceinline int allocateNodeAndSetParent(Location parent, ThreadContext* threadContext)
    {
        int nodeIndex;
        if (threadContext && threadContext->getSize())
        {
            nodeIndex = threadContext->back();
            threadContext->popBack();
        }
        else
        {
            nodeIndex = allocateNode(threadContext != 0);
        }
        m_nodesParents[nodeIndex] = parent;
        if (parent.m_node)
        {
            // Q14: Preserve the distinct widths of the node and lane indices.
            const int parentIndex = parent.m_node;
            const hkUlong parentChild = parent.m_child;
            m_nodes[parentIndex].m_data[parentChild] = 2 * nodeIndex;
        }
        return nodeIndex;
    }
};

// src: PC_PDB_2019 0x141839460
int hkcdDynamicSimdTree::insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext)
{
    const __m128 aabbTwiceCenter = _mm_add_ps(aabb.m_min.m_quad, aabb.m_max.m_quad);
    int childIndex = -1;
    const __m128 cx = _mm_shuffle_ps(aabbTwiceCenter, aabbTwiceCenter, 0x00);
    const __m128 cy = _mm_shuffle_ps(aabbTwiceCenter, aabbTwiceCenter, 0x55);
    const __m128 cz = _mm_shuffle_ps(aabbTwiceCenter, aabbTwiceCenter, 0xaa);
    int nodeIndex = root;
    do
    {
        const hkLong parentIndex = nodeIndex;
        Node* node = m_nodes.begin() + parentIndex;
        hkVector4fComparison empty;
        empty.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(
            _mm_load_si128(reinterpret_cast<const __m128i*>(node->m_data)), _mm_setzero_si128()));
        if (static_cast<bool>(_mm_movemask_ps(empty.m_mask)))
        {
            childIndex = getIndexOfFirstComponentSet(empty.m_mask);
            continue;
        }

        // Choose the closest child by the largest squared axis distance.
        const __m128 dx = _mm_sub_ps(_mm_add_ps(node->m_hx.m_quad, node->m_lx.m_quad), cx);
        const __m128 dy = _mm_sub_ps(_mm_add_ps(node->m_hy.m_quad, node->m_ly.m_quad), cy);
        const __m128 dz = _mm_sub_ps(_mm_add_ps(node->m_hz.m_quad, node->m_lz.m_quad), cz);
        const __m128 max_xy = _mm_max_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy));
        const __m128 max_xyz = _mm_max_ps(max_xy, _mm_mul_ps(dz, dz));
        const __m128 pairMin = _mm_min_ps(_mm_shuffle_ps(max_xyz, max_xyz, 0x4e), max_xyz);
        const __m128 laneMin = _mm_min_ps(pairMin, _mm_shuffle_ps(pairMin, pairMin, 0xb1));
        hkVector4fComparison nearest;
        nearest.m_mask = _mm_cmple_ps(max_xyz, _mm_shuffle_ps(laneMin, laneMin, 0x00));
        const int bestChild = getIndexOfFirstComponentSet(nearest.m_mask);
        const unsigned int currentChildData = node->m_data[bestChild];
        if (currentChildData & 1)
        {
            // Split the occupied lane into a node holding the old and new leaves.
            const hkLong existingLeaf = static_cast<int>(currentChildData >> 1);
            Location* const leafLocations = m_leavesLocations.begin();
            nodeIndex = allocateNodeAndSetParent(Location(nodeIndex, bestChild), threadContext);
            Node& newNode = m_nodes[nodeIndex];
            node = m_nodes.begin() + parentIndex;
            newNode.copyChildBounds(0, *node, bestChild);
            // Q14: Prepare the location before publishing the old leaf in the new node.
            const Location movedLeaf(nodeIndex, 0);
            newNode.m_data[0] = currentChildData;
            leafLocations[existingLeaf] = movedLeaf;
            childIndex = 1;
        }
        else
        {
            nodeIndex = currentChildData >> 1;
        }

        // Q14: Keep the X bounds as separate scalar inputs to preserve their spill order.
        const float incomingMinX = aabb.m_min(0);
        const float previousMinX = node->m_lx(bestChild);
        const __m128 previousMin = _mm_load_ss(&previousMinX);
        const __m128 incomingMin = _mm_load_ss(&incomingMinX);
        node->m_lx(bestChild) = _mm_cvtss_f32(_mm_min_ss(previousMin, incomingMin));
        const float incomingMaxX = aabb.m_max(0);
        node->m_hx(bestChild) = hkMath::max2(node->m_hx(bestChild), incomingMaxX);
        node->m_ly(bestChild) = hkMath::min2(node->m_ly(bestChild), aabb.m_min(1));
        node->m_hy(bestChild) = hkMath::max2(node->m_hy(bestChild), aabb.m_max(1));
        node->m_lz(bestChild) = hkMath::min2(node->m_lz(bestChild), aabb.m_min(2));
        node->m_hz(bestChild) = hkMath::max2(node->m_hz(bestChild), aabb.m_max(2));
    }
    while (childIndex == -1);

    Node& node = m_nodes[nodeIndex];
    const int maskOffset = (1 << childIndex) << 2;
    SetChildBound<0>(node.m_lx, aabb.m_min, maskOffset);
    SetChildBound<0>(node.m_hx, aabb.m_max, maskOffset);
    SetChildBound<1>(node.m_ly, aabb.m_min, maskOffset);
    SetChildBound<1>(node.m_hy, aabb.m_max, maskOffset);
    SetChildBound<2>(node.m_lz, aabb.m_min, maskOffset);
    SetChildBound<2>(node.m_hz, aabb.m_max, maskOffset);
    node.m_data[childIndex] = (2 * static_cast<unsigned int>(leaf)) | 1;
    const Location location(nodeIndex, childIndex);
    m_leavesLocations[leaf] = location;
    return nodeIndex;
}
}   // namespace ns_hkcdDynamicSimdTree_insertLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418398a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1373
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicSimdTree_updateLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155
struct hkcdFourAabb
{
    hkVector4f m_lx, m_hx;
    hkVector4f m_ly, m_hy;
    hkVector4f m_lz, m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hkcdDynamicSimdTree : hkcdSimdTree
{
    struct ThreadContext : hkInplaceArray<int, 64, hkContainerHeapAllocator> {};

    struct Location
    {
        unsigned int m_node : 30;
        unsigned int m_child : 2;
    };

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;

    int insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext);
    int removeLeaf(int leaf, ThreadContext* threadContext);
    bool updateLeaf(int leaf, const hkAabb& aabb, bool reinsertFromTheRoot, ThreadContext* threadContext);
};

// src: PC_PDB_2019 0x1418398a0
bool hkcdDynamicSimdTree::updateLeaf(int leaf, const hkAabb& aabb, bool reinsertFromTheRoot, ThreadContext* threadContext)
{
    const int oldNode = m_leavesLocations[leaf].m_node;

    int newNode;
    if (reinsertFromTheRoot)
    {
        removeLeaf(leaf, threadContext);
        newNode = 1;
    }
    else
    {
        const int insNode = removeLeaf(leaf, threadContext);

        const __m128 min = aabb.m_min.m_quad;
        const __m128 max = aabb.m_max.m_quad;
        const __m128 minX = _mm_shuffle_ps(min, min, 0x00);
        const __m128 minY = _mm_shuffle_ps(min, min, 0x55);
        const __m128 maxX = _mm_shuffle_ps(max, max, 0x00);
        const __m128 maxY = _mm_shuffle_ps(max, max, 0x55);
        const __m128 minZ = _mm_shuffle_ps(min, min, 0xaa);
        const __m128 maxZ = _mm_shuffle_ps(max, max, 0xaa);

        const Location* const parents = m_nodesParents.begin();
        Location location = parents[insNode];
        newNode = insNode;
        while (location.m_node)
        {
            const Node& node = m_nodes[location.m_node];
            const __m128 mask = _mm_and_ps(
                _mm_and_ps(
                    _mm_and_ps(_mm_cmple_ps(maxY, node.m_hy.m_quad), _mm_cmple_ps(node.m_ly.m_quad, minY)),
                    _mm_and_ps(_mm_cmple_ps(maxX, node.m_hx.m_quad), _mm_cmple_ps(node.m_lx.m_quad, minX))),
                _mm_and_ps(_mm_cmple_ps(maxZ, node.m_hz.m_quad), _mm_cmple_ps(node.m_lz.m_quad, minZ)));
            const unsigned int bits = static_cast<unsigned int>(_mm_movemask_ps(mask));
            if (bits & (1u << location.m_child))
                break;
            newNode = location.m_node;
            location = parents[newNode];
        }
    }

    return insertLeaf(leaf, aabb, newNode, threadContext) == oldNode;
}
}   // namespace ns_hkcdDynamicSimdTree_updateLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14183abd0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1558
namespace ns_hkcdDynamicSimdTree_releaseThreadContexts {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N> struct hkInplaceArray : public hkArrayBase<T> {
    T m_storage[N];
};

struct hkcdSimdTree { char pad[0x18]; };

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct ThreadContext : public hkInplaceArray<int, 64> {};
    void releaseThreadContexts(ThreadContext* contexts, int numContexts);
    char pad0[0x128 - 0x18];
    hkInplaceArray<int, 64> m_freeNodes;
};

// src: PC_PDB_2019 0x14183abd0
void hkcdDynamicSimdTree::releaseThreadContexts(ThreadContext* contexts, int numContexts)
{
    for (int i = 0; i < numContexts; i++)
    {
        m_freeNodes._append(hkContainerHeapAllocator_s_alloc, contexts[i].m_data, contexts[i].m_size);
        contexts[i].m_size = 0;
    }
}
}   // namespace ns_hkcdDynamicSimdTree_releaseThreadContexts

// @f4 0x14183ae30  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:195
namespace ns_hkcdSimdTreeUtils_countLeavesRecurse {
struct Object
{
    uint32_t flags;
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
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
};

struct Node
{
    uint8_t unk00[0x60];
    Object entries[1];
};

int hkcdSimdTreeUtils_countLeavesRecurse(Node* table, int index, int* out);

int hkcdSimdTreeUtils_countLeavesRecurse(Node* nodes, int nodeIndex, int* counters)
{
    int count = 0;
    Object* entry = &nodes->entries[nodeIndex];
    for (int i = 0; i < 4; ++i)
    {
        uint32_t data = entry->flags;
        if (data != 0)
        {
            if ((data & 1) != 0)
            {
                ++count;
            }
            else
            {
                count += hkcdSimdTreeUtils_countLeavesRecurse(nodes, (int)(data >> 1), counters);
            }
        }
        entry = (Object*)((uint32_t*)entry + 1);
    }
    counters[nodeIndex] = count;
    return count;
}
}   // namespace ns_hkcdSimdTreeUtils_countLeavesRecurse

// @f4 0x14183aeb0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:216
namespace ns_hkcdSimdTreeUtils_getMaxDepth {
namespace hkcdSimdTree {
struct Node {
    unsigned char data[112];
};
}

struct Node {
    static int getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth);
};

int Node::getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth)
{
    hkcdSimdTree::Node const* node = nodes + nodeIndex;
    int32_t maxDepth = depth;
    for (int i = 0; i < 4; ++i) {
        uint32_t child = *(uint32_t const*)((uint8_t const*)node + 0x60 + i * 4);
        if (child == 0)
            continue;
        if (0U != (1U & child))
            continue;
        int childDepth = getMaxDepth(nodes, (int)(child >> 1), depth + 1);
        maxDepth = maxDepth > childDepth ? maxDepth : childDepth;
    }
    return maxDepth;
}
}   // namespace ns_hkcdSimdTreeUtils_getMaxDepth

// @f4 0x14183af40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_1_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183af40
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_1_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183b2e0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_1_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x14183b2e0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_1_GetLeafAabbFromICustomRefit
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bb60  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_2_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183bb60
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_2_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bf00  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_2_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x14183bf00
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_2_GetLeafAabbFromICustomRefit
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183c780  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_3_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183c780
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_3_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183cb20  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_3_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x14183cb20
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_3_GetLeafAabbFromICustomRefit
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d3a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_0_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183d3a0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_0_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d740  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_0_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x14183d740
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_0_GetLeafAabbFromICustomRefit
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183dfc0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183dfc0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183e850  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs {
// src: PC_PDB_2019 0x14183e850
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183fe80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x14183fe80
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector zero;
        zero.setZero();
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();
    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const = 0;
    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const = 0;

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        __forceinline GetClusterAabb(const TGetLeafAabb& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeafAabb)
            , m_points(points)
            , m_log2ClusterSize(log2ClusterSize)
            , m_clusterSizeMask(static_cast<hkUint32>((1 << log2ClusterSize) - 1))
        {
        }

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

template <typename TGetLeafAabb>
struct RefitT : public IRefit {
    const TGetLeafAabb m_getLeafAabb;

    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const
    {
        if (log2ClusterSize != 0) {
            const GetClusterAabb<TGetLeafAabb> getClusterAabb(m_getLeafAabb, points, log2ClusterSize);
            _refitNode(getClusterAabb, nodes, node);
        } else {
            _refitNode(m_getLeafAabb, nodes, node);
        }
    }

    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const;
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840490  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs {
// src: PC_PDB_2019 0x141840490
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840ff0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromSpheres {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);

    template <class GetLeafAabb>
    static void _refitBranch(const GetLeafAabb &getLeafAabb, hkcdSimdTree::Node *__restrict nodes,
                             int firstNode, int numNodes);
};

// src: PC_PDB_2019 0x141840ff0
template <>
void IRefit::_refitBranch<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                  hkcdSimdTree::Node *__restrict nodes,
                                                  int firstNode, int numNodes) {
    if (numNodes) {
        hkcdSimdTree::Node *stopNode = nodes + firstNode;
        hkcdSimdTree::Node *currentNode = nodes + firstNode + numNodes - 1;
        do {
            hkcdSimdTree::Node *node = currentNode;

            hkAabb aabb0, aabb1, aabb2, aabb3;
            _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
            _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
            _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
            _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
                aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
                aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            node->m_lx = aabb0.m_min;
            node->m_hx = aabb0.m_max;
            node->m_ly = aabb1.m_min;
            node->m_hy = aabb1.m_max;
            node->m_lz = aabb2.m_min;
            node->m_hz = aabb2.m_max;

            --currentNode;
        } while (currentNode >= stopNode);
    }
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromSpheres
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141841590  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x141841590
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141841da0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromAabbs {
// src: PC_PDB_2019 0x141841da0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromAabbs
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141843810  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromAabbs {
// src: PC_PDB_2019 0x141843810
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromAabbs
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844290  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromSpheres {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);
};

// src: PC_PDB_2019 0x141844290
template <>
void IRefit::_refitNode<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                const hkcdSimdTree::Node *nodes,
                                                hkcdSimdTree::Node *__restrict node) {
    hkAabb aabb0, aabb1, aabb2, aabb3;
    _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
    _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
    _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
    _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
        aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
        aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    node->m_lx = aabb0.m_min;
    node->m_hx = aabb0.m_max;
    node->m_ly = aabb1.m_min;
    node->m_hy = aabb1.m_max;
    node->m_lz = aabb2.m_min;
    node->m_hz = aabb2.m_max;
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromSpheres
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141844c40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_bool_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141844c40

extern char hkContainerHeapAllocator_s_alloc[];


class BoolArray {
public:
    bool* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_bool_hkContainerHeapAllocator_dtor(BoolArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(bool)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_dtor

// @f4 0x141844cb0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_int_64_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_64_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_64_hkContainerHeapAllocator_dtor

// @f4 0x141844d50  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.h:152
namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdSimdTree_IParallelBuild_IRunnable_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_operator_delete

// @f4 0x141844e00  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:331
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x141844e00
#define IREFIT_OP_INLINE
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2


class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::operator()(hkUint32, hkAabb* __restrict) const;
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_GetLeafAabbFromAabbs16
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844f80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:331
namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_GetLeafAabbFromICustomRefit {


class ICustomRefit
{
public:
    virtual void Slot0();
    virtual void getLeafAabb(unsigned int leaf, hkAabb& aabb) const = 0;
};

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromICustomRefit
{
    void operator()(unsigned int leaf, hkAabb& aabb) const { m_refit->getLeafAabb(leaf, aabb); }
    const ICustomRefit* m_refit;
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        // src: PC_PDB_2019 0x141844f80
        void operator()(unsigned int cluster, hkAabb* __restrict aabb) const;

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const unsigned int m_clusterSizeMask;
    };
};

template<class GetLeafAabb>
void IRefit::GetClusterAabb<GetLeafAabb>::operator()(unsigned int cluster, hkAabb* __restrict aabb) const
{
    int clusterSize = (cluster & m_clusterSizeMask) + 1;
    int clusterOrigin = (int)(cluster >> m_log2ClusterSize);
    m_getLeafAabb(m_points[clusterOrigin].getInt24W(), *aabb);
    for (long long i = 1; i < clusterSize; i++)
    {
        hkAabb tmp_aabb;
        m_getLeafAabb(m_points[clusterOrigin + i].getInt24W(), tmp_aabb);
        aabb->includeAabb(tmp_aabb);
    }
}

template struct IRefit::GetClusterAabb<GetLeafAabbFromICustomRefit>;

}}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_GetLeafAabbFromICustomRefit

// @f4 0x141845180
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs16 {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkcdSimdTreeUtils_Build_IRefit_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs16(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkcdSimdTreeUtils_Build_IRefit_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs16

// @f4 0x1418451b0
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromAabbs

// @f4 0x1418451e0
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromICustomRefit {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromICustomRefit(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromICustomRefit

// @f4 0x141845210
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromSpheres {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromSpheres(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_GetLeafAabbFromSpheres

// @f4 0x141845240
namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor

// @f4 0x141845280
namespace ns_hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor {
struct IRefit;

struct IRefit
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_BGSAIWorldLocation(IRefit*, unsigned char);

void* hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor(IRefit* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor

// @f4 0x1418452b0
namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor

// @f4 0x1418452f0
namespace ns_hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor

// @f4 0x141845330  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_bool_clearAndDeallocate {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141845330 (void hkArrayBase<bool>::_clearAndDeallocate(class hkMemoryAllocator &))


template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<bool>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_bool_clearAndDeallocate

// @f4 0x141845390  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandBy {




template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845390
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicSimdTree {
struct Location
{
    uint32_t unk00;
};
}

template hkcdDynamicSimdTree::Location* hkArrayBase<hkcdDynamicSimdTree::Location>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandBy

// @f4 0x141845400  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdSimdTree_Node_expandBy {




template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845400
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree {
struct Node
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
};
}

template hkcdSimdTree::Node* hkArrayBase<hkcdSimdTree::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_expandBy

// @f4 0x141845470  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandOne {
struct LocalIntArray;

struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,LocalIntArray*,uint32_t);

int32_t* hkArrayBase_hkcdDynamicSimdTree_Location_expandOne(IntArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalIntArray*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandOne

// @f4 0x1418454c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkcdDynamicSimdTree_Location_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_reserve

// @f4 0x141845510  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_bool_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845510
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_bool_reserve

// @f4 0x141845560  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845560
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
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_setSize

// @f4 0x1418455c0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_bool_setSize_hkcdSimdTree {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1418455c0
template <>
void hkArrayBase<bool>::_setSize(hkMemoryAllocator& alloc, int n, bool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(bool)));
    }
    hkArrayUtil::destruct<bool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<bool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_bool_setSize_hkcdSimdTree

// @f4 0x141845650  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1537
namespace ns_hkcdDynamicSimdTree_allocateNodeAndSetParent {
struct hkcdSimdTree
{
	struct Node
	{
		float m_bounds[24];
		unsigned int m_data[4];
	};

	struct NodeArray
	{
		Node* m_data;
		int m_size;
		int m_capacityAndFlags;

		Node& operator[](int i) { return m_data[i]; }
	};

	void* m_pad00;
	NodeArray m_nodes;
};

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
	struct Location
	{
		unsigned int m_node : 30;
		unsigned int m_child : 2;

		bool isValid() const { return m_node != 0; }
	};

	struct ThreadContext
	{
		int* m_data;
		int m_size;
		int m_capacityAndFlags;

		bool isEmpty() const { return m_size == 0; }
		int& operator[](int i) { return m_data[i]; }
		void popBack() { m_size--; }
	};

	unsigned char m_pad18[0x238 - 0x18];
	Location* m_nodesParents;

	int allocateNode(bool threadSafe);
	int allocateNodeAndSetParent(Location parent, ThreadContext* threadContext);
};

// src: PC_PDB_2019 0x141845650
int hkcdDynamicSimdTree::allocateNodeAndSetParent(Location parent, ThreadContext* threadContext)
{
	int index;
	if (threadContext && !threadContext->isEmpty())
	{
		index = (*threadContext)[threadContext->m_size - 1];
		threadContext->popBack();
	}
	else
	{
		index = allocateNode(threadContext != 0);
	}
	m_nodesParents[index] = parent;
	if (parent.isValid())
	{
		m_nodes[parent.m_node].m_data[parent.m_child] = index * 2;
	}
	return index;
}
}   // namespace ns_hkcdDynamicSimdTree_allocateNodeAndSetParent

// @f4 0x141846990  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141846e50  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct Location { char bytes[4]; };
struct hkArrayStub {
    Location *data; int size; int capacityAndFlags;
    Location *hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy(int n);
};
Location *hkArrayStub::hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    Location *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy

// @f4 0x141846ec0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree {
struct Node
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
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141846ec0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdSimdTree::Node* hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandBy

// @f4 0x141846f30  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne {
struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

int32_t* hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne(IntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne

// @f4 0x141846f80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1520


// src: PC_PDB_2019 (hkcdSimdTree, reduced)
struct hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::Node: four child boxes, transposed)
    struct Node
    {
        __m128 m_lx;        // 00
        __m128 m_hx;        // 10
        __m128 m_ly;        // 20
        __m128 m_hy;        // 30
        __m128 m_lz;        // 40
        __m128 m_hz;        // 50
        int m_data[4];      // 60
    };

    void* m_unk00;          // 00
    Node* m_nodes;          // 08 (hkArray<Node> data)
    int m_nodesSize;        // 10
    int m_nodesCapacity;    // 14
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, reduced)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdDynamicSimdTree::Location)
    struct Location
    {
        unsigned int m_parent : 30;
        unsigned int m_slot : 2;
    };

    int findInsertionPoint(const hkAabb& aabb, int nodeIndex) const;

    char unk18[0x238 - 0x18];
    Location* m_nodesParents;   // 238 (hkArray<Location> data)
};

// src: PC_PDB_2019 0x141846f80
int hkcdDynamicSimdTree::findInsertionPoint(const hkAabb& aabb, int nodeIndex) const
{
    __m128 aabbT[6];
    aabbT[0] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x00);
    aabbT[1] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x55);
    aabbT[2] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0xaa);
    aabbT[3] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x00);
    aabbT[4] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x55);
    aabbT[5] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0xaa);

    Location location = m_nodesParents[nodeIndex];
    while (location.m_parent) {
        const Node& parentNode = m_nodes[location.m_parent];
        __m128 cx = _mm_and_ps(_mm_cmple_ps(parentNode.m_lx, aabbT[0]), _mm_cmple_ps(aabbT[3], parentNode.m_hx));
        __m128 cy = _mm_and_ps(_mm_cmple_ps(parentNode.m_ly, aabbT[1]), _mm_cmple_ps(aabbT[4], parentNode.m_hy));
        __m128 cz = _mm_and_ps(_mm_cmple_ps(parentNode.m_lz, aabbT[2]), _mm_cmple_ps(aabbT[5], parentNode.m_hz));
        __m128 cxy = _mm_and_ps(cx, cy);
        __m128 cxyz = _mm_and_ps(cxy, cz);
        if (_mm_movemask_ps(cxyz) & (1 << location.m_slot))
            break;
        nodeIndex = location.m_parent;
        location = m_nodesParents[nodeIndex];
    }
    return nodeIndex;
}

// @f4 0x141847320  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:406
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromAabbs16 {

namespace hkcdSimdTree
{
    struct Node;
}

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromAabbs16
{
    __m128 m_data[7];
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        GetClusterAabb(const GetLeafAabb& getLeaf, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeaf), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterMask((1 << log2ClusterSize) - 1) {}

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        int m_log2ClusterSize;
        int m_clusterMask;
    };

    virtual void Slot0();
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const = 0;

protected:
    template<class Getter>
    static void _refitBranch(const Getter& getter, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes);
};

template<class GetLeafAabb>
class RefitT : public IRefit
{
public:
    // src: PC_PDB_2019 0x141847320
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const;

    GetLeafAabb m_getLeafAabb;
};

template<class GetLeafAabb>
void RefitT<GetLeafAabb>::refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const
{
    if (log2ClusterSize)
    {
        GetClusterAabb<GetLeafAabb> getter(m_getLeafAabb, points, log2ClusterSize);
        _refitBranch(getter, nodes, firstNode, numNodes);
    }
    else
    {
        _refitBranch(m_getLeafAabb, nodes, firstNode, numNodes);
    }
}

template class RefitT<GetLeafAabbFromAabbs16>;

}}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromAabbs16

// @f4 0x1418473d0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:406
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromAabbs {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromAabbs(Owner* owner, void* points, uint32_t log2ClusterSize, void* nodes, uint32_t firstNode, uint32_t numNodes)
{
    if (log2ClusterSize != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = points;
        range.unk10 = log2ClusterSize;
        range.unk14 = (1u << log2ClusterSize) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromAabbs(&range, nodes, firstNode, numNodes);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromAabbs(&owner->unk08, nodes, firstNode, numNodes);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromAabbs

// @f4 0x141847430  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:406
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromICustomRefit {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromICustomRefit(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromICustomRefit(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromICustomRefit(Owner* owner, void* points, uint32_t log2ClusterSize, void* nodes, uint32_t firstNode, uint32_t numNodes)
{
    if (log2ClusterSize != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = points;
        range.unk10 = log2ClusterSize;
        range.unk14 = (1u << log2ClusterSize) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromICustomRefit(&range, nodes, firstNode, numNodes);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromICustomRefit(&owner->unk08, nodes, firstNode, numNodes);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromICustomRefit

// @f4 0x141847490  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:406
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromSpheres {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromSpheres(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromSpheres(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromSpheres(Owner* owner, void* points, uint32_t log2ClusterSize, void* nodes, uint32_t firstNode, uint32_t numNodes)
{
    if (log2ClusterSize != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = points;
        range.unk10 = log2ClusterSize;
        range.unk14 = (1u << log2ClusterSize) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromSpheres(&range, nodes, firstNode, numNodes);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromSpheres(&owner->unk08, nodes, firstNode, numNodes);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_GetLeafAabbFromSpheres

// @f4 0x14184a960  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve

// @f4 0x14184a9c0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve {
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

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve(LocalHashTable* table, LocalHashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, size, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve

// @f4 0x14184aa20  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:261
void hkcdSimdTreeUtils_Build_EmptyRunnable_run()
{
}

// @f4 0x14184b140  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14184b140
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_setSize

// @f4 0x14184b1a0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_hkcdSimdTree {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14184b1a0
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<bool, hkContainerHeapAllocator>::setSize(int n, bool const& fill);
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_hkcdSimdTree

// @f4 0x14184b230  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:448
namespace ns_hkcdSimdTreeUtils_Build_splitRange {
struct hkcdSimdTree {
    struct IParallelBuild;

    struct BuildContext {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;
        int m_numLevelToUnfold;
        int m_log2ClusterSize;
        int m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    };
};

namespace hkcdSimdTreeUtils {
struct Build {
    struct Range {
        int m_origin;
        int m_size;
        int m_root;
    };

    static void splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                           int minItems, Range* __restrict lRange, Range* __restrict rRange);
};

// src: PC_PDB_2019 0x14184b230
void Build::splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                       int minItems, Range* __restrict lRange, Range* __restrict rRange)
{
    const int size = range.m_size;
    const int origin = range.m_origin;
    hkVector4f* set0 = context.m_points.begin() + origin;
    const hkVector4f* const setBase = set0;
    hkVector4f* set1 = set0 + size - 1;

    for (; set0 <= set1; ++set0) {
        if (!(*set0->getComponentAddress(axis) < axisValue)) {
            break;
        }
    }
    for (; set1 > set0; --set1) {
        if (*set1->getComponentAddress(axis) < axisValue) {
            break;
        }
    }
    while (set0 < set1) {
        hkVector4f* const __restrict left = set0;
        hkVector4f* const __restrict right = set1;
        const hkVector4f point = *left;
        *left = *right;
        *right = point;
        do {
            ++set0;
        } while (set0 < set1 && *set0->getComponentAddress(axis) < axisValue);
        do {
            --set1;
        } while (set1 > set0 && !(*set1->getComponentAddress(axis) < axisValue));
    }

    const int leftSize = static_cast<int>(set0 - setBase);
    lRange->m_origin = origin;
    lRange->m_size = leftSize;
    rRange->m_origin = origin + leftSize;
    rRange->m_size = size - leftSize;
    if (lRange->m_size < minItems || rRange->m_size < minItems) {
        lRange->m_size = size >> 1;
        rRange->m_origin = origin + lRange->m_size;
        rRange->m_size = size - lRange->m_size;
    }
}
} // namespace hkcdSimdTreeUtils
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRange

// @f4 0x14184b420  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:551
namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFour {
// Havok hkcdSimdTree build: split a point range into (up to) four sub ranges.

namespace hkcdSimdTree
{
    struct IParallelBuild;

    struct BuildContext
    {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;     // 0x08
        int m_numLevelToUnfold;         // 0x10
        int m_log2ClusterSize;          // 0x14
        int m_singlePassThreshold;      // 0x18
        bool m_refitOnly;               // 0x1c
        // 0x20 hkArray<hkVector4f, hkContainerHeapAllocator> m_points (not used here)
    };
}

namespace hkcdSimdTreeUtils
{
    struct Build
    {
        struct Range
        {
            int m_origin;
            int m_size;
            int m_root;
        };

        static int splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass);
        static void splitRangeInFourSinglePass(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges);
        static void splitRangeInTwo(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRangeA, Range* __restrict subRangeB);
    };
}

// src: PC_PDB_2019 0x14184b420
int hkcdSimdTreeUtils::Build::splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass)
{
    int numSubRanges = 2;
    if (singlePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
    {
        splitRangeInFourSinglePass(context, range, subRanges);
        numSubRanges = 4;
    }
    else
    {
        splitRangeInTwo(context, range, subRanges, subRanges + 1);
        while (numSubRanges < 4)
        {
            int maxIndex = 0;
            int maxSize = subRanges[0].m_size;
            for (int i = 1; i < numSubRanges; i++)
            {
                if (subRanges[i].m_size > maxSize)
                {
                    maxSize = subRanges[i].m_size;
                    maxIndex = i;
                }
            }
            if (subRanges[maxIndex].m_size <= minRangeSize)
                break;
            splitRangeInTwo(context, subRanges[maxIndex], subRanges + maxIndex, subRanges + numSubRanges++);
        }
    }

    // Split ranges of two points to fill the remaining slots.
    for (int i = numSubRanges; i < 4; i++)
    {
        int index = -1;
        for (int j = 0; j < i; j++)
        {
            if (subRanges[j].m_size == 2)
            {
                index = j;
                break;
            }
        }
        if (index == -1)
            break;

        subRanges[i] = subRanges[index];
        numSubRanges++;
        subRanges[i].m_origin++;
        subRanges[i].m_size = 1;
        subRanges[index].m_size = 1;
    }

    return numSubRanges;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFour
