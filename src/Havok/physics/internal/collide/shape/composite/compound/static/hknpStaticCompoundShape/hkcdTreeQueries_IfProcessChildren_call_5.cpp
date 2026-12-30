// src: PC_PDB_2019 0x1415479d0
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<AabbOverlapsNearMissAabbWrapper<
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector>>,
// hknpStaticCompoundShapeTree>::call (processChildren forced inline).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "shared/hknpStaticCompoundShapeInternals.h"

class hknpCollisionQueryCollector;

template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: nothing of the query is read here.
    template <int FLAGS, typename COLLECTOR>
    struct AabbOverlaps
    {
        hkUint8 m_pad0[0x10];
    };
};

// Private stand-in: AABB overlap test that also grows the near-miss AABB on the axes that miss.
__forceinline hkBool32 hkAabbOverlapsNearMissStandIn(const hkAabb& query, const hkAabb& aabb, hkAabb& nearMiss)
{
    hkVector4Comparison minOk, maxOk, both;
    hkVector4 nmMin, nmMax;
    auto kTmp5 = query.m_min.lessEqual(aabb.m_max);
        auto kTmp7 = query.m_max;
        maxOk = aabb.m_min.lessEqual(kTmp7);
        auto* pTmp2 = &aabb.m_max;
        nmMin.setMax(nearMiss.m_min, *pTmp2);
    minOk = kTmp5;
    auto& kTmp3 = aabb.m_min;
    nmMax.setMin(nearMiss.m_max, kTmp3);
        nearMiss.m_min.setSelect(minOk, nearMiss.m_min, nmMin);
        auto* pTmp3 = &nearMiss.m_max;
        nearMiss.m_max.setSelect(maxOk, *pTmp3, nmMax);
    hkBool32 result;
        both.setAnd(minOk, maxOk);
 return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    return result;
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};


struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    // AABB-overlap wrapper that also shrinks a 'near miss' AABB around the nodes that do not overlap.
    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        __forceinline hkBool32 processAabb(const hkAabb& aabb) const
        {
            return hkAabbOverlapsNearMissStandIn(m_aabb, aabb, m_nearMissAabb);
        }

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd1(const NODE_CONTEXT& n) const { return hkAabbOverlapsNearMissStandIn(m_aabb, n.m_aabb, m_nearMissAabb); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd2(const NODE_CONTEXT& n) const { return fwd1(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd3(const NODE_CONTEXT& n) const { return fwd2(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd4(const NODE_CONTEXT& n) const { return fwd3(n); }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            hkBool32 hits[2];
            auto& rTmp2 = hits[1];
            hits[0] = fwd1(children[0]);
            rTmp2 = fwd1(children[1]);
            auto& kTmp1 = hits[0];
            return (kTmp1 ? 1 : 0) | (hits[1] ? 2 : 0);
        }

        hkAabb m_aabb;
        mutable hkAabb m_nearMissAabb;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                auto* pTmp4 = &c;
                return q.template processChildren<TREE>(*pTmp4);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Default::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> > NearMissWrapper;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<NearMissWrapper, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    NearMissWrapper& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    auto* pTmp1 = &q;
    return (IfProcessChildrenResult)Default::call(*pTmp1, c);
}
