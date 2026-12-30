// Builds on an earlier contributor 394 B plateau and the H208 hkcd recipe (one reused exit fraction, early-out read into a local); the
// instance-filter early return as a single conditional expression (found by the permuter) is what closed it.
// src: PC_PDB_2019 0x141547f60
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<RayCastWrapperExternal<hknpCompoundShapeInternals<
//   hknpStaticCompoundShapeInternals>::RayCast<1>>, hknpStaticCompoundShapeTree>::call<NodeContext>
// (processChildren and Member::call forced inline): both children skipped when the instance filter disables both,
// else the ray-vs-AABB test of the RayCast<0> port (0x14154d3b0).
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "shared/hknpStaticCompoundShapeInternals.h"


// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};


// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x38) are read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x28];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exitFraction;
    exitFraction.setMin(tMax1.horizontalMin<3>(), w.m_query->m_collector->m_earlyOutHitFraction);
    const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
    int result = hit1 ? 2 : 0;
    const hkSimdReal early0 = w.m_query->m_collector->m_earlyOutHitFraction;
    exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
    const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
    result |= (int)hit0;
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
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

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return !hknpIsInstanceEnabledStandIn(*this->m_query, children[0]) && !hknpIsInstanceEnabledStandIn(*this->m_query, children[1]) ? 0 : hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1>> RayCastWrapperFiltered;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperFiltered, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    RayCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
