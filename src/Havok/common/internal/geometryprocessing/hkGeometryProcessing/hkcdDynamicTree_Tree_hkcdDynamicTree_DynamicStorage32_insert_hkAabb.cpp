#include "hkPlanarPrelude.h"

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
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Volume>
  void insert(const Volume *volumes, int count, int firstKey);
};
// src: PC_PDB_2019 0x14180a650
template <>
template <>
void Tree<DynamicStorage32>::insert<hkAabb>(const hkAabb *items, int numItems,
                                            int firstIndex) {
  for (int i = 0; i < numItems; ++i) {
    NodeId leaf = allocateNode();
    Node &entry = node(leaf);
    entry.m_children[0] = 0;
    entry.m_children[1] = firstIndex + i;
    entry.m_aabb = items[i];
    hkAabb bounds = node(leaf).m_aabb;
    NodeId root = m_root;
    if (root) {
      NodeId branch = allocateNode();
      Node *sibling = &node(root);
      Node *parent = &node(branch);
      NodeId left;
      while ((left = sibling->m_children[0]) != 0) {
        Node *children[2] = {&node(left), &node(sibling->m_children[1])};
        sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
        AnisotropicMetric::MetricData metric(bounds);
        sibling = children[metricSelect(metric, children[0], children[1]) != 0];
      }
      NodeId parentId = id(parent);
      if (sibling->m_parent) {
        NodeId old = sibling->m_parent;
        node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
      } else {
        m_root = parentId;
      }
      parent->m_parent = sibling->m_parent;
      parent->m_children[0] = id(sibling);
      parent->m_children[1] = leaf;
      sibling->m_parent = parentId;
      node(leaf).m_parent = parentId;
      const hkAabb siblingBounds = sibling->m_aabb;
      parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
      m_root = leaf;
      node(leaf).m_parent = 0;
    }
    ++m_numLeaves;
  }
}
} // namespace hkcdDynamicTree
