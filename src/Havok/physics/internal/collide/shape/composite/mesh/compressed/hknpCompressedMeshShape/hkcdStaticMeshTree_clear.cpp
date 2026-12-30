#define g_vectorfConstants g_vectorfConstants_2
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
  struct Primitive {
    unsigned char m_indices[4];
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
  void clear();
};
typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>
    MeshTree;
// src: PC_PDB_2019 0x1415df000
template <> void MeshTree::clear() {
  m_nodes.clear();
  m_domain.setEmpty();
  m_numPrimitiveKeys = 0;
  m_bitsPerKey = 0;
  m_maxKeyValue = 0;
  m_sections.clearAndDeallocate();
  m_primitives.clearAndDeallocate();
  m_packedVertices.clearAndDeallocate();
  m_sharedVertices.clearAndDeallocate();
  m_sharedVerticesIndex.clearAndDeallocate();
  m_primitiveDataRuns.clearAndDeallocate();
}
