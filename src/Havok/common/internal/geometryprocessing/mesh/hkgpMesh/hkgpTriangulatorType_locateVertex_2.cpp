#include "hkPlanarPrelude.h"

struct hkgpTriangulatorBase : hkReferencedObject {
  struct VertexBase;
  struct TriangleBase;
  template <class Alloc> struct DefaultEdgeData;
  template <class Data, class Alloc> struct SparseEdgeDataPolicy;
};

template <class Alloc, class V, class T, class Data, class Policy, int Plane,
          int Margin, int Accuracy, int Options>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
  struct DomainVertex {
    DomainVertex *m_next;
    DomainVertex *m_prev;
    int m_x, m_y;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    DomainVertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    int m_index;
    Edge(Triangle *triangle = 0, int index = 0)
        : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Edge twin() const {
      hkUlong link = m_triangle->m_links[m_index];
      Edge twin;
      twin.m_index = int(link & 3);
      twin.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      return twin;
    }
    int orientation(int x, int y) const {
      DomainVertex *b =
          m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
      DomainVertex *a = m_triangle->m_vertices[m_index];
      return (b->m_x - a->m_x) * (y - a->m_y) -
             (b->m_y - a->m_y) * (x - a->m_x);
    }
  };
  struct Location {
    enum eType { INSIDE, ON_EDGE, ON_VERTEX, DEGENERATE, FAILED };
    hkEnum<eType, int> m_type;
    Edge m_edge;
    Location(eType type, const Edge &edge) : m_type(type), m_edge(edge) {}
  };
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_count;
  };
  struct Mesh : hkReferencedObject {
    List<DomainVertex> m_vertices;
    List<Triangle> m_triangles;
  } m_mesh;
  hkInplaceArray<Edge, 64, Alloc> m_stack;
  char m_edgeDataPolicy[16];
  Triangle* m_roots[256];
  Location locateVertex(int x, int y) const;
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<
    Alloc, Base::VertexBase, Base::TriangleBase, EdgeData,
    Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0>
    Triangulator;

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3[];
extern Triangulator::Edge hkgpTopology_Edge_e_hkgpTriangulatorType;
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType;
static inline const Triangulator::Edge &nullEdge() {
  if (!(hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType & 1)) {
    hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType |= 1;
    hkgpTopology_Edge_e_hkgpTriangulatorType.m_triangle = 0;
    hkgpTopology_Edge_e_hkgpTriangulatorType.m_index = 0;
  }
  return hkgpTopology_Edge_e_hkgpTriangulatorType;
}

// src: PC_PDB_2019 0x141973130
template <>
Triangulator::Location Triangulator::locateVertex(int x, int y) const {
  hkLong column = hkLong(x) >> 11;
  hkLong rowOffset = (hkLong(y) >> 7) & ~hkLong(15);
  Triangle* start = m_roots[column + rowOffset];
  if (!start) start = m_mesh.m_triangles.m_first;
  const Edge rootArg(start);
  Edge root = rootArg;
  Triangle *tri = m_mesh.m_triangles.m_first;
  bool first = true;
  while (tri) {
    if (!first) {
      root = Edge(tri);
      tri = tri->m_next;
    }
    int side;
    while ((side = root.orientation(x, y)) < 0) {
      hkUlong link = root.m_triangle->m_links[root.m_index];
      root.m_index = int(link & 3);
      root.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      root.m_index = root.next().m_index;
    }
    for (int left = m_mesh.m_triangles.m_count; left > 0; --left) {
      Edge es[2] = {root.next(), root.prev()};
      int dir[2] = {es[0].orientation(x, y), es[1].orientation(x, y)};
      int choice = dir[0] < dir[1] ? 0 : 1;
      const int nextSide = dir[choice];
      const Edge &selected = es[choice];
      if (nextSide < 0) {
        side = -nextSide;
        root = selected.twin();
      } else {
        unsigned mask =
            ((side == 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0)) & 7;
        switch (mask) {
        case 0:
          return Location(Location::INSIDE, root);
        case 1:
          return Location(Location::ON_EDGE, root);
        case 2:
          return Location(Location::ON_EDGE, es[0]);
        case 4:
          return Location(Location::ON_EDGE, es[1]);
        case 3:
          return Location(Location::ON_VERTEX, es[0]);
        case 6:
          return Location(Location::ON_VERTEX, es[1]);
        case 5:
          return Location(Location::ON_VERTEX, root);
        default:
          return Location(Location::DEGENERATE, nullEdge());
        }
      }
    }
    first = false;
  }
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Cycle detected during point location";
    if (hkError::messageError(0xb8c66b5f, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3, 938))
      __debugbreak();
  }
  return Location(Location::FAILED, nullEdge());
}
