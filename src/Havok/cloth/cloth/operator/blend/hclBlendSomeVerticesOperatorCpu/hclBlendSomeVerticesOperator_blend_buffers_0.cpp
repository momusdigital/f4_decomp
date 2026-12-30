#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

class hclBlendSomeVerticesOperator : public hclOperator {
  struct BlendEntry {
    hkUint16 m_vertexIndex;
    float m_blendWeight;
  };
  hkArray<BlendEntry> m_blendEntries;
  unsigned m_bufferIdx_A, m_bufferIdx_B, m_bufferIdx_C;
  hkBool m_blendNormals, m_blendTangents, m_blendBitangents;

protected:
  template <int Direction>
  __forceinline void
  _blend_vectors_simd(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                      hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                      hkUint8 strideC, const hkMatrix4f &cFromA,
                      const hkMatrix4f &cFromB) const;
  template <int Direction>
  __forceinline void
  _blend_vectors(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                 hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                 hkUint8 strideC, const hkMatrix4f &cFromA,
                 const hkMatrix4f &cFromB) const;

  template <int Direction>
  void _blend_buffers(const hclVectorBuffer &, const hclVectorBuffer &,
                      hclVectorBuffer &, const hkMatrix4f &,
                      const hkMatrix4f &) const;
};

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors_simd<0>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
    const hkArray<BlendEntry> &entries = m_blendEntries;
    const BlendEntry *data = entries.begin();
    hkUint16 idx =
        hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex;
    hkVector4f &dst =
        *reinterpret_cast<hkVector4f *>(outputBufC + idx * strideC);

    const hkVector4f srcA = *reinterpret_cast<const hkVector4f *>(
        inputBufA +
        hkUlong(
            hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex) *
            strideA);
    const hkVector4f srcB = *reinterpret_cast<const hkVector4f *>(
        inputBufB +
        hkUlong(
            hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex) *
            strideB);
    hkVector4f va, vb;
    cFromA.transformPosition(srcA, va);
    cFromB.transformPosition(srcB, vb);
    const float w = m_blendEntries[i].m_blendWeight;
    hkVector4f wa, wb;
    wa.setAll(w);
    wb.setAll(1.0f - w);
    dst.setMul(va, wa);
    dst.addMul(vb, wb);
  }
}

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors<0>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
    const BlendEntry *data = m_blendEntries.begin();
    hkUint16 idx =
        hkAddByteOffsetConst(data, i * sizeof(BlendEntry))->m_vertexIndex;
    const float *pa =
        reinterpret_cast<const float *>(inputBufA + idx * strideA);
    const float *pb =
        reinterpret_cast<const float *>(inputBufB + idx * strideB);
    float *pc = reinterpret_cast<float *>(outputBufC + idx * strideC);
    hkVector4f va, vb, ta, tb;
    va.set(pa[0], pa[1], pa[2], 0.0f);
    vb.set(pb[0], pb[1], pb[2], 0.0f);
    cFromA.transformPosition(va, ta);
    cFromB.transformPosition(vb, tb);
    const float w =
        hkAddByteOffsetConst(m_blendEntries.begin(), i * sizeof(BlendEntry))
            ->m_blendWeight;
    pc[0] = ta(0) * w + tb(0) * (1.0f - w);
    pc[1] = ta(1) * w + tb(1) * (1.0f - w);
    pc[2] = ta(2) * w + tb(2) * (1.0f - w);
  }
}

// src: PC_PDB_2019 0x141eb1110
template <>
void hclBlendSomeVerticesOperator::_blend_buffers<0>(
    const hclVectorBuffer &bufferA, const hclVectorBuffer &bufferB,
    hclVectorBuffer &bufferC, const hkMatrix4f &cFromA,
    const hkMatrix4f &cFromB) const {
  const hkUint8 *a = static_cast<const hkUint8 *>(bufferA.m_bufferStart);
  hkUint8 sa = bufferA.m_stride;
  const hkUint8 *b = static_cast<const hkUint8 *>(bufferB.m_bufferStart);
  hkUint8 sb = bufferB.m_stride;
  hkUint8 *c = static_cast<hkUint8 *>(bufferC.m_bufferStart);
  hkUint8 sc = bufferC.m_stride;
  if ((bufferA.m_flags & 1) && (bufferB.m_flags & 1) && (bufferC.m_flags & 1)) {
    _blend_vectors_simd<0>(a, b, c, sa, sb, sc, cFromA, cFromB);
  } else {
    _blend_vectors<0>(a, b, c, sa, sb, sc, cFromA, cFromB);
  }
}
