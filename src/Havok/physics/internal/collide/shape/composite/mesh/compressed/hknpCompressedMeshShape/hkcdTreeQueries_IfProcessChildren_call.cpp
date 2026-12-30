// src: PC_PDB_2019 0x141592920
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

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

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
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
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const hkBool32 hit0 = hkcdIntersectRayAabb(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
            const hkBool32 hit1 = hkcdIntersectRayAabb(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
            const int result = hit0 | (hit1 ? 2 : 0);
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hkcdStaticMeshTreeBase::Section>::call<hkcdStaticMeshTreeBase::Section::NodeContext>(
    AabbCastWrapperUnscaled& q, const hkcdStaticMeshTreeBase::Section::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
