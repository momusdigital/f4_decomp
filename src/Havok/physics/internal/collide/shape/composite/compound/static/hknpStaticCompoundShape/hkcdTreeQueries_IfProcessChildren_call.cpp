// src: PC_PDB_2019 0x1415472e0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"


// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpStaticCompoundShapeInternals;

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
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const NODE_CONTEXT& c0 = children[0];
            const NODE_CONTEXT& c1 = children[1];
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const int hit0 = hkcdIntersectRayAabb(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
            const int hit1 = hkcdIntersectRayAabb(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
            const int result = hit0 | hit1;
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperFiltered, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
