// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141978aa0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:157
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hkgpIndexedMesh_collapseEdge_hkArray {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019 0x141978aa0, 0x141979a20, 0x14197c560, 0x14197d810 (Mathisto edec9b8).
extern "C" unsigned hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;
namespace hkgpIndexedMeshDefinitions { struct Edge; }
extern "C" hkgpIndexedMeshDefinitions::Edge hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc> struct PoolAllocator
    {
        struct __declspec(align(16)) Item
        {
            hkUint8 m_data[sizeof(T)];
            void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        Pool* m_firstPool;
        __forceinline void release(T* item)
        {
            Pool* pool = static_cast<Pool*>(reinterpret_cast<Item*>(item)->m_pool);
            if (--pool->m_used == 0)
            {
                if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1];
                else m_firstPool = pool->m_links[1];
                if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
                Alloc().get(this).blockFree(pool,sizeof(Pool));
            }
        }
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
        __forceinline void remove(T* item)
        {
            T* next = item->m_next;
            T* prev = item->m_prev;
            if (next) next->m_prev = prev;
            if (prev) prev->m_next = next;
            else m_used = next;
            --m_numUsed;
            m_allocator.release(item);
        }
    };
    template<class V, class B> struct Vertex : List<V,B>::Item {};
    template<class T, class B, class P> struct Triangle : List<T,B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}
namespace hkgpTopology
{
    template<class E, class V, class T, class P> struct Edge
    {
        T* m_triangle;
        unsigned m_index;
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

    struct Edge : hkgpTopology::Edge<Edge,Vertex,Triangle,Vertex*>
    {
        Edge() { m_triangle = 0; m_index = 0; }
        Edge(Triangle* t, unsigned i) { m_triangle = t; m_index = i; }

        int index() const { return int(m_index); }
        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[(hkLong(9) >> (index() << 1)) & 3]; }
        bool isOpen() const { return !(m_triangle->m_links[index()] & ~hkUlong(3)); }
        void bind(const Edge& e) const
        {
            m_triangle->m_links[index()] = hkUlong(e.m_triangle) + e.m_index;
            if (e.m_triangle)
                e.m_triangle->m_links[e.index()] = hkUlong(m_triangle) + m_index;
        }
        static const Edge& nullEdge()
        {
            // One-time initialization of the boundary edge sentinel.
            if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1))
            {
                hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
                hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
                hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
            }
            return hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
        }
    };
}

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V,hkgpIndexedMeshDefinitions::VertexBase>::Item Item;
    hkgpAbstractMeshDefinitions::List<V,Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T,Item> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>
{
public:
    struct EdgeMatch { hkgpIndexedMeshDefinitions::Edge m_edge; };
    struct SetInfos { hkArray<int> m_links; };
    hkPointerMap<hkUint64,hkgpIndexedMeshDefinitions::Vertex*> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch,hkContainerHeapAllocator> m_eMap;
    hkArray<hkUint64> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos> m_sets;
    typedef hkgpIndexedMeshDefinitions::Triangle Triangle;
    typedef hkgpIndexedMeshDefinitions::Vertex Vertex;
    typedef hkgpIndexedMeshDefinitions::Edge Edge;
    struct IVertexRemoval
    {
        virtual ~IVertexRemoval() {}
        virtual void removeVertex(Vertex*) = 0;
    };
    struct ITriangleRemoval : IVertexRemoval
    {
        virtual void removeTriangle(Triangle*) = 0;
    };
    struct IEdgeCollapse : ITriangleRemoval
    {
        virtual bool validTriangleSet(const hkArrayBase<Triangle*>&, const Vertex*, const Vertex*) = 0;
        virtual void bind(Edge, Edge) = 0;
    };
    void removeTriangle(Triangle* triangle, ITriangleRemoval* itrf);
    void collapseEdge(const hkArray<Triangle*>& inRing, Edge edge, Edge* edgeOut, IEdgeCollapse* itrf);
};

static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle)==88 && sizeof(hkgpIndexedMeshDefinitions::Vertex)==32,"Mesh elements");
static_assert(sizeof(hkgpIndexedMesh)==144 && sizeof(hkgpIndexedMeshDefinitions::Edge)==16,"Mesh and edge");


namespace hkgpIndexedMeshInternals
{
    using namespace hkgpIndexedMeshDefinitions;
    struct DefaultEdgeCollapseInterface : hkgpIndexedMesh::IEdgeCollapse
    {
        virtual void removeVertex(Vertex*);
        virtual void removeTriangle(Triangle*);
        virtual bool validTriangleSet(const hkArrayBase<Triangle*>&, const Vertex*, const Vertex*);
        virtual void bind(Edge,Edge);
    };
}
static_assert(sizeof(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex,32,hkContainerHeapAllocator>::Pool)==1568,"Vertex pool");

// src: PC_PDB_2019 0x141978aa0
void hkgpIndexedMesh::collapseEdge(const hkArray<Triangle*>& inRing, Edge edge, Edge* edgeOut, IEdgeCollapse* itrf)
{
    hkInplaceArray<Triangle*,128> ring;
    ring.append(inRing);
    hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface defaultInterface;
    IEdgeCollapse* iface = itrf ? itrf : &defaultInterface;
    if (edgeOut) *edgeOut = Edge::nullEdge();

    Vertex* from = edge.start();
    Vertex* to = edge.end();
    if (!iface->validTriangleSet(ring,from,to)) return;

    for (int i = 0; i < ring.getSize(); ++i)
    {
        Triangle* t = ring[i];
        for (int k = 0; k < 3; ++k)
        {
            if (t->m_vertices[k] == from)
            {
                t->m_vertices[k] = to;
                --from->m_numRefs;
                ++to->m_numRefs;
            }
        }
    }
    iface->removeVertex(from);
    m_vertices.remove(from);

    for (int i = 0; i < ring.getSize(); ++i)
    {
        Triangle* t = ring[i];
        int matches = 0;
        for (int k = 0; k < 3; ++k)
            if (t->m_vertices[k] == to) ++matches;
        if (matches > 1)
        {
            removeTriangle(t,iface);
            ring.removeAt(i);
            --i;
        }
    }

    for (int i = 0; i < ring.getSize(); ++i)
    {
        for (int k = 0; k < 3; ++k)
        {
            Edge e0(ring[i],k);
            if (e0.start() != to) continue;
            if (edgeOut) *edgeOut = e0;
            if (!e0.isOpen()) continue;

            for (int j = 0; j < ring.getSize(); ++j)
            {
                for (int p = 0; p < 3; ++p)
                {
                    Edge e1(ring[j],p);
                    if (!e1.isOpen()) continue;
                    if (e1.m_triangle && (e0.start() != e1.end() || e0.end() != e1.start())) continue;
                    e0.bind(e1);
                    iface->bind(e0,e1);
                    j = ring.getSize();
                    break;
                }
            }
        }
    }
}
}   // namespace ns_hkgpIndexedMesh_collapseEdge_hkArray
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
