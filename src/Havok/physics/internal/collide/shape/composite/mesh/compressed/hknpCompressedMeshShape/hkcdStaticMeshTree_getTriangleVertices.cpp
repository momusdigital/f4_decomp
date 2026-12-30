#include "hkPlanarPrelude.h"
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;

namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct ExpandedKey {
    int m_section, m_primitive;
    int m_triangle;
    explicit ExpandedKey(unsigned key) {
      m_section = key >> 8;
      m_primitive = (key >> 1) & 127;
      m_triangle = key & 1;
    }
  };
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
struct hknpCompressedMeshShapeTreeDataRun;

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;
  void getTriangleVertices(unsigned primitiveKey, hkVector4f *verticesOut) const;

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

    __forceinline void setSection(int sectionIndex) {
      if (sectionIndex != m_sectionIndex) {
        m_section = m_mesh->m_sections.begin() + sectionIndex;
        m_sectionIndex = sectionIndex;
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                                (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitives =
            m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        m_packedParms.load(m_section->m_codecParms);
        m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255u);
      }
    }
    __forceinline void decodeVertex(int index, hkVector4f &out) const {
      if (index >= m_firstSharedIndex) {
        const __m128i bits = _mm_castpd_si128(_mm_load_sd(
            reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
        __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
        __m128i x = _mm_and_si128(bits, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
        out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                           m_sharedParms.scale.m_quad),
                                m_sharedParms.offset.m_quad);
      } else {
        const __m128i bits = _mm_castps_si128(
            _mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
        __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
        __m128i x = _mm_and_si128(bits, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
        out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                           m_packedParms.scale.m_quad),
                                m_packedParms.offset.m_quad);
      }
    }
  };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;

template <>
// src: PC_PDB_2019 0x1415e7080
void MeshTree::getTriangleVertices(unsigned primitiveKey, hkVector4f *verticesOut) const {
  hkVector4f vertices[4];
  const ExpandedKey expKey(primitiveKey);
  Decoder decoder;
  decoder.m_packedParms.offset.setZero();
  decoder.m_packedParms.scale.setZero();
  decoder.m_primitives = 0;
  decoder.m_packedVertices = 0;
  decoder.m_sharedVertices = 0;
  decoder.m_sharedVerticesIndex = 0;
  decoder.m_mesh = this;
  decoder.m_sectionIndex = -1;
  decoder.m_firstSharedIndex = 0;
  hkVector4f origin;
  origin.load<4, HK_IO_SIMD_ALIGNED>(&m_domain.m_min(0));
  decoder.m_sharedParms.scale.setSub(m_domain.m_max, origin);
  decoder.m_sharedParms.offset.load<4, HK_IO_SIMD_ALIGNED>(&m_domain.m_min(0));
  decoder.m_sharedParms.scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
  decoder.setSection(expKey.m_section);
  const Primitive &p = decoder.m_primitives[expKey.m_primitive];
  decoder.decodeVertex(p.m_indices[0], vertices[0]);
  decoder.decodeVertex(p.m_indices[1], vertices[1]);
  decoder.decodeVertex(p.m_indices[2], vertices[2]);
  decoder.decodeVertex(p.m_indices[3], vertices[3]);
  // The two triangles share corner zero and take consecutive 16-byte vertices.
  verticesOut[0] = vertices[0];
  vertices[expKey.m_triangle + 1].store<4, HK_IO_SIMD_ALIGNED>(&verticesOut[1](0));
  verticesOut[2] = *hkAddByteOffsetConst(vertices, hkLong(expKey.m_triangle + 2) << 4);
}
