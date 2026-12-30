#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpConvexHullInternals
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkFourTransposedPointsf;

namespace hkAlgorithm {
template <class T> class less {};
template <class T> __forceinline void swap(T &x, T &y) {
    T t(x);
    x = y;
    y = t;
}
template <class T, class Compare> void quickSortRecursive(T *, int, int, Compare);
template <class T, class Compare> __forceinline void quickSort(T *pArr, int iSize, Compare cmpLess) {
    if (iSize > 1) {
        int low = 0;
        int high = iSize - 1;
        quickSortRecursive(pArr, low, high, cmpLess);
    }
}
template <class T> __forceinline void quickSort(T *pArr, int iSize) {
    quickSort(pArr, iSize, less<T>());
}
}

struct hkGeometryProcessing {
    template <class T, const int N, class ALLOCATOR = hkContainerHeapAllocator> struct PoolAllocator {
        struct Pool;
        struct Item {
            __declspec(align(16)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void *m_pool;
        };
        struct Pool {
            Item m_items[N];
            Item *m_free;
            Pool *m_links[2];
            int m_used;
        };
        __forceinline T *allocate() {
            return new (allocateItem()) T();
        }

    private:
        __forceinline Item *allocateItem() {
            Pool *pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool) {
                Item *item = pool->m_free;
                pool->m_free = *reinterpret_cast<Item **>(item);
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            } else {
                return 0;
            }
        }
        Pool *allocateNewPool();
        Pool *m_firstPool;
    };

    static __forceinline void crossOffset(hkVector4fParameter o, hkVector4fParameter a, hkVector4fParameter b,
                                          hkVector4f &ret) {
        hkVector4f oa;
        oa.setSub(a, o);
        hkVector4f ob;
        ob.setSub(b, o);
        ret.setCross(oa, ob);
    }
};

