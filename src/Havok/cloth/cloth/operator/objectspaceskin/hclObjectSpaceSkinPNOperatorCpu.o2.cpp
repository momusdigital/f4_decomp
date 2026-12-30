// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141e90f60  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_FloatComponent {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void setTransformedPos(const class hkMatrix4f& a, const hkVector4f& b);
    __forceinline void setRotatedDir(const class hkMatrix4f& a, const hkVector4f& b);
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

__forceinline void hkVector4f::setTransformedPos(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_add_ps(_mm_mul_ps(b0, a.m_col0.m_quad), a.m_col3.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkVector4f::setRotatedDir(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_mul_ps(b0, a.m_col0.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

struct hkPackedVector3 {
    int16_t m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const {
        __m128i zero = _mm_setzero_si128();
        __m128i raw = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, raw);
        __m128 mantissa = _mm_cvtepi32_ps(unpacked);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, mantissa);
    }
};

struct hclVectorBuffer {
    char* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSObjectSpaceDeformer {

struct BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};

struct SIMDComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* p = m_vectorBuffer.m_bufferStart;
        size_t off = static_cast<size_t>(vertexIndex) * m_vectorBuffer.m_stride;
        *reinterpret_cast<__m128*>(p + off) = _mm_load_ps(reinterpret_cast<const float*>(&v));
    }
};

struct FloatComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* dst = m_vectorBuffer.m_bufferStart + vertexIndex * m_vectorBuffer.m_stride;
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(v.m_quad));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(v.m_quad, v.m_quad));
    }
};

struct IgnoreComponent {};

struct PackedBlockData {
    const hkPackedVector3* m_currentPacked;
    explicit PackedBlockData(const void* b) : m_currentPacked(static_cast<const hkPackedVector3*>(b)) {}
};

struct UnpackedBlockData {
    const hkVector4f* m_currentUnpacked;
    explicit UnpackedBlockData(const void* b) : m_currentUnpacked(static_cast<const hkVector4f*>(b)) {}
};

}  // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
public:
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };

    template <class BlockT, class BlockDataT, class PosAccess, class NormAccess, class TanAccess, class BiTanAccess>
    static void _objectSpaceDeformOneBlendBlock(
        const BlockT* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const PosAccess& positionAccess,
        const NormAccess& normalAccess,
        const TanAccess& tangentAccess,
        const BiTanAccess& biTangentAccess);
};

// src: PC_PDB_2019 0x141e90f60
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockPN,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const hclObjectSpaceDeformer::LocalBlockPN* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ) {
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    hclNSObjectSpaceDeformer::PackedBlockData data(currentBlendValues);
    const uint16_t* bonePtr = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i, ++data.m_currentPacked, ++bonePtr) {
        const hkMatrix4f& m = compositeMatrices[*bonePtr];
        hkVector4f lp;
        data.m_currentPacked[0].unpack(lp);
        hkVector4f ln;
        data.m_currentPacked[16].unpack(ln);
        hkVector4f wsPos;
        wsPos.setTransformedPos(m, lp);
        hkVector4f wsNorm;
        wsNorm.setRotatedDir(m, ln);
        uint16_t vertIdx = current1BlendBlock->m_vertexIndices[i];
        positionAccess.copy(vertIdx, wsPos);
        normalAccess.copy(vertIdx, wsNorm);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_FloatComponent

// @f4 0x141e912e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void setTransformedPos(const class hkMatrix4f& a, const hkVector4f& b);
    __forceinline void setRotatedDir(const class hkMatrix4f& a, const hkVector4f& b);
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

__forceinline void hkVector4f::setTransformedPos(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_add_ps(_mm_mul_ps(b0, a.m_col0.m_quad), a.m_col3.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkVector4f::setRotatedDir(const hkMatrix4f& a, const hkVector4f& b) {
    __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r0 = _mm_mul_ps(b0, a.m_col0.m_quad);
    __m128 r1 = _mm_mul_ps(b1, a.m_col1.m_quad);
    __m128 r2 = _mm_mul_ps(b2, a.m_col2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

struct hkPackedVector3 {
    int16_t m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const {
        __m128i zero = _mm_setzero_si128();
        __m128i raw = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, raw);
        __m128 mantissa = _mm_cvtepi32_ps(unpacked);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, mantissa);
    }
};

struct hclVectorBuffer {
    char* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSObjectSpaceDeformer {

struct BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};

struct SIMDComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* p = m_vectorBuffer.m_bufferStart;
        size_t off = static_cast<size_t>(vertexIndex) * m_vectorBuffer.m_stride;
        *reinterpret_cast<__m128*>(p + off) = _mm_load_ps(reinterpret_cast<const float*>(&v));
    }
};

struct FloatComponent : public BaseComponent {
    __forceinline void copy(uint16_t vertexIndex, const hkVector4f& v) const {
        char* dst = m_vectorBuffer.m_bufferStart + vertexIndex * m_vectorBuffer.m_stride;
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(v.m_quad));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(v.m_quad, v.m_quad));
    }
};

struct IgnoreComponent {};

struct PackedBlockData {
    const hkPackedVector3* m_currentPacked;
    explicit PackedBlockData(const void* b) : m_currentPacked(static_cast<const hkPackedVector3*>(b)) {}
};

struct UnpackedBlockData {
    const hkVector4f* m_currentUnpacked;
    explicit UnpackedBlockData(const void* b) : m_currentUnpacked(static_cast<const hkVector4f*>(b)) {}
};

}  // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
public:
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };

    template <class BlockT, class BlockDataT, class PosAccess, class NormAccess, class TanAccess, class BiTanAccess>
    static void _objectSpaceDeformOneBlendBlock(
        const BlockT* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const PosAccess& positionAccess,
        const NormAccess& normalAccess,
        const TanAccess& tangentAccess,
        const BiTanAccess& biTangentAccess);
};

// src: PC_PDB_2019 0x141e912e0
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ,
    const hclNSObjectSpaceDeformer::IgnoreComponent& ) {
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    hclNSObjectSpaceDeformer::UnpackedBlockData data(currentBlendValues);
    const uint16_t* bonePtr = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i, ++data.m_currentUnpacked, ++bonePtr) {
        const hkMatrix4f& m = compositeMatrices[*bonePtr];
        hkVector4f lp = data.m_currentUnpacked[0];
        hkVector4f ln = data.m_currentUnpacked[16];
        hkVector4f wsPos;
        wsPos.setTransformedPos(m, lp);
        hkVector4f wsNorm;
        wsNorm.setRotatedDir(m, ln);
        uint16_t vertIdx = current1BlendBlock->m_vertexIndices[i];
        positionAccess.copy(vertIdx, wsPos);
        normalAccess.copy(vertIdx, wsNorm);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent
