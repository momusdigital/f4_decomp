#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

// src: reasoned from the compound shape key mask and its instance bit field
struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();
    const hknpStaticCompoundShape* m_shape;
    hkArray<const void*, hkContainerHeapAllocator> m_childMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_enabledInstances;

    bool isInstanceEnabled(int instanceIndex) const
    {
        return ((m_enabledInstances[instanceIndex / 32] >> (instanceIndex % 32)) & 1u) != 0;
    }
};

// src: PC_PDB_2019 0x141547610
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int QueryMode, class Collector>
    struct AabbOverlaps
    {
        const Collector* m_collector;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;
    };
};

// src: PC_PDB_2019 0x141547610
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_nodeIndex;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x141547610
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NEITHER = 0,
        PROCESS_FIRST = 1,
        PROCESS_SECOND = 2
    };

    template <class Query>
    struct AabbOverlapsNearMissAabbWrapper
    {
        const Query* m_query;
        hkAabb m_queryAabb;
        hkAabb m_smallestNonHitAabb;

        template <class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& child)
        {
            const hknpStaticCompoundShapeKeyMask* mask = m_query->m_shapeKeyMask;
            if (mask && !mask->isInstanceEnabled(child.m_nodeIndex))
                return false;

            return m_queryAabb.overlapsUpdateSmallestNonExtraHitAabb(child.m_aabb, m_smallestNonHitAabb);
        }
    };

    template <class Query, class Tree>
    struct IfProcessChildren
    {
        template <class NodeContext>
        static IfProcessChildrenResult call(Query& q, const NodeContext* c);

        struct Default
        {
            template <class NodeContext>
            static __forceinline int call(Query& q, const NodeContext* c)
            {
                const hkBool32 first = q.processNode(c[0]);
                const hkBool32 second = q.processNode(c[1]);
                return (first ? PROCESS_FIRST : PROCESS_NEITHER) | (second ? PROCESS_SECOND : PROCESS_NEITHER);
            }
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<
    1, hkArray<unsigned int, hkContainerHeapAllocator> > CompoundOverlapQuery;
typedef CompoundTreeQueries::AabbOverlapsNearMissAabbWrapper<CompoundOverlapQuery> CompoundNearMissQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x141547610
template <>
template <>
template <>
CompoundTreeQueries::IfProcessChildrenResult
CompoundTreeQueries::IfProcessChildren<CompoundNearMissQuery, hknpStaticCompoundShapeTree>::call(
    CompoundNearMissQuery& q, const CompoundNodeContext* c)
{
    return static_cast<IfProcessChildrenResult>(Default::call(q, c));
}
