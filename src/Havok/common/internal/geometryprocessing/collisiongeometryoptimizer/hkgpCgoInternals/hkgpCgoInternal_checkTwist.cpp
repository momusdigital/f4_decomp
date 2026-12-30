#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Layouts: PC_PDB_2019 (hkgpCgoInternal, hkgpIndexedMeshDefinitions, hkGeometry, hkgpCgo::Config).
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc> struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
    template<class T, class Alloc> struct HashTable
    {
        hkArray<hkArray<T,Alloc>,Alloc> m_buckets;
        int m_numItems;
    };
}
namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T,32,hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base { T* m_next; T* m_prev; };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* allocate();
    };
    template<class V, class B> struct Vertex : List<V,B>::Item {};
    template<class T, class B, class P> struct Triangle : List<T,B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}
namespace hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex,VertexBase>
    {
        hkUint64 m_index;
        int m_lidx, m_numRefs;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle,BaseTriangle,Vertex*>
    {
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };

}
struct hkGeometry : hkReferencedObject
{
    struct Triangle { int m_a,m_b,m_c,m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkcdTriangleUtil
{
    unsigned isDegenerate(const hkVector4f&,const hkVector4f&,const hkVector4f&,const hkSimdFloat32&);
}
struct hkgpCgo
{
    struct Tracker;
    struct Config
    {
        enum VertexSemantic : int;
        enum VertexCombinator : int;
        enum SolverAccuracy : int;
        VertexSemantic m_semantic;
        VertexCombinator m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker* m_tracker;
        SolverAccuracy m_solverAccuracy;
        float m_minDistance, m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo
{
    struct ICustomMetric;
    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;
        const hkgpIndexedMeshDefinitions::Triangle* operator->() const { return m_triangle; }
    };
    Config m_config;
    ICustomMetric* m_cstMetric;
    hkGeometry* m_geometry;

    // src: reasoned name (triangle unit normal, inlined twice in checkTwist; no kept copy in the map)
    static inline hkVector4f normal(const hkVector4f* v)
    {
        const hkVector4f origin = v[0];
        hkVector4f a;
        a.setSub(v[1],origin);
        hkVector4f b;
        b.setSub(v[2],origin);
        hkVector4f n;
        n.setCross(a,b);
        n.normalize<3>();
        return n;
    }
    // src: reasoned name (shortest over longest edge length, inlined twice in checkTwist; no kept copy in the map)
    static inline hkSimdFloat32 edgeRatio(const hkVector4f* v)
    {
        hkVector4f a,b,c,sq;
        hkSimdFloat32 aLen, bLen, cLen;
        c.setSub(v[2],v[0]);
        b.setSub(v[1],v[2]);
        a.setSub(v[0],v[1]);
        aLen = a.lengthSquared<3>(); bLen = b.lengthSquared<3>(); cLen = c.lengthSquared<3>();
        sq.set(aLen,bLen,cLen,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkVector4f invLengths;
        invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(sq);
        sq.mul(invLengths);
        const hkSimdFloat32 lo = sq.horizontalMin<3>();
        const hkSimdFloat32 hi = sq.horizontalMax<3>();
        hkSimdFloat32 inv;
        inv.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_ZERO>(hi);
        return lo*inv;
    }
    bool checkTwist(int index0,int index1,const hkVector4f& vertex,const hkArrayBase<HTriangle>& ring) const;
};
static_assert(sizeof(hkgpCgo::Config)==80 && sizeof(hkGeometry)==48,"input");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle)==88 && sizeof(hkgpIndexedMeshDefinitions::Vertex)==32,"mesh");

// src: PC_PDB_2019 0x1419f27a0
bool hkgpCgoInternal::checkTwist(int index0,int index1,const hkVector4f& vertex,const hkArrayBase<HTriangle>& ring) const
{
    const hkSimdFloat32 degeneratedTolerance = hkSimdFloat32::fromFloat(m_config.m_degenerateTolerance);
    hkSimdFloat32 limit;
    limit.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(),hkSimdFloat32::fromFloat(hkMath::cos(m_config.m_maxAngleDrift)));
    for (int i=0; i<ring.getSize(); ++i)
    {
        hkVector4f orgV[3],newV[3];
        int count = 0;
        // Q14: an unsigned vertex counter gives the game's [offset + face] addressing of m_vertices[j] (int gives [face + offset])
        for (unsigned j=0; j<3; ++j)
        {
            const HTriangle& face = ring[i];
            const int id = int(face->m_vertices[j]->m_index);
            orgV[j] = m_geometry->m_vertices[id];
            newV[j] = orgV[j];
            if (id==index0 || id==index1)
            {
                newV[j] = vertex;
                ++count;
            }
        }
        if (count!=1) continue;
        const bool wasDegenerate = hkcdTriangleUtil::isDegenerate(orgV[0],orgV[1],orgV[2],degeneratedTolerance)!=0;
        const bool isDegenerate = hkcdTriangleUtil::isDegenerate(newV[0],newV[1],newV[2],degeneratedTolerance)!=0;
        if (!wasDegenerate)
        {
            if (isDegenerate) return false;
        }
        else if (!isDegenerate) continue;
        const hkVector4f before = normal(orgV);
        const hkVector4f after = normal(newV);
        if (before.dot<3>(after).isLess(limit)) return false;
        const hkSimdFloat32 minRatio = hkSimdFloat32::fromFloat(m_config.m_minEdgeRatio);
        if (minRatio.isGreaterZero())
        {
            const hkSimdFloat32 original = edgeRatio(orgV);
            const hkSimdFloat32 updated = edgeRatio(newV);
            if (updated.isLess(original) && updated.isLess(minRatio)) return false;
        }
    }
    return true;
}

