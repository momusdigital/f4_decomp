// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpStaticCompoundShapeInternals.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hknpCompoundShapeKeyMask.h"

// @f4 0x1415487e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:132
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShapeInternals_1_hkArray {
// hkcdTreeQueries_IfProcessChildren_Default_call_AabbOverlapsNearMissAabbWrapper_hkArray - hknpStaticCompoundShape.obj
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<
//   hkcdTreeQueries<...>::AabbOverlapsNearMissAabbWrapper<
//     hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,
//     hkArray<unsigned int,hkContainerHeapAllocator> > >,
//   hknpStaticCompoundShapeTree>::Default::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hknpCompoundShape;
class hknpStaticCompoundShape;

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
};

template<class T0>
struct hknpCompoundShapeInternals
{
    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };

    template<int V0, class T1> struct AabbOverlaps : public Accessor<V0>
    {
        T1* m_collector;
        unsigned char pad_0020[0x60];
    };
};

namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;
    };

    class DynamicStorage6;
    template<class T0> class Tree;

    template<> class Tree<DynamicStorage6>
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis6* m_node;
        };
    };
}

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<
    1, hkArray<unsigned int, hkContainerHeapAllocator> > AabbOverlapsQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext TreeNodeContext;

// src: aabb/hkaabb.inl:45 hkAabb::overlapsUpdateSmallestNonExtraHitAabb (HK_FORCE_INLINE)
// SSE bodies: hkssevector4.inl:201 (lessEqual), :373 (setMin), :378 (setMax), :249 (setSelect);
//             hkssevector4comparison.inl:39 (setAnd), :190 (allAreSet)
__forceinline hkBool32 overlapsUpdateSmallestNonExtraHitAabb(
    const hkAabb& thisAabb, const hkAabb& other, hkAabb& smallestNonHitAabbInOut)
{
    hkVector4fComparison mincomp = thisAabb.m_min.lessEqual(other.m_max);
    hkVector4fComparison maxcomp = other.m_min.lessEqual(thisAabb.m_max);

    hkVector4f newMax;
    newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
    hkVector4f newMin;
    newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

    hkVector4fComparison both;
    both.setAnd(mincomp, maxcomp);

    smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
    hkVector4f selectedMax = smallestNonHitAabbInOut.m_max;
    selectedMax.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
    smallestNonHitAabbInOut.m_max = selectedMax;

    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;
};

template<template<int, class> class T0, int V1, int V2>
struct hkcdTreeQueries
{
    template<class T1> struct BaseWrapper
    {
        T1& m_query;
    };

    template<class T1> struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<T1>
    {
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;

        // src: treequeries/hkcdtreequeriesinternals.inl:569-570 processNode (HK_FORCE_INLINE)
        // filter leg: BaseWrapper::filterNode (inl:517) -> hknpCompoundShapeInternals<...>::Accessor<1>::filterNode
        // (compound/hknpcompoundshapeinternals.h:520) -> hknpCompoundShapeInternalsKeyMask::getNode (h:260)
        // -> hkcdStaticTree::Filtering<1>::get (statictree/hkcdstatictree.inl:312, L318)
        __forceinline unsigned int processNode(const TreeNodeContext& node)
        {
            const hknpCompoundShapeInternalsKeyMask* mask = this->m_query.m_mask;
            if (mask != 0 && ((mask->m_filter[node.m_index / 32] >> (node.m_index % 32)) & 1) == 0)
            {
                return 0;
            }
            return overlapsUpdateSmallestNonExtraHitAabb(
                this->m_aabb, node.m_aabb, this->m_nearMissAabb);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    AabbOverlapsNearMissAabbWrapper<AabbOverlapsQuery> NearMissWrapper;

// src: PC_PDB_2019 0x1415487e0
// treequeries/hkcdtreequeriesinternals.inl:132 (Default::call<TreeNodeContext>)
int hkcdTreeQueries_IfProcessChildren_Default_call_AabbOverlapsNearMissAabbWrapper_hkArray(NearMissWrapper* q, const TreeNodeContext* children)
{
    unsigned int result = q->processNode(children[0]);
    unsigned int secondResult = q->processNode(children[1]);
    return (result != 0) | ((secondResult == 0) ? 0 : 2);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShapeInternals_1_hkArray
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141548950  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:132
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape {
// twin propagate: copied from matched 0x1415487e0 (byte-identical normalised body), references renamed positionally
// hkcdTreeQueries_IfProcessChildren_Default_call_AabbOverlapsNearMissAabbWrapper - hknpStaticCompoundShape.obj
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<
//   hkcdTreeQueries<...>::AabbOverlapsNearMissAabbWrapper<
//     hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,
//     hkArray<unsigned int,hkContainerHeapAllocator> > >,
//   hknpStaticCompoundShapeTree>::Default::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hknpCompoundShape;
class hknpStaticCompoundShape;

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
};

template<class T0>
struct hknpCompoundShapeInternals
{
    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };

    template<int V0, class T1> struct AabbOverlaps : public Accessor<V0>
    {
        T1* m_collector;
        unsigned char pad_0020[0x60];
    };
};

namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;
    };

    class DynamicStorage6;
    template<class T0> class Tree;

    template<> class Tree<DynamicStorage6>
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis6* m_node;
        };
    };
}

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<
    1, hkArray<unsigned int, hkContainerHeapAllocator> > AabbOverlapsQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext TreeNodeContext;

