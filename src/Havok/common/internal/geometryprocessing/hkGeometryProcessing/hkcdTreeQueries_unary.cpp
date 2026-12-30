#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

static inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
    const hkVector4f &point, const hkVector4f &lineStart,
    const hkVector4f &lineEnd, hkVector4f *projectionOut) {
  hkVector4f delta, origin;
  delta.setSub(lineStart, lineEnd);
  hkSimdFloat32 lengthSq;
  lengthSq.setDot<3>(delta, delta);
  origin.setSub(lineStart, point);
  hkSimdFloat32 product;
  product.setDot<3>(delta, origin);
  hkSimdFloat32 ratio = product / lengthSq;
  hkSimdFloat32 fraction;
  fraction.setClampedZeroOne(ratio);
  hkVector4f projection;
  projection.setSubMul(origin, delta, fraction);
  hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
  if (projectionOut) {
    hkVector4f onLine;
    onLine.setAdd(point, projection);
    projectionOut->setXYZ_W(onLine, fraction);
  }
  return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
namespace hkTrait {
template <> struct IsPodType<hkGeometry::Triangle> : public TypeIsPod {};
}
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  char m_topology[64];
  hkUlong m_index;
};
struct Edge {
  const Triangle *m_triangle;
  int m_index;
};
} // namespace hkgpIndexedMeshDefinitions
namespace hkcdDynamicTree {
struct DynamicStorage32;
struct CodecRawUint {
  hkAabb m_aabb;
  unsigned m_parent;
  unsigned m_children[2];
};
template <class Storage> struct Tree {
  const CodecRawUint *m_nodes;
  char m_storageState[24];
  unsigned m_root;
  struct NodeContext {
    hkAabb m_aabb;
    const CodecRawUint *m_node;
    unsigned m_index;
  };
};
} // namespace hkcdDynamicTree
namespace hkGeometryProcessingInternals {
struct TJunctionsQuery {
  bool m_found;
  hkSimdFloat32 m_distanceSq;
  hkGeometry &m_geometry;
  hkgpIndexedMeshDefinitions::Edge m_edge;
  int m_verticesIndex[3];
  hkVector4f m_verticesPosition[3];
  bool processLeaf(const hkcdDynamicTree::Tree<
                   hkcdDynamicTree::DynamicStorage32>::NodeContext &leaf);
};
} // namespace hkGeometryProcessingInternals
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext
        &leaf) {
  if (m_found)
    return false;
  const int vertex = leaf.m_node->m_children[1];
  if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
      vertex == m_verticesIndex[2]) {
    return true;
  }
  const hkVector4f p = m_geometry.m_vertices[vertex];
  hkVector4f closest;
  const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(
      p, m_verticesPosition[0], m_verticesPosition[1], &closest);
  if (distanceSq.isGreater(m_distanceSq) ||
      !closest.distanceToSquared(m_verticesPosition[0])
           .isGreater(m_distanceSq) ||
      !closest.distanceToSquared(m_verticesPosition[1])
           .isGreater(m_distanceSq)) {
    return true;
  }
  hkGeometry::Triangle &added = m_geometry.m_triangles.expandOne();
  hkGeometry::Triangle &original =
      m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
  added = original;
  added.m_a = m_verticesIndex[1];
  added.m_b = m_verticesIndex[2];
  added.m_c = vertex;
  original.m_a = m_verticesIndex[2];
  original.m_b = m_verticesIndex[0];
  original.m_c = vertex;
  m_found = true;
  return false;
}
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic : hkArray<Slot> {
  Slot pop() {
    const Slot &top = (*this)[this->m_size - 1];
    --this->m_size;
    return top;
  }
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
  template <class Q> struct AabbOverlapsWithEarlyExitWrapper {
    Q &m_query;
    unsigned m_continue;
    hkAabb m_aabb;
    hkBool32 test(const hkAabb &node) const {
      const hkAabb &bounds = node;
      return m_continue && bounds.overlaps(m_aabb);
    }
    template <class Context>
    __forceinline void processLeaf(const Context &leaf) {
      m_continue = m_continue && m_query.processLeaf(leaf);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery>
    QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned> TreeStack;

// src: PC_PDB_2019 0x14180b420
template <>
template <>
void TreeQueries::unary<DynamicTree, TreeStack, QueryWrapper>(
    const DynamicTree &tree, TreeStack &stackInstance, QueryWrapper &query) {
  if (!tree.m_root)
    return;
  const int base = stackInstance.getSize();
  DynamicTree::NodeContext current;
  current.m_node = tree.m_nodes + tree.m_root;
  const hkcdDynamicTree::CodecRawUint *&node = current.m_node;
  const hkAabb root = node->m_aabb;
  if (!query.test(root))
    return;
  for (;;) {
    if (node->m_children[0]) {
      const unsigned rightIndex = node->m_children[1];
      const hkcdDynamicTree::CodecRawUint *left =
          tree.m_nodes + node->m_children[0];
      node = tree.m_nodes + rightIndex;
      const hkAabb firstBounds = left->m_aabb;
      const hkAabb secondBounds = node->m_aabb;
      const hkBool32 first = query.test(firstBounds);
      const hkBool32 second = query.test(secondBounds);
      const int mask = (first ? 1 : 0) | (second ? 2 : 0);
      if (mask) {
        switch (mask) {
        case 1:
          node = left;
          continue;
        case 2:
          continue;
        case 3:
          stackInstance.expandOne() = rightIndex;
          node = left;
          continue;
        }
      }
    } else {
      DynamicTree::NodeContext leaf;
      leaf.m_node = node;
      query.processLeaf(leaf);
    }
    if (stackInstance.getSize() <= base)
      break;
    node = tree.m_nodes + stackInstance.pop();
  }
}
