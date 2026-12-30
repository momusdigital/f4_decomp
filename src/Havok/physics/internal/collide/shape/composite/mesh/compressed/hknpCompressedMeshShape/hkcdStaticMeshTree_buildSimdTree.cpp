#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;

namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent, m_children[2];
  void setChild(int side, Index value) { m_children[side] = value; }
  unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
  void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
  Index getChild(int side) const { return m_children[side]; }
  void include(const hkAabb &box) { m_aabb.includeAabb(box); }
  void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
  };
  template <class Node>
  int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
  hkVector4f cx, ex, cy, ey;
  hkAabb xAabb;
  x->getAabb(xAabb);
  hkAabb yAabb;
  y->getAabb(yAabb);
  xAabb.getCenter2(cx);
  xAabb.getExtents(ex);
  cx.sub(metricData.m_center);
  ex.add(metricData.m_extent);
  yAabb.getCenter2(cy);
  yAabb.getExtents(ey);
  cy.sub(metricData.m_center);
  ey.add(metricData.m_extent);
  const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
  const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
  return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
  hkArray<Node> m_nodes;
  hkUlong m_firstFree;
  hkResult reserveNodes(int numAdditionalNodes);
  Node *allocateNode(hkUlong &newNode) {
    if (m_firstFree == 0) { reserveNodes(1); }
    newNode = m_firstFree;
    Node *const &node = m_nodes.begin() + newNode;
    const Node &freeNode = m_nodes[static_cast<int>(m_firstFree)];
    m_firstFree = *reinterpret_cast<const hkUlong *>(&freeNode);
    return node;
  }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;

  Tree() { clear(); }
  void clear() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
  }
  CodecRawUlong *getNode(hkUlong index) { return m_nodes.begin() + index; }
  hkUlong getIndex(const CodecRawUlong *n) const { return static_cast<hkUlong>(n - m_nodes.begin()); }

protected:
  // Both insertion paths expand the complete traversal.
  __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint, const hkAabb &leafAabb) {
    if (insertionPoint) {
      hkUlong branchIndex;
      CodecRawUlong *newParent = allocateNode(branchIndex);
      CodecRawUlong *sibling = getNode(insertionPoint);

      while (sibling->isInternal()) {
        MetricData metric;
        metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
        metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
        CodecRawUlong *children[2] = {getNode(sibling->getChild(0)), getNode(sibling->getChild(1))};
        sibling->include(leafAabb);
        sibling = children[metricSelect(metric, children[0], children[1])];
      }
      hkUlong parent = getIndex(newParent);
      if (sibling->m_parent) {
        hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
        getNode(sibling->m_parent)->m_children[side] = parent;
      } else {
        m_root = parent;
      }
      newParent->m_parent = sibling->m_parent;
      newParent->m_children[0] = getIndex(sibling);
      newParent->m_children[1] = leafIndex;
      sibling->m_parent = parent;
      getNode(leafIndex)->m_parent = parent;
      hkAabb mergedAabb = sibling->m_aabb;
      mergedAabb.includeAabb(leafAabb);
      newParent->m_aabb = mergedAabb;
    } else {
      m_root = leafIndex;
      getNode(leafIndex)->m_parent = 0;
    }
  }
  __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
    const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
    internalInsert(leafIndex, insertionPoint, leafAabb);
  }

public:
  template <class T> __forceinline hkUlong insert(const hkAabb &aabb, T data) {
    hkUlong leaf;
    CodecRawUlong *added = allocateNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, static_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
  }
  hkResult rebuildBranchSAH(hkUlong branch, hkBool minimize, int numBins, int bottomUpThreshold);
  void compactIndices();
  hkResult rebuildSAH(hkBool minimize = true, int numBins = 32, int bottomUpThreshold = 16) {
    return rebuildBranchSAH(m_root, minimize, numBins, bottomUpThreshold);
  }
  void rebuild() {
    if (rebuildSAH() == HK_SUCCESS)
      compactIndices();
  }
};
} // namespace hkcdDynamicTree

struct hkcdSimdTree {
  template <class TreeType> void buildFromGenericTree(const TreeType &tree);
};

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  static void unpack(const hkAabb &parent, const Codec3Axis &child, hkAabb &aabbOut);
};
struct Codec3Axis4 : Codec3Axis {
  hkUint8 m_data;
};
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  int findLeafByValue(int value) const;
};
} // namespace hkcdStaticTree

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> SectionTree;