// src: aabb/hkaabb.inl:45 hkAabb::overlapsUpdateSmallestNonExtraHitAabb (HK_FORCE_INLINE)
// SSE bodies: hkssevector4.inl:201 (lessEqual), :373 (setMin), :378 (setMax), :249 (setSelect);
//             hkssevector4comparison.inl:39 (setAnd), :190 (allAreSet)
__forceinline hkBool32 overlapsUpdateSmallestNonExtraHitAabb(
    const hkAabb& thisAabb, const hkAabb& other, hkAabb& smallestNonHitAabbInOut)
{
    hkVector4fComparison mincomp = thisAabb.m_min.lessEqual(other.m_max);
    hkVector4fComparison maxcomp = other.m_min.lessEqual(thisAabb.m_max);

    hkVector4f newMax;
    newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
    hkVector4f newMin;
    newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

    hkVector4fComparison both;
    both.setAnd(mincomp, maxcomp);

    smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
    hkVector4f selectedMax = smallestNonHitAabbInOut.m_max;
    selectedMax.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
    smallestNonHitAabbInOut.m_max = selectedMax;

    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;
};

template<template<int, class> class T0, int V1, int V2>
struct hkcdTreeQueries
{
    template<class T1> struct BaseWrapper
    {
        T1& m_query;
    };

    template<class T1> struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<T1>
    {
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;

        // src: treequeries/hkcdtreequeriesinternals.inl:569-570 processNode (HK_FORCE_INLINE)
        // filter leg: BaseWrapper::filterNode (inl:517) -> hknpCompoundShapeInternals<...>::Accessor<1>::filterNode
        // (compound/hknpcompoundshapeinternals.h:520) -> hknpCompoundShapeInternalsKeyMask::getNode (h:260)
        // -> hkcdStaticTree::Filtering<1>::get (statictree/hkcdstatictree.inl:312, L318)
        __forceinline unsigned int processNode(const TreeNodeContext& node)
        {
            const hknpCompoundShapeInternalsKeyMask* mask = this->m_query.m_mask;
            if (mask != 0 && ((mask->m_filter[node.m_index / 32] >> (node.m_index % 32)) & 1) == 0)
            {
                return 0;
            }
            return overlapsUpdateSmallestNonExtraHitAabb(
                this->m_aabb, node.m_aabb, this->m_nearMissAabb);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    AabbOverlapsNearMissAabbWrapper<AabbOverlapsQuery> NearMissWrapper;

// src: PC_PDB_2019 0x1415487e0
// treequeries/hkcdtreequeriesinternals.inl:132 (Default::call<TreeNodeContext>)
int hkcdTreeQueries_IfProcessChildren_Default_call_AabbOverlapsNearMissAabbWrapper(NearMissWrapper* q, const TreeNodeContext* children)
{
    unsigned int result = q->processNode(children[0]);
    unsigned int secondResult = q->processNode(children[1]);
    return (result != 0) | ((secondResult == 0) ? 0 : 2);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpStaticCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
