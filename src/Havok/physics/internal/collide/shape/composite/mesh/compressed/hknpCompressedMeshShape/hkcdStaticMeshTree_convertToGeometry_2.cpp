#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"

struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
        void set(int a, int b, int c, int material) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    void clear();
};
class hkGeometryUtils {
  public:
    static void weldVertices(hkGeometry &meshGeometry, float threshold);
};
extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[], str_Triangle_material_type_not_supported[];
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;

extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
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
        void setupParameters(const hkAabb &domain) {
            scale.setSub(domain.m_max, domain.m_min);
            offset.load<4, HK_IO_SIMD_ALIGNED>(&domain.m_min(0));
            scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
        }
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

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig {
};
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;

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

        __forceinline void initialize(const hkcdStaticMeshTree *mesh) {
            m_sharedParms.offset.setZero();
            m_sharedParms.scale.setZero();
            m_packedParms.offset.setZero();
            m_packedParms.scale.setZero();
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = m_nodeSectionIndex = -1;
            m_sharedParms.setupParameters(m_mesh->m_domain);
        }
        __forceinline void setSection(int index) {
            if (index == m_sectionIndex && index == m_nodeSectionIndex)
                return;
            m_section = &m_mesh->m_sections[index];
            m_nodeSectionIndex = index;
            m_sectionIndex = index;
            m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
            m_sharedVerticesIndex =
                m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
            m_primitiveDataRuns =
                m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
            m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
            m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
            m_packedParms.load(m_section->m_codecParms);
            m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255);
        }
        unsigned getPrimitiveKey(int primitive, int triangle) const {
            return (unsigned(m_sectionIndex) << 8) | (primitive << 1) | triangle;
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
                const __m128i bits =
                    _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
                __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
                __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
                __m128i x = _mm_and_si128(bits, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
                out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                                   m_packedParms.scale.m_quad),
                                        m_packedParms.offset.m_quad);
            }
        }
        __forceinline int decodePrimitive(int index, hkVector4f *vertices) const {
            const Primitive &primitive = m_primitives[index];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            return 1 + (primitive.m_indices[2] != primitive.m_indices[3]);
        }
    };
    struct CustomGeometryConverter {
        virtual ~CustomGeometryConverter();
        virtual bool isPrimitiveEnabled(unsigned key) const;
        virtual void appendCustomPrimitiveToGeometry(const Decoder &decoder, int primitiveIndex,
                                                     hkGeometry &geometry) const;
    };
    enum TriangleMaterial { PRIMITIVE_DATA, PRIMITIVE_KEY };
    void convertToGeometry(int sectionIndex, hkGeometry &geometry, const CustomGeometryConverter &gc,
                           bool append, bool weld, TriangleMaterial tm) const;
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

static __forceinline const hknpCompressedMeshShapeTreeDataRun *
getPrimitiveData(const MeshTree::Decoder &decoder, int primitiveIndex) {
    const hknpCompressedMeshShapeTreeDataRun *runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun *run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun *current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

// src: PC_PDB_2019 0x1415e0bf0
template <> void MeshTree::convertToGeometry(int sectionIndex, hkGeometry &geometry,
                                             const CustomGeometryConverter &gc, bool append, bool weld,
                                             TriangleMaterial tm) const {
    if (!append)
        geometry.clear();

    Decoder decoder;
    decoder.initialize(this);
    decoder.setSection(sectionIndex);
    const int numPrimitives = decoder.m_section->m_primitives.m_data & 255;
    for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex) {
        const Primitive::Type type = decoder.m_primitives[primitiveIndex].getType();
        if (type == Primitive::CUSTOM) {
            if (gc.isPrimitiveEnabled((unsigned(decoder.m_sectionIndex) << 8) | (primitiveIndex << 1)))
                gc.appendCustomPrimitiveToGeometry(decoder, primitiveIndex, geometry);
        } else if (type != Primitive::INVALID) {
            hkVector4f vertices[4];
            const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
            const int numTriangles = decoder.decodePrimitive(primitiveIndex, vertices);
            const int baseIndex = geometry.m_vertices.getSize();
            bool addVertices = false;
            for (int i = 0; i < numTriangles; ++i) {
                const unsigned key = decoder.getPrimitiveKey(primitiveIndex, i);
                if (gc.isPrimitiveEnabled(key)) {
                    int materialValue = 0;
                    switch (tm) {
                    case PRIMITIVE_DATA:
                        materialValue = material;
                        break;
                    case PRIMITIVE_KEY:
                        materialValue = key;
                        break;
                    default: {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << str_Triangle_material_type_not_supported;
                        if (hkError::messageError(0xde9101f6, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 1303))
                            __debugbreak();
                        break;
                    }
                    }
                    geometry.m_triangles.expandOne().set(baseIndex, baseIndex + 1 + i, baseIndex + 2 + i,
                                                         materialValue);
                    addVertices = true;
                }
            }
            if (addVertices)
                geometry.m_vertices.append(vertices, numTriangles + 2);
        }
    }
    if (weld)
        hkGeometryUtils::weldVertices(geometry, 0.0f);
}
