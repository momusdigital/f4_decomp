// Functions of Umbra/NodeLocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "shared/Vector3.h"

// @f4 0x1428e2450
struct KDTree
{
    struct Node;
};

struct AABB;
struct TreeTraversal;

extern "C" void Umbra_KDTraverseStack_Umbra_NoUserData_init(TreeTraversal*, const KDTree&, const AABB&);
extern "C" bool Umbra_KDTraversal_Umbra_PointTraverse_1_next(__int64, __int64, __int64);

struct NodeLocator
{
    Vector3 position;
    float pad0;
    float traversal;
    uint8_t pad1[0x688 - 0x14];
    uint8_t finding;

    bool findNode(const KDTree& tree, const AABB& bounds,
                      const Vector3& point, KDTree::Node& node);
};

static __forceinline void setup(float* traversal, const KDTree& tree,
                                const AABB& bounds, __m128 x, __m128 y, __m128 z)
{
    _mm_store_ss(traversal - 4, x);
    _mm_store_ss(traversal - 3, y);
    _mm_store_ss(traversal - 2, z);
    Umbra_KDTraverseStack_Umbra_NoUserData_init(reinterpret_cast<TreeTraversal*>(traversal), tree, bounds);
}

bool NodeLocator::findNode(const KDTree& tree, const AABB& bounds,
                              const Vector3& point, KDTree::Node& node)
{
    __m128 x = _mm_load_ss(&point.x);
    __m128 y = _mm_load_ss(&point.y);
    __m128 z = _mm_load_ss(&point.z);
    setup(&traversal, tree, bounds, x, y, z);

    __int64 foundNode = reinterpret_cast<__int64>(&node);
    __int64 locator = reinterpret_cast<__int64>(this);
    finding = 1;
    __int64 slotAddress;
    {
        __int64 traversalSlot;
        slotAddress = reinterpret_cast<__int64>(&traversalSlot);
    }
    return Umbra_KDTraversal_Umbra_PointTraverse_1_next(locator, foundNode, slotAddress);
}

// @f4 0x1429028d0
namespace Umbra
{

struct Vector3
{
    float x;
    float y;
    float z;

    Vector3()
        : x(0.0f)
        , y(0.0f)
        , z(0.0f)
    {
    }
};

struct KDTreeStackEntry
{
    Vector3 min;
    int32_t nodeIndex;
    Vector3 max;
    uint8_t flags;
    uint8_t axis;
    uint16_t mask;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;

    KDTreeStackEntry()
        : min()
        , nodeIndex(-1)
        , max()
    {
    }
};

struct KDTreeSplitPlanes
{
    const void* base;
    int32_t byteOffset;
    int32_t stride;
    int32_t count;

    KDTreeSplitPlanes()
        : base(nullptr)
        , byteOffset(0)
        , stride(0)
        , count(0)
    {
    }
};

struct KDTreeData
{
    int32_t nodeCount;
    const void* nodes;
    const void* extra;
    KDTreeSplitPlanes splitPlanes;

    KDTreeData()
        : nodeCount(0)
        , nodes(nullptr)
        , splitPlanes()
    {
    }
};

struct KDTreeTraversal
{
    KDTreeData data;
    int32_t stackTop;
    KDTreeStackEntry stack[40];
};

struct KDTreePointLocator
{
    Vector3 point;
    KDTreeTraversal traversal;
    bool checkBounds;

    KDTreePointLocator();
};

// src: reasoned (Umbra KDTree point-locator constructor called by 0x142903fa0 before 0x1428e2450; initializes point, TreeTraversal data, and 40-entry node stack)
KDTreePointLocator::KDTreePointLocator()
{
}

} // namespace Umbra
