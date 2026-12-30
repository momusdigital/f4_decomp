// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f39260  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:165
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                   const Codec *__restrict b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &getNode(NodeId getIndex) { return m_nodes.begin()[getIndex]; }
  NodeId getIndex(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Key>
  NodeId tryInsert(const hkAabb &bounds, Key key, hkResult &result);
};
// src: PC_PDB_2019 0x141f39260
template <>
template <>
NodeId Tree<DynamicStorage32>::tryInsert<unsigned>(const hkAabb &aabb,
                                                   unsigned data,
                                                   hkResult &res) {
  if (!m_firstFree && reserveNodes(1) != HK_SUCCESS) {
    res = HK_FAILURE;
    return ~NodeId(0);
  }
  NodeId leaf = m_firstFree;
  m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(leaf)]);
  res = HK_SUCCESS;
  Node &entry = getNode(leaf);
  entry.m_children[0] = 0;
  entry.m_children[1] = data;
  entry.m_aabb = aabb;
  hkAabb bounds = getNode(leaf).m_aabb;
  NodeId root = m_root;
  if (root) {
    NodeId branch = allocateNode();
    Node *sibling = &getNode(root);
    Node *parent = &getNode(branch);
    NodeId left;
    while ((left = sibling->m_children[0]) != 0) {
      Node *children[2] = {&getNode(left), &getNode(sibling->m_children[1])};
      sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
      AnisotropicMetric::MetricData metric(bounds);
      sibling = children[metricSelect(metric, children[0], children[1]) != 0];
    }
    NodeId parentId = getIndex(parent);
    if (sibling->m_parent) {
      NodeId old = sibling->m_parent;
      const bool right = getNode(old).m_children[1] == getIndex(sibling);
      getNode(old).m_children[right] = parentId;
    } else {
      m_root = parentId;
    }
    parent->m_parent = sibling->m_parent;
    parent->m_children[0] = getIndex(sibling);
    parent->m_children[1] = leaf;
    sibling->m_parent = parentId;
    getNode(leaf).m_parent = parentId;
    const hkAabb siblingBounds = sibling->m_aabb;
    parent->m_aabb.setUnion(siblingBounds, bounds);
  } else {
    m_root = leaf;
    getNode(leaf).m_parent = 0;
  }
  ++m_numLeaves;
  return leaf;
}
} // namespace hkcdDynamicTree