struct hkgpAbstractMeshDefinitions {
    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List {
        struct Item : public BASE {
            static __forceinline void *operator new(hk_size_t, void *p) { return p; }
            static __forceinline void operator delete(void *, void *) {}
            __forceinline T *next() const { return m_next; }
            __forceinline T *&next() { return m_next; }
            __forceinline T *prev() const { return m_prev; }
            __forceinline T *&prev() { return m_prev; }
        public:
            Item() : BASE() {}
            Item &operator=(const Item &) { return *this; }
        protected:
            Item(const Item &other) : BASE(other) {}
        private:
            T *m_next;
            T *m_prev;
        };
        __forceinline T *allocate() {
            T *item = m_allocator.allocate();
            if (item) {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used)
                    m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
    private:
        ALLOCATOR m_allocator;
        T *m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE> struct Vertex : public List<VERTEX, BASE>::Item {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    struct Vertex {};
    struct Triangle {};
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Edge;
    struct Triangle;
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex> {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
        Vertex() : m_scratch(0), m_index(-1) {}
    };
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;

    void reset(bool keepPlane);
    void rebuildDomainParameters(const hkVector4f *points, int numPoints);
    void computeProjectionPlane(const hkVector4f *points, int numPoints, hkVector4f &planeOut);
    bool flushPending();
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    template <class Transform> void buildIndices();
    template <class Transform> hkResult buildMassProperties();

    // Moves the dominant axis of the projection plane to the third coordinate (and back).
    __forceinline void swapProjectionAxis() {
        switch (m_projectionPlane.getIndexOfMaxAbsComponent<3>()) {
        case 0:
            for (int i = 0, n = m_pendings.getSize(); i < n; ++i) {
                Vertex &v = m_pendings[i];
                hkAlgorithm::swap(v.m_x[0], v.m_x[2]);
            }
            break;
        case 1:
            for (int i = 0, n = m_pendings.getSize(); i < n; ++i) {
                Vertex &v = m_pendings[i];
                hkAlgorithm::swap(v.m_x[1], v.m_x[2]);
            }
            break;
        }
    }

    // Q14: split transform/quantize helpers (modeled on Havok 2014.1 hkgpTriangulator.inl:805-827) and in-place sub before v.m_source copy settle the quantization register order and symbol keys.
    __forceinline void quantize(hkVector4fParameter local, int x[3]) const {
        hkVector4f upper;
        upper.setAll(8191.0f);
        hkVector4f lower;
        lower.setAll(-8192.0f);
        hkVector4f clipped;
        clipped.setClamped(local, lower, upper);
        hkVector4f below, above, rounded;
        below.setSub(clipped, hkVector4f::getConstant(HK_QUADREAL_INV_2));
        above.setAdd(clipped, hkVector4f::getConstant(HK_QUADREAL_INV_2));
        rounded.setSelect(clipped.lessZero(), below, above);
        hkIntVector xi;
        xi.setConvertF32toS32(rounded);
        xi.store<3>(x);
    }
    __forceinline void transform(hkVector4fParameter point, Vertex &v) const {
        hkVector4f local = point;
        local.sub(m_origin);
        v.m_source = point;
        local.mul(m_scale);
        quantize(local, v.m_x);
    }
    static __forceinline int orientation(const Vertex &o, const Vertex &a, const Vertex &b) {
        return (a.m_x[0] - o.m_x[0]) * (b.m_x[1] - o.m_x[1]) - (a.m_x[1] - o.m_x[1]) * (b.m_x[0] - o.m_x[0]);
    }
};

// The game calls its out-of-line copy of the array swap.
template <> void hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::swap(hkArray &a);

// src: PC_PDB_2019 0x14197f610
int hkgpConvexHullImpl::build(const hkVector4f *points, int numPoints, bool forcePlanar,
                              const hkgpConvexHullImpl *domain) {
    if (numPoints && (hkUlong(points) & 0xf)) {
        hkArray<hkVector4f> newPoints;
        newPoints.setSize(numPoints);
        for (int i = 0; i < numPoints; ++i)
            newPoints[i].load<4, HK_IO_NATIVE_ALIGNED>(&points[i](0));
        return build(newPoints.begin(), numPoints, forcePlanar, domain);
    }
    reset(forcePlanar);
    if (numPoints > 0) {
        if (domain) {
            m_origin = domain->m_origin;
            m_scale = domain->m_scale;
            m_scaleInv = domain->m_scaleInv;
        // Q14: explicit hkBool::operator== (== true) here and on m_alwaysComputeProjectionPlane aligns the compiler symbol-key count.
        } else if (m_config.m_internalInputs == true) {
            m_origin.setZero();
            m_scale = hkVector4f::getConstant(HK_QUADREAL_1);
            m_scale.zeroComponent<3>();
            m_scaleInv = hkVector4f::getConstant(HK_QUADREAL_1);
            m_scaleInv.zeroComponent<3>();
        } else {
            rebuildDomainParameters(points, numPoints);
        }

        bool hasPlane = false;
        m_dimensions = hkMath::min2(numPoints - 1, 3);
        m_projectionAxis.setZero();
        if (forcePlanar) {
            m_dimensions = 2;
            hasPlane = true;
        } else {
            m_projectionPlane.setZero();
            if (numPoints > 1) {
                // Q14: reference local to m_projectionAxis adds one HshBuildTable entry before &m_pendings, settling the +0x41e base/index tie.
                hkVector4f &axis = m_projectionAxis;
                axis.setSub(points[1], points[0]);
            }
            if (numPoints > 2) {
                m_projectionPlane = hkVector4f::getConstant(HK_QUADREAL_1000);
                m_projectionPlane.setW(-points[0].getComponent<0>());
                if (m_config.m_alwaysComputeProjectionPlane == true) {
                    computeProjectionPlane(points, numPoints, m_projectionPlane);
                    hasPlane = true;
                }
            }
        }

        m_pendings.clear();
        m_pendings.setSize(numPoints);
        for (int i = 0; i < numPoints; ++i) {
            Vertex v;
            transform(points[i], v);
            m_pendings[i] = v;
            if (m_config.m_setSourceIndices)
                m_pendings[i].m_source.setInt24W(i);
        }
        if (!forcePlanar && m_config.m_sortInputs)
            hkAlgorithm::quickSort(m_pendings.begin(), m_pendings.getSize());

        bool retry;
        do {
            retry = false;
            switch (m_dimensions) {
            case 0: {
                Vertex *vertex = m_mesh.m_vertices.allocate();
                *vertex = m_pendings[0];
                vertex->m_refs = 0;
                break;
            }
            case 1: {
                int minIndex = 0;
                int maxIndex = 0;
                for (int i = 1; i < numPoints; ++i) {
                    const hkSimdFloat32 d = m_pendings[i].m_source.dot<3>(m_projectionAxis);
                    if (d < m_pendings[minIndex].m_source.dot<3>(m_projectionAxis))
                        minIndex = i;
                    if (d > m_pendings[maxIndex].m_source.dot<3>(m_projectionAxis))
                        maxIndex = i;
                }
                Vertex va = m_pendings[minIndex];
                Vertex vb = m_pendings[maxIndex];
                if (va.m_x[0] == vb.m_x[0] && va.m_x[1] == vb.m_x[1]) {
                    m_dimensions = 0;
                    retry = true;
                } else {
                    Vertex *a = m_mesh.m_vertices.allocate();
                    Vertex *b = m_mesh.m_vertices.allocate();
                    *a = va;
                    a->m_refs = 0;
                    *b = vb;
                    b->m_refs = 0;
                }
                break;
            }
            case 2: {
                if (!hasPlane) {
                    computeProjectionPlane(points, numPoints, m_projectionPlane);
                    hasPlane = true;
                }
                hkArray<Vertex> chain;
                int k = 0;
                swapProjectionAxis();
                hkAlgorithm::quickSort(m_pendings.begin(), m_pendings.getSize());
                chain.setSize(numPoints * 2);
                for (int i = 0; i < numPoints; ++i) {
                    while (k >= 2 && orientation(chain[k - 2], chain[k - 1], m_pendings[i]) <= 0)
                        --k;
                    chain[k++] = m_pendings[i];
                }
                for (int i = numPoints - 2, t = k + 1; i >= 0; --i) {
                    while (k >= t && orientation(chain[k - 2], chain[k - 1], m_pendings[i]) <= 0)
                        --k;
                    chain[k++] = m_pendings[i];
                }
                if (k > 3) {
                    m_pendings.swap(chain);
                    m_pendings.setSize(k - 1);
                    swapProjectionAxis();
                    hkSimdFloat32 invCount = hkSimdFloat32::fromInt32(m_pendings.getSize()).reciprocal();
                    hkVector4f center;
                    center.setZero();
                    for (int i = 0; i < m_pendings.getSize(); ++i)
                        center.add(m_pendings[i].m_source);
                    center.mul(invCount);
                    hkVector4f normal;
                    normal.setZero();
                    for (int i = m_pendings.getSize() - 1, j = 0; j < m_pendings.getSize(); i = j++) {
                        hkVector4f c;
                        hkGeometryProcessing::crossOffset(center, m_pendings[i].m_source, m_pendings[j].m_source, c);
                        if (c.lengthSquared<3>() > normal.lengthSquared<3>())
                            normal = c;
                    }
                    if (normal.dot<3>(m_projectionPlane).isSignBitSet()) {
                        chain = m_pendings;
                        for (int i = 0; i < chain.getSize(); ++i)
                            m_pendings[i] = chain[chain.getSize() - i - 1];
                    }
                    for (int i = 0; i < m_pendings.getSize(); ++i) {
                        Vertex *vertex = m_mesh.m_vertices.allocate();
                        *vertex = m_pendings[i];
                        vertex->m_refs = 0;
                    }
                    m_pendings.clear();
                } else {
                    swapProjectionAxis();
                    m_dimensions = 1;
                    retry = true;
                }
                break;
            }
            case 3:
                if (!flushPending()) {
                    if (m_config.m_allowLowerDimensions) {
                        m_dimensions = 2;
                        retry = true;
                    } else {
                        m_dimensions = -1;
                    }
                }
                break;
            }
        } while (retry);
    }
    if (m_dimensions != -1) {
        if (m_config.m_buildIndices)
            buildIndices<PositionAsTransform>();
        if (m_config.m_buildMassProperties)
            buildMassProperties<PositionAsTransform>();
    }
    return m_dimensions;
}
