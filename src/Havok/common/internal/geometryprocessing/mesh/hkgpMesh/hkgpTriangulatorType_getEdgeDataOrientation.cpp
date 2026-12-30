#include "f4_common.h"
#include "havok_base.h"

typedef unsigned short hkUint16;
typedef unsigned int hkBool32;

// One feature of a mesh, linked into the mesh's list of features.
template <typename ITEM, typename BASE>
struct hkgpMeshListItem : public BASE
{
    __forceinline ITEM* next() const { return m_next; }

    ITEM* m_next;
    ITEM* m_prev;
};

// A triangle as the abstract mesh stores it: its vertices and, for each of its
// three sides, the link (neighbour triangle + side index) of that side.
template <typename TRIANGLE, typename BASE, typename VERTEX>
struct hkgpMeshTriangle : public hkgpMeshListItem<TRIANGLE, BASE>
{
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    VERTEX m_vertices[3];
    hkUlong m_links[3];
};

// The triangulator's mesh keeps its features in linked lists fed by a small pool allocator.
template <typename ITEM, typename BASE>
struct hkgpMeshFeatureList
{
    __forceinline ITEM* getFirst() const { return m_used; }

    hkUlong m_pool[2];
    ITEM* m_used;
    int m_numUsed;
    hkUint32 m_uid;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData;

    template <typename EDGEDATA>
    struct EdgeDataPolicy {};

    // Edge data is stored in a hash table keyed by edge, not in the triangles.
    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        struct TriangleExtras {};
    };
};

template <typename ALLOCATOR = hkContainerHeapAllocator, typename VERTEXBASE = hkgpTriangulatorBase::VertexBase,
          typename TRIANGLEBASE = hkgpTriangulatorBase::TriangleBase,
          typename EDGEDATA = hkgpTriangulatorBase::DefaultEdgeData<ALLOCATOR>,
          typename EDGEDATAPOLICY = hkgpTriangulatorBase::SparseEdgeDataPolicy<EDGEDATA, ALLOCATOR>,
          int ORIENTATION = -1, int BITS = 4, int ROOTS = 15, int ROOTSHIFT = 0>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef ALLOCATOR Allocator;
    typedef EDGEDATA EdgeData;
    typedef EDGEDATAPOLICY EdgeDataPolicy;

    struct Triangle;
    struct Vertex;

    struct Triangle : public hkgpMeshTriangle<Triangle, TRIANGLEBASE, Vertex*>,
                      public EDGEDATAPOLICY::TriangleExtras
    {
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
        hkUint16 m_sets;
    };

    // An edge is a triangle and the index of one of its three sides.
    struct Edge
    {
        Edge() {}
        Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id &= ~(hkUlong)3; m_triangle = (Triangle*)id; }

        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }
        __forceinline bool isBound() const { return !isNaked(); }

        Triangle* m_triangle;
        hkUint32 m_index;
    };

    const EdgeData* getEdgeData(const Edge& edge) const;
    hkBool32 getEdgeDataOrientation() const;

    hkgpMeshFeatureList<Vertex, VERTEXBASE> m_vertices;
    hkgpMeshFeatureList<Triangle, TRIANGLEBASE> m_triangles;
};

// src: PC_PDB_2019 0x14196e750
template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int BITS, int ROOTS, int ROOTSHIFT>
hkBool32 hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, BITS, ROOTS,
                              ROOTSHIFT>::getEdgeDataOrientation() const
{
    int counts[] = {0, 0};
    for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
    {
        if (t->m_region & 1)
        {
            for (int i = 0; i < 3; ++i)
            {
                Edge e(t, i);
                if (e.isBound())
                {
                    const Edge lk = e.link();
                    const EdgeData* dIn = getEdgeData(e);
                    if (dIn)
                        ++counts[0];
                    else if (getEdgeData(lk))
                        ++counts[1];
                }
                else
                {
                    if (getEdgeData(e))
                        ++counts[0];
                    else
                        ++counts[1];
                }
            }
        }
    }
    return counts[0] > counts[1];
}

template hkBool32 hkgpTriangulatorType<>::getEdgeDataOrientation() const;
