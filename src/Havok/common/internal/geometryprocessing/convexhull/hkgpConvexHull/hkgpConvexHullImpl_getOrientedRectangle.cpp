#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Partial types for the hull and its intrusive mesh.
extern const char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

template<class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    template<class Item> struct List
    {
        void* m_allocator;
        Item* m_used;
        int m_numUsed;
        unsigned m_uid;
    };
    List<V> m_vertices;
    List<T> m_triangles;

    struct EdgeIterator
    {
        E m_edge;
        void next();
        operator const void*() const { return m_edge.m_triangle ? this : 0; }
        const E* operator->() const { return &m_edge; }
        // src: Havok 2014.1.0 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:191
        __forceinline EdgeIterator& operator++() { if (m_edge.isValid()) next(); return *this; }
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
        // Lexicographic order on the integer coordinates (hkgpConvexHullInternals.h; equal counts as ordered, per the listing).
        static __forceinline bool isOrdered(const Vertex* a, const Vertex* b)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (a->m_x[i] < b->m_x[i]) return true;
                if (a->m_x[i] > b->m_x[i]) return false;
            }
            return true;
        }
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        // src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:106-109
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    // src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid),
    //      :66-177 (Edge ctors, next, link, index, start/end, isValid, isMaster, isNaked); layout PC_PDB_2019.
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline int index() const { return (int)m_index; }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex*& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isMaster() const { return Vertex::isOrdered(start(), end()) || isNaked(); }
        __forceinline bool isNaked() const { return !link().isValid(); }
        // src: PC_PDB_2019 0x14182adb0, linked triangle from the packed edge UID
        Triangle* opposite() const
        {
            return reinterpret_cast<Triangle*>(m_triangle->m_links[static_cast<int>(m_index)] & ~hkUlong(3));
        }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;
    hkSimdFloat32 getSpan(const hkVector4f&, hkSimdFloat32&, hkSimdFloat32&) const;
    hkSimdFloat32 getOrientedRectangle(const hkVector4f& projectionPlane, hkVector4f& halfExtents,
                                       hkTransformf& worldTransform) const;

    hkUint8 m_config[16];
    class hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkUint8 m_unused78[360];
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
static_assert(sizeof(hkgpConvexHullImpl::Mesh) == 64 && sizeof(hkgpConvexHullImpl::Mesh::EdgeIterator) == 16, "Mesh");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 104 && sizeof(hkgpConvexHullImpl::Vertex) == 64, "Geometry");
static_assert(sizeof(hkgpConvexHullImpl) == 496, "Hull");

// src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.inl:99-113
// @f4-second-body 0x14182c3f0
template<class E, class V, class T, class A>
void hkgpAbstractMesh<E, V, T, A>::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = E(m_edge.triangle()->m_next, 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}

// src: PC_PDB_2019 0x14182adb0
hkSimdFloat32 hkgpConvexHullImpl::getOrientedRectangle(const hkVector4f& projectionPlane,
                                                      hkVector4f& halfExtents,
                                                      hkTransformf& worldTransform) const
{
    if (!m_hasIndexing)
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "No index available (" << m_uid << str_hkgpConvexHull_buildIndices_need_to_be_c;
        if (hkError::messageError(0x79f9d886, buffer, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358)) __debugbreak();
    }

    const hkVector4f& proj = projectionPlane;
    const hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkVector4f axes[2];
    axes[0].setZero();
    axes[1].setZero();
    hkSimdFloat32 centers[2];
    centers[0] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    centers[1] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 widths[2];
    widths[0] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    widths[1] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 area = maxValue;
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    if (m_dimensions == 3)
    {
        // src: Havok 2014.1.0 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:187,258
        // src: PC_PDB_2019 0x14182adb0
        // Q14: Spell out the first edge and iterator setup in the order shown by the inlined constructor.
        Mesh::EdgeIterator edge;
        Edge start(m_mesh.m_triangles.m_used, 0);
        edge.m_edge = start;
        if (edge.m_edge.isValid())
        {
            if (!Vertex::isOrdered(edge->start(), edge->end()) && edge.m_edge.opposite()) edge.next();
        }
        for (; edge; ++edge)
        {
            if (edge->triangle()->m_plane.m_index == edge->opposite()->m_plane.m_index) continue;
            const hkVector4f& a = m_planes[edge->triangle()->m_plane.m_index];
            const hkVector4f& b = m_planes[edge->opposite()->m_plane.m_index];
            if ((proj.dot<3>(a) * proj.dot<3>(b)).isGreaterZero()) continue;

            hkVector4f edgePlane, edgeAxis;
            edgePlane.setCross(a, b);
            edgePlane.setCross(proj, edgePlane);
            if (!edgePlane.normalizeIfNotZero<3>()) continue;
            edgeAxis.setCross(edgePlane, proj);
            if (!edgeAxis.normalizeIfNotZero<3>()) continue;
            hkSimdFloat32 wBounds[2], hBounds[2];
            const hkSimdFloat32 w = getSpan(edgePlane, wBounds[0], wBounds[1]);
            const hkSimdFloat32 h = getSpan(edgeAxis, hBounds[0], hBounds[1]);
            const hkSimdFloat32 candidate = w * h;
            const hkVector4fComparison better = candidate.less(area);
            area.setSelect(better, candidate, area);
            axes[0].setSelect(better, edgePlane, axes[0]);
            axes[1].setSelect(better, edgeAxis, axes[1]);
            widths[0].setSelect(better, w, widths[0]);
            widths[1].setSelect(better, h, widths[1]);
            centers[0].setSelect(better, (wBounds[0] + wBounds[1]) * half, centers[0]);
            centers[1].setSelect(better, (hBounds[0] + hBounds[1]) * half, centers[1]);
        }
    }
    else if (m_dimensions == 2)
    {
        for (int i = 0; i < m_planes.getSize(); ++i)
        {
            hkVector4f edgePlane = m_planes[i], edgeAxis;
            edgeAxis.setCross(proj, edgePlane);
            if (!edgeAxis.normalizeIfNotZero<3>()) continue;
            hkSimdFloat32 wBounds[2], hBounds[2];
            const hkSimdFloat32 w = getSpan(edgePlane, wBounds[0], wBounds[1]);
            const hkSimdFloat32 h = getSpan(edgeAxis, hBounds[0], hBounds[1]);
            const hkVector4fComparison better = (w * h).less(area);
            area.setSelect(better, w * h, area);
            axes[0].setSelect(better, edgePlane, axes[0]);
            axes[1].setSelect(better, edgeAxis, axes[1]);
            widths[0].setSelect(better, w, widths[0]);
            widths[1].setSelect(better, h, widths[1]);
            centers[0].setSelect(better, (wBounds[0] + wBounds[1]) * half, centers[0]);
            centers[1].setSelect(better, (hBounds[0] + hBounds[1]) * half, centers[1]);
        }
    }
    worldTransform.getTranslation().setMul(axes[0], centers[0]);
    worldTransform.getTranslation().addMul(axes[1], centers[1]);
    worldTransform.getTranslation().subMul(proj, proj.getComponent<3>());
    worldTransform.getRotation().setCols(axes[0], axes[1], proj);
    halfExtents.set(widths[0], widths[1], hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    halfExtents.mul(half);
    return area;
}
