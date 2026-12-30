#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char data[4];
};
struct Codec3Axis5 {
  unsigned char data[5];
};
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f m_origin, m_scale;
  };
  struct Edge {
    unsigned m_key : 30;
    unsigned m_idx : 2;
    Edge() : m_key(0x3fffffff), m_idx(3) {}
  };
  struct Links {
    Edge m_links[3];
  };
  struct Primitive {
    unsigned char m_indices[4];
    enum Type : unsigned { INVALID, TRIANGLE, QUAD, CUSTOM };
    __forceinline Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c)
        return c == b ? CUSTOM : TRIANGLE;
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

template <class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun {
  unsigned m_data;
};

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;
  void computeConnectivity(hkArray<Links>& connectivity) const;
};
typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

extern const int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[4];

namespace {
struct ActiveEdge {
  unsigned m_start, m_end;
  MeshTree::Edge m_edge;
};

struct Decoder {
  MeshTree::CodecParameters m_sharedParms, m_packedParms;
  const MeshTree* m_mesh;
  const MeshTree::Section* m_section;
  const MeshTree::Primitive* m_primitives;
  const unsigned* m_packedVertices;
  const hkUint64* m_sharedVertices;
  const hkUint16* m_sharedVerticesIndex;
  const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  __forceinline void initialize(const MeshTree* mesh) {
    m_mesh = mesh;
    m_section = 0;
    m_primitives = 0;
    m_sharedVerticesIndex = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }

  __forceinline void setSection(int index) {
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = &m_mesh->m_sections[index];
    m_nodeSectionIndex = index;
    m_sectionIndex = index;
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
    m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255);
  }

  __forceinline void getPrimitiveVerticesIds(int index, unsigned* ids) const {
    const unsigned sharedBase = unsigned(m_mesh->m_sections.getSize()) << 16;
    const unsigned localBase = unsigned(m_sectionIndex) << 16;
    for (int i = 0; i < 4; ++i) {
      int vertex = m_primitives[index].m_indices[i];
      if (vertex >= m_firstSharedIndex)
        ids[i] = sharedBase + m_sharedVerticesIndex[vertex];
      else
        ids[i] = localBase + vertex;
    }
  }

  __forceinline unsigned getPrimitiveKey(int primitive, int triangle) const {
    return (unsigned(m_sectionIndex) << 8) | (primitive << 1) | triangle;
  }
};
}

// src: PC_PDB_2019 0x1415e0050
template <> void MeshTree::computeConnectivity(hkArray<Links>& connectivity) const {
  hkInplaceArray<hkArray<ActiveEdge>, 64> activeEdges(64);
  Decoder decoder;
  decoder.initialize(this);
  connectivity.setSize(m_maxKeyValue + 1);
  for (int sectionIndex = 0; sectionIndex < m_sections.getSize(); ++sectionIndex) {
    decoder.setSection(sectionIndex);
    const int numPrimitives = decoder.m_section->m_primitives.m_data & 255;
    for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex) {
      const Primitive& primitive = decoder.m_primitives[primitiveIndex];
      if (unsigned(primitive.getType() - 1) > 1)
        continue;
      unsigned ids[4];
      decoder.getPrimitiveVerticesIds(primitiveIndex, ids);
      const int numTriangles = hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[primitive.getType()];
      int excludes[2] = {-1, -1};
      if (numTriangles == 2) {
        excludes[0] = 2;
        excludes[1] = 0;
        int keyA = decoder.getPrimitiveKey(primitiveIndex, 0);
        int keyB = decoder.getPrimitiveKey(primitiveIndex, 1);
        connectivity[keyA].m_links[2].m_key = keyB;
        connectivity[keyA].m_links[2].m_idx = 0;
        connectivity[keyB].m_links[0].m_key = keyA;
        connectivity[keyB].m_links[0].m_idx = 2;
      }
      for (int triangleIndex = 0; triangleIndex < numTriangles; ++triangleIndex) {
        unsigned tids[3] = {ids[0], ids[1 + triangleIndex], ids[2 + triangleIndex]};
        for (int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
          if (excludes[triangleIndex] == edgeIndex)
            continue;
          ActiveEdge edge;
          edge.m_start = tids[edgeIndex];
          edge.m_end = tids[(edgeIndex + 1) % 3];
          edge.m_edge.m_key = decoder.getPrimitiveKey(primitiveIndex, triangleIndex);
          edge.m_edge.m_idx = edgeIndex;
          const unsigned hash = ((edge.m_start ^ edge.m_end) * 37) & 63;
          hkArray<ActiveEdge>& table = activeEdges[hash];
          int existingIndex = table.getSize() - 1;
          for (; existingIndex >= 0; --existingIndex) {
            if (table[existingIndex].m_start == edge.m_end && table[existingIndex].m_end == edge.m_start)
              break;
          }
          if (existingIndex == -1) {
            table.pushBack(edge);
          } else {
            const ActiveEdge& kA = table[existingIndex];
            Edge& link = connectivity[edge.m_edge.m_key].m_links[edgeIndex];
            Edge& opposite = connectivity[kA.m_edge.m_key].m_links[kA.m_edge.m_idx];
            link.m_key = kA.m_edge.m_key;
            link.m_idx = kA.m_edge.m_idx;
            opposite = edge.m_edge;
            table.removeAt(existingIndex);
          }
        }
      }
    }
  }
}
