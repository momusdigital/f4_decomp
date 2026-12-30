#include "hkPlanarPrelude.h"
extern void hkgpTriangulatorBase_SparseEdgeDataPolicy_reset(void *);
extern void *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(void *);
extern void *hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(void *);
struct hkgpTriangulatorBase : hkReferencedObject {
  struct VertexBase;
  struct TriangleBase;
  template <typename Allocator> struct DefaultEdgeData;
  template <typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template <class Allocator, class VertexBase, class TriangleBase, class EdgeData,
          class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
  struct DomainVertex;
  struct VertexPool;
  struct DomainVertex {
    DomainVertex *m_next, *m_prev;
    int m_x, m_y;
    hkUlong m_constraint : 1, m_marker : 1, m_data : 62;
  };
  struct __declspec(align(16)) Item : DomainVertex {
    VertexPool *m_pool;
  };
  struct VertexPool {
    Item m_items[32];
    Item *m_free;
    VertexPool *m_links[2];
    int m_used;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    DomainVertex *m_vertices[3];
    hkUlong m_links[3];
    unsigned short m_edgeData;
    unsigned short m_constraints : 3, m_root : 1, m_marker : 1, m_region : 11;
    unsigned short m_sets;
  };
  struct VertexList {
    VertexPool *m_pool;
    DomainVertex *m_first;
    int m_count;
    __forceinline DomainVertex *newVertex(int x, int y, unsigned constraint) {
      VertexPool *pool = m_pool;
      if (!pool || !pool->m_free)
        pool = static_cast<VertexPool *>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(this));
      if (pool) {
        Item *v = pool->m_free;
        pool->m_free = static_cast<Item *>(v->m_next);
        v->m_pool = pool;
        ++pool->m_used;
        v->m_prev = 0;
        v->m_next = m_first;
        if (m_first)
          m_first->m_prev = v;
        m_first = v;
        ++m_count;
        v->m_x = x;
        v->m_y = y;
        v->m_constraint = constraint;
        v->m_marker = 0;
        v->m_data = 0;
        v->m_data = ~v->m_data;
        return v;
      }
      return 0;
    }
  };
  struct Mesh : hkReferencedObject {
    VertexList m_vertices;
    struct {
      void *m_allocator;
      Triangle *m_first;
      int m_count;
    } m_triangles;
    virtual void reset();
  } m_mesh;
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *triangle, unsigned index)
        : m_triangle(triangle), m_index(index) {}
    hkUlong uid() const {
      return reinterpret_cast<hkUlong>(m_triangle) + m_index;
    }
    void bind(const Edge &other) const {
      m_triangle->m_links[m_index] = other.uid();
      if (other.m_triangle)
        other.m_triangle->m_links[other.m_index] = uid();
    }
  };
  hkInplaceArray<Edge, 64> m_stack;
  struct {
    void *m_buckets;
    hkUlong m_size;
  } m_edgeDataPolicy;
  Triangle *m_roots[16 * 16];
  int m_margin;
  unsigned char m_status;
  hkMatrix4f m_localToWorld, m_worldToLocal;
  __forceinline Triangle *newTriangle(DomainVertex *a, DomainVertex *b,
                                      DomainVertex *c) {
    Triangle *t = static_cast<Triangle *>(hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(&m_mesh.m_triangles));
    if (t) {
      t->m_constraints = t->m_root = t->m_marker = t->m_region = t->m_sets = 0;
      t->m_vertices[0] = a;
      t->m_vertices[1] = b;
      t->m_vertices[2] = c;
      const DomainVertex *const *v = t->m_vertices;
      int x = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
      int y = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
      m_roots[((y >> 11) << 4) + (x >> 11)] = t;
      t->m_root = 1;
    }
    return t;
  }

public:
  void reset(bool createDomainTriangulation);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<
    Alloc, Base::VertexBase, Base::TriangleBase, EdgeData,
    Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0>
    Triangulator;

// src: PC_PDB_2019 0x141975a50
template <> void Triangulator::reset(bool createDomainTriangulation) {
  m_mesh.reset();
  for (int i = 0; i < 16 * 16; ++i)
    m_roots[i] = 0;
  hkgpTriangulatorBase_SparseEdgeDataPolicy_reset(&m_edgeDataPolicy);
  if (createDomainTriangulation) {
    DomainVertex *a = m_mesh.m_vertices.newVertex(0, 0, 0);
    DomainVertex *b = m_mesh.m_vertices.newVertex(0, 32767, 0);
    DomainVertex *c = m_mesh.m_vertices.newVertex(32767, 0, 0);
    DomainVertex *d = m_mesh.m_vertices.newVertex(32767, 32767, 0);
    if (!a || !b || !c || !d) {
      m_status = 1;
      return;
    }
    Triangle *t0 = newTriangle(a, c, d);
    Triangle *t1 = newTriangle(a, d, b);
    if (!t0 || !t1) {
      m_status = 1;
      return;
    }
    t0->m_links[0] = t0->m_links[1] = t0->m_links[2] = 0;
    t1->m_links[0] = t1->m_links[1] = t1->m_links[2] = 0;
    Edge(t0, 2).bind(Edge(t1, 0));
  }
}
