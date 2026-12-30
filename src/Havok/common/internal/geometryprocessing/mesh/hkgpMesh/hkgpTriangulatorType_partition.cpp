// hkgpTriangulatorType<...>::partition()
// src: PC_PDB_2019 0x141973e40 (function and local names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle, Edge (and its isConstrained member) and Location, its
//      m_mesh, m_stack and locateVertex; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (partition,
//      CHECK_ARRAY_SIZE_AND_RETURN_IF_OUT_OF_MEM)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h, hkGeometryProcessing.h (the lines used here read the
//      same in both SDKs, except partition's swap: hkMath::swap in 2014.1, hkAlgorithm::swap in 2013.2)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    // The inplace capacity of the flood stacks for this instance (m_stack's 64 edges), as the game's layout shows it; the
    // class header that defines it is not shipped.
    enum
    {
        cfgStacksize = 64
    };

    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // The constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        hkBool32 isConstrained() const
        {
            const Edge e(tBase::master());
            return (e.triangle()->m_constraints & (1 << e.index()));
        }
    };

    struct Location
    {
        enum eType
        {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE
        };

        hkEnum<eType, int> m_type;
        Edge m_edge;
    };

    Location locateVertex(int x, int y) const;

    int partition();

    hkgpAbstractMesh<Edge, Vertex, Triangle, ContainerAlloc> m_mesh;
    hkInplaceArray<Edge, cfgStacksize, ContainerAlloc> m_stack;
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // Orders vertices by x, then by y.
    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Splits the triangles into regions bounded by constrained edges: every region is reset, then flooded from the
// triangle at the origin; a constrained edge's neighbour starts the next region. Returns the number of regions, or -1
// when a stack could not grow.
template <>
int TriangulatorType::partition()
{
    /* Reset regions */
    for (Triangle* t = m_mesh.m_triangles.getFirst(); t; t = t->next())
    {
        t->m_region = 0;
        --t->m_region;
    }
    const hkUint32 nullregion = m_mesh.m_triangles.getFirst()->m_region;
    /* Flood regions */
    hkInplaceArray<Edge, cfgStacksize, hkContainerHeapAllocator> stack2;
    hkInplaceArray<Edge, cfgStacksize, hkContainerHeapAllocator>* current = &m_stack;
    hkInplaceArray<Edge, cfgStacksize, hkContainerHeapAllocator>* next = &stack2;
    int region = -1;
    next->pushBack(locateVertex(0, 0).m_edge.uid());
    do
    {
        hkMath::swap(next, current);
        next->clear();
        ++region;
        do
        {
            Edge e = current->back();
            Triangle* t = e.triangle();
            current->popBack();
            if (t->m_region == nullregion)
            {
                t->m_region = region;
                for (int i = 0; i < 3; ++i)
                {
                    Edge ne = Edge(t, i).link();
                    Triangle* nt = ne.triangle();
                    if (ne.isValid() && (nt->m_region == nullregion))
                    {
                        if (ne.isConstrained())
                        {
                            // The .inl's CHECK_ARRAY_SIZE_AND_RETURN_IF_OUT_OF_MEM(*next, -1): reserve one more or return.
                            {
                                hkResult _res = (*next).reserve((*next).getSize() + 1);
                                if (_res != HK_SUCCESS) return -1;
                            }
                            next->pushBack(ne);
                        }
                        else
                        {
                            // The .inl's CHECK_ARRAY_SIZE_AND_RETURN_IF_OUT_OF_MEM(*current, -1).
                            {
                                hkResult _res = (*current).reserve((*current).getSize() + 1);
                                if (_res != HK_SUCCESS) return -1;
                            }
                            current->pushBack(ne);
                        }
                    }
                }
            }
        } while (current->getSize() > 0);
    } while (next->getSize() > 0);
    return (region + 1);
}
