// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419535e0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2788
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *tri, int index) : m_triangle(tri), m_index(index) {}
    bool isNaked() const {
      return !(m_triangle->m_links[int(m_index)] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const {
      return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3];
    }
    Edge prev() const { return Edge(m_triangle, (18 >> (m_index << 1)) & 3); }
  };
};
namespace hkgpMeshInternals {
struct SimpleCollector {
  hkArray<hkgpMeshBase::Triangle *> m_triangles;
};
} // namespace hkgpMeshInternals
namespace hkcdDynamicTree {
struct DynamicStoragePtr;
template <class Storage> struct Tree {};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TrianglesTree;
namespace hkcdTreeQueriesStacks {
template <int N, class Value> struct Dynamic {
  hkLocalArray<Value> m_stack;
  __forceinline Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Options>
struct hkcdTreeQueries {
  template <class Collector> struct AabbOverlapsWithEarlyExitWrapper {
    Collector &m_query;
    int m_continue;
    hkAabb m_aabb;
  };
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Collector>
  static __forceinline void aabbOverlaps(const Tree &tree, const hkAabb &aabb,
                                         Collector &collector) {
    AabbOverlapsWithEarlyExitWrapper<Collector> query = {collector, 1, aabb};
    Stack<N, hkUlong> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
extern const char str_hkgpMesh_fixTJunctions_as_been_deprecate[];
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkGeometryProcessing {
public:
  static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &,
                                                      const hkVector4f &,
                                                      const hkVector4f &,
                                                      hkSimdFloat32 &);
};
template <class Item> struct MeshList {
  void *m_allocator;
  Item *m_first;
  int m_size;
};
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
protected:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
};
class hkgpConvexHull;
class hkgpMesh
    : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                              hkgpMeshBase::Triangle,
                              hkContainerHeapAllocator> {
  typedef hkgpMeshBase::Triangle Triangle;
  typedef hkgpMeshBase::Edge Edge;
  typedef hkgpMeshBase::Vertex Vertex;
  const void *m_iconvexoverlap;
  void *m_trianglesTree;
  hkArray<hkVector4f> m_randSamples, m_planes;
  hkArray<Triangle *> m_planeRoots;
  hkgpConvexHull* m_convexHull;
  bool m_hasErrors, m_hasPerVertexNormals;

public:
  void rebuildTrianglesTree(float);
  Edge splitEdge(Edge, Vertex *, bool);
  void fixBindings();
  void fixTJunctions(float maxDistanceToEdgeR, bool report);
};
// src: PC_PDB_2019 0x1419535e0
void hkgpMesh::fixTJunctions(float maxDistanceToEdgeR, bool report) {
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_hkgpMesh_fixTJunctions_as_been_deprecate;
    hkError_messageWarning(0xbdc2708e, assertBuf,
                  "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2789);
  }
  hkSimdFloat32 maxDistanceToEdge =
      hkSimdFloat32::fromFloat(maxDistanceToEdgeR);
  hkSimdFloat32 maxDistanceSquared = maxDistanceToEdge * maxDistanceToEdge;
  int numFixed = 0;
  rebuildTrianglesTree(0);
  bool changed;
  do {
    changed = false;
    for (Triangle *tri = m_triangles.m_first; tri; tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        Edge e(tri, i);
        if (e.isNaked()) {
          const hkVector4f &start = e.start()->m_position;
          hkgpMeshInternals::SimpleCollector triangles;
          hkAabb bounds(start, start);
          bounds.includePoint(e.end()->m_position);
          bounds.expandBy(maxDistanceToEdge + maxDistanceToEdge);
          MeshQueries::aabbOverlaps(
              *static_cast<const TrianglesTree *>(m_trianglesTree), bounds,
              triangles);
          for (int j = 0; j < triangles.m_triangles.getSize() && !changed;
               ++j) {
            Triangle *other = triangles.m_triangles[j];
            if (other != tri) {

              for (int k = 0; k < 3; ++k) {
                Edge otherEdge(other, k);
                if (otherEdge.isNaked() || otherEdge.prev().isNaked()) {
                  Vertex *vertex = other->m_vertices[k];
                  const hkVector4f &p = vertex->m_position;
                  if (p.distanceToSquared(e.start()->m_position)
                          .isGreater(maxDistanceSquared) &&
                      p.distanceToSquared(e.end()->m_position)
                          .isGreater(maxDistanceSquared)) {
                    hkSimdFloat32 toi;
                    hkSimdFloat32 sqDistance =
                        hkGeometryProcessing::squaredDistanceFromPointToLine(
                            p, e.start()->m_position, e.end()->m_position, toi);

                    if (toi.isGreater(
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        toi.isLess(
                            hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        sqDistance.isLessEqual(maxDistanceSquared)) {
                      splitEdge(e, vertex, false);
                      rebuildTrianglesTree(0);
                      changed = true;
                      ++numFixed;
                      break;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } while (changed);
  if (report && numFixed) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "T-Junctions fixed: " << numFixed;
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2847);
    }
    fixBindings();
    m_hasPerVertexNormals = false;
  }
}
#pragma pop_macro("g_vectorfConstants")