// getNodeAabb receives the section tree as its first argument and writes the third.
// @f4-second-body 0x1415e6460
void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb(const SectionTree *tree, int node, hkAabb &aabb) {
  hkAabb bounds = tree->m_domain;
  int current = 0;
  while (current != node) {
    int children[2] = { current + 1, current + (tree->m_nodes[current].m_data & 0xfe) };
    const int side = node >= children[1];
    const int next = children[side];
    hkAabb child;
    hkcdStaticTree::Codec3Axis::unpack(bounds, tree->m_nodes[next], child);
    current = next;
    bounds = child;
  }
  aabb = bounds;
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
    unsigned char m_indices[4];
    Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c) {
        if (c == b)
          return CUSTOM;
        return TRIANGLE;
      }
      // The invalid primitive repeats the first pair of indices.
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;

  struct ExpandedKey {
    int m_section, m_primitive;
    ExpandedKey(unsigned key) : m_section(key >> 8), m_primitive((key >> 1) & 127) {}
  };
  struct Decoder {
    CodecParameters m_sharedParms, m_packedParms;
    const hkcdStaticMeshTree *m_mesh;
    const Section *m_section;
    const Primitive *m_primitives;
    const unsigned *m_packedVertices;
    const hkUint64 *m_sharedVertices;
    const unsigned short *m_sharedVerticesIndex;
    const DataRun *m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

    Decoder(const hkcdStaticMeshTree &tree) {
      const hkcdStaticMeshTree *mesh = &tree;
      m_packedParms.offset.setZero();
      m_packedParms.scale.setZero();
      m_primitives = 0;
      m_packedVertices = 0;
      m_sharedVertices = 0;
      m_sharedVerticesIndex = 0;
      m_mesh = mesh;
      m_section = 0;
      m_firstSharedIndex = 0;
      m_sectionIndex = -1;
      m_nodeSectionIndex = -1;
      m_sharedParms.offset = mesh->m_domain.m_min;
      m_sharedParms.scale.setSub(mesh->m_domain.m_max, mesh->m_domain.m_min);
      m_sharedParms.scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
    }
    __forceinline void setSection(int sectionIndex) {
      if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex) {
        m_section = m_mesh->m_sections.begin() + sectionIndex;
        m_nodeSectionIndex = sectionIndex;
        m_sectionIndex = sectionIndex;
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        m_packedParms.load(m_section->m_codecParms);
        m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255u);
      }
    }
    const Primitive &getPrimitive(unsigned key) const { return m_primitives[int((key & 255) >> 1)]; }
    __forceinline void decodeVertex(int index, hkVector4f &out) const {
      if (index >= m_firstSharedIndex) {
        const __m128i bits = _mm_castpd_si128(
            _mm_load_sd(reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
        const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
        const __m128i maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
        const __m128i maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), maskZ);
        __m128i x = _mm_and_si128(bits, maskX);
        __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), maskY);
        out.m_quad = _mm_add_ps(
            _mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)), m_sharedParms.scale.m_quad),
            m_sharedParms.offset.m_quad);
      } else {
        const __m128i bits = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
        const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
        const __m128i maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
        const __m128i maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), maskZ);
        __m128i x = _mm_and_si128(bits, maskX);
        __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), maskY);
        out.m_quad = _mm_add_ps(
            _mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)), m_packedParms.scale.m_quad),
            m_packedParms.offset.m_quad);
      }
    }
  };

  unsigned getFirstKey() const {
    if (m_sections.getSize())
      return 0;
    return 0xffffffff;
  }
  unsigned getNextKey(unsigned primitiveKey) const;
  const Primitive *getSectionPrimitives(int sectionIndex) const {
    const Primitive *primitives = 0;
    if (sectionIndex != -1) {
      const Section *const &section = &m_sections[sectionIndex];
      primitives = m_primitives.begin() + (hkUlong(section->m_primitives.m_data) >> 8);
    }
    return primitives;
  }
  void buildSimdTree(hkcdSimdTree &treeOut) const;
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

template <>
// src: PC_PDB_2019 0x1415de050
void MeshTree::buildSimdTree(hkcdSimdTree &treeOut) const {
  hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> dynamicTree;
  dynamicTree.reserveNodes(m_primitives.getSize() * 2);
  Decoder decoder(*this);
  for (unsigned key = getFirstKey(); key != 0xffffffff; key = getNextKey(key)) {
    ExpandedKey expKey(key);
    decoder.setSection(expKey.m_section);
    const Primitive &primitive = getSectionPrimitives(expKey.m_section)[expKey.m_primitive];
    const Primitive::Type type = primitive.getType();
    if (type == Primitive::CUSTOM) {
      const Primitive &custom = decoder.getPrimitive(key);
      hkAabb aabb;
      if (custom.getType() == Primitive::CUSTOM)
        hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb(decoder.m_section, decoder.getPrimitive(key).m_indices[1], aabb);
      else
        hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb(decoder.m_section, decoder.m_section->findLeafByValue(expKey.m_primitive), aabb);
      dynamicTree.insert(aabb, key);
    } else if (type != Primitive::INVALID) {
      const Primitive &p = decoder.getPrimitive(key);
      hkVector4f vertices[4];
      decoder.decodeVertex(p.m_indices[0], vertices[0]);
      decoder.decodeVertex(p.m_indices[1], vertices[1]);
      decoder.decodeVertex(p.m_indices[2], vertices[2]);
      decoder.decodeVertex(p.m_indices[3], vertices[3]);
      const int numTriangles = 1 + (p.m_indices[2] != p.m_indices[3]);
      hkAabb aabb;
      aabb.m_min.setMin(vertices[0], vertices[1]);
      aabb.m_max.setMax(vertices[0], vertices[1]);
      aabb.m_min.setMin(aabb.m_min, vertices[2]);
      aabb.m_max.setMax(aabb.m_max, vertices[2]);
      aabb.m_min.setMin(aabb.m_min, vertices[3]);
      aabb.m_max.setMax(aabb.m_max, vertices[3]);
      dynamicTree.insert(aabb, key);
      if (numTriangles == 2)
        key++;
    }
  }
  dynamicTree.rebuild();
  treeOut.buildFromGenericTree(dynamicTree);
}
