// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <string.h>

// @f4 0x14167bbc0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:15
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

namespace hkcdDynamicTree {
struct CodecRawUint {
  hkAabb m_aabb;
  unsigned m_parent, m_children[2];
};
struct DynamicStorage32 {
  hkArray<CodecRawUint> m_nodes;
  unsigned m_firstFree;
  DynamicStorage32() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path, m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis6 : Codec3Axis {
  unsigned char m_hiData;
  unsigned short m_loData;
  void setData(int data) {
    m_hiData = static_cast<unsigned char>((data >> 16) & 0x7f);
    m_loData = static_cast<unsigned short>(data);
  }
  void setDelta(int delta) {
    int data = delta >> 1;
    m_hiData = static_cast<unsigned char>((data >> 16) | 0x80);
    m_loData = static_cast<unsigned short>(data);
  }
};
class DynamicStorage6 {
public:
  hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x14167bbc0
void Tree<DynamicStorage6>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree tree;
  dTree.copyTo(tree);
  const int count = tree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(count + 1);
  bounds[0] = tree.m_nodes[1].m_aabb;
  m_nodes.setSize(count);
  m_domain = bounds[0];
  Codec3Axis6 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUint *next = tree.m_nodes.begin();
  for (int i = 0; i < count; ++i) {
    const hkcdDynamicTree::CodecRawUint &node = next[i + 1];
    hkAabb child = node.m_aabb;
    const hkAabb &parent = bounds[node.m_parent];
    int data = node.m_children[1];
    Codec3Axis6 &out = nodes[i];
    Codec3Axis::pack(parent, child, out);
    Codec3Axis::unpack(parent, out, bounds[i + 1]);
    if (node.m_children[0])
      nodes[i].setDelta(data - i - 1);
    else
      nodes[i].setData(data);
  }
}
} // namespace hkcdStaticTree
#pragma pop_macro("g_vectorfConstants")
