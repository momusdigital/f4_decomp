// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hkTimerCommand.h"
#include "types/hclVectorBuffer.h"
#include "types/hclTransformSet.h"

// @f4 0x141e60060  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:22
extern "C" {
    extern void* hclBoneSpaceSkinPOperator_vftable[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclBoneSpaceSkinPOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x12) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Skin Operator (P)");
}

// @f4 0x141e60190  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:32
class hclBoneSpaceSkinPOperator;

unsigned int hclBoneSpaceSkinPOperator_spuElfsSupported(const hclBoneSpaceSkinPOperator*)
{
    return 0x1u;
}

// @f4 0x141e601a0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:37
unsigned char* hclBoneSpaceSkinPOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141e601b0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:75
namespace ns_hclBoneSpaceSkinPOperator_getBufferUsage {
void hclBoneSpaceDeformer_flagVerticesWritten(void* target, void* arg, uint32_t count, uint32_t flags);

class hclBoneSpaceSkinPOperator
{
public:
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void notifyPreExecution();
    virtual void getBufferUsage(void* arg);

    char pad08[0x28];
    uint32_t count;         // 0x30
    char pad34[4];
    char data[1];           // 0x38
};

void hclBoneSpaceSkinPOperator::getBufferUsage(void* tracker)
{
    hclBoneSpaceDeformer_flagVerticesWritten(data, tracker, count, 0);
}
}   // namespace ns_hclBoneSpaceSkinPOperator_getBufferUsage

// @f4 0x141e601d0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPOperatorCpu.cpp:42
namespace ns_hclBoneSpaceSkinPOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_pad;
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    void setTimer(const char* name) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* cmd = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            cmd->m_commandAndMonitor = name;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
};

class hclBoneSpaceDeformer {
public:
    struct LocalBlockP;
    struct LocalBlockUnpackedP;
};

namespace hclNSBoneSpaceDeformer {
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}



class hclBuffer {
public:
    uint8_t pad00[0x10];
    hclVectorBuffer m_positions;
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclBoneSpaceSkinOperator {
protected:
    template <class BlockType, class BlockData, class PosComp, class NormComp, class TangComp, class BiTangComp>
    void _executeCpu(const BlockType* blocks, const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;

    uint8_t pad00[0x90];
};

class hclBoneSpaceSkinPOperator : public hclBoneSpaceSkinOperator {
public:
    void executeCpu(const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141e601d0
void hclBoneSpaceSkinPOperator::executeCpu(const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const {
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    stream->setTimer("TtBone-Space Skin (P)");

    if (m_localPs.m_size > 0) {
        if (bufferOut.m_positions.m_flags & 1) {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockP,
                hclNSBoneSpaceDeformer::PackedBlockData,
                hclNSBoneSpaceDeformer::SIMDComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localPs.m_data, transformSetIn, bufferOut);
        } else {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockP,
                hclNSBoneSpaceDeformer::PackedBlockData,
                hclNSBoneSpaceDeformer::FloatComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localPs.m_data, transformSetIn, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & 1) {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockUnpackedP,
                hclNSBoneSpaceDeformer::UnpackedBlockData,
                hclNSBoneSpaceDeformer::SIMDComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localUnpackedPs.m_data, transformSetIn, bufferOut);
        } else {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockUnpackedP,
                hclNSBoneSpaceDeformer::UnpackedBlockData,
                hclNSBoneSpaceDeformer::FloatComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localUnpackedPs.m_data, transformSetIn, bufferOut);
        }
    }

    stream->setTimer("Et");
}
}   // namespace ns_hclBoneSpaceSkinPOperator_executeCpu

// @f4 0x141e60350  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
struct Output {
    char* data;                 // 0x00
    char pad08[4];
    uint8_t stride;             // 0x0c
};

// Skins four vertices: each blends four weighted 4x4 matrices and stores the xyz result.
void hclBoneSpaceDeformer_boneSpaceDeformBlock_FloatComponent_FourBlendEntryBlock(const __m128* input, const uint16_t* indices, const __m128* palette, Output** output)
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* matrixIndex = indices + 4;
    for (int vertex = 0; vertex < 4; ++vertex) {
        __m128 sum = _mm_setzero_ps();
        uint32_t outIndex = indices[vertex];
        for (int bone = 0; bone < 4; ++bone, ++input, ++matrixIndex) {
            const __m128* m = palette + (uint64_t)*matrixIndex * 4;
            __m128 v = *input;
            __m128 t = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1]), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0]));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m[2]));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m[3]));
            sum = _mm_add_ps(sum, t);
        }
        Output* out = *output;
        float* dst = (float*)(out->data + outIndex * out->stride);
        _mm_store_sd((double*)dst, _mm_castps_pd(sum));
        _mm_store_ss(dst + 2, _mm_movehl_ps(sum, sum));
    }
}

// @f4 0x141e60410  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_hclBoneSpaceSkinPOperatorCpu {
struct hkMatrix4f {
    __m128 col[4];
};

struct ThreeBlendEntryBlock {
    uint16_t outIdx[5];
    uint16_t matIdx[15];
};

struct hclVectorBuffer {
    uint8_t* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
};

struct FloatComponent {
    hclVectorBuffer* buf;
};

void hclBoneSpaceDeformer_boneSpaceDeformBlock_FloatComponent_ThreeBlendEntryBlock(const __m128* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock, const hkMatrix4f* compositeMatrices, FloatComponent* positionAccess)
{
    _mm_prefetch((const char*)currentBlendBlock, _MM_HINT_NTA);
    const uint16_t* matIdx = currentBlendBlock->matIdx;
    for (int i = 0; i < 5; ++i)
    {
        __m128 acc = _mm_setzero_ps();
        uint32_t dstIdx = currentBlendBlock->outIdx[i];
        for (int j = 0; j < 3; ++j)
        {
            const hkMatrix4f& m = compositeMatrices[*matIdx];
            __m128 v = *currentBlendValues++;
            acc = _mm_add_ps(acc,
                _mm_add_ps(
                    _mm_add_ps(
                        _mm_add_ps(
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.col[1]),
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.col[0])),
                        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.col[2])),
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.col[3])));
            ++matIdx;
        }
        hclVectorBuffer* buf = positionAccess->buf;
        uint8_t* dst = buf->m_bufferStart + dstIdx * buf->m_stride;
        _mm_store_sd((double*)dst, _mm_castps_pd(acc));
        _mm_store_ss((float*)(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_hclBoneSpaceSkinPOperatorCpu

// @f4 0x141e604d0  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent_TwoBlendEntryBlock {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct PackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockP {
        __m128 m_v[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];

    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockP* currentBlendValues,
        const TwoBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e604d0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 8; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 2; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent_TwoBlendEntryBlock

// @f4 0x141e60590  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_FourBlendEntryBlock {
struct hkMatrix4f {
    __m128 r0, r1, r2, r3;
};

struct Buffer {
    char* data;                 // 0x00
    char pad08[4];
    uint8_t stride;             // 0x0c
};

void hclBoneSpaceDeformer_boneSpaceDeformBlock_SIMDComponent_FourBlendEntryBlock(const __m128* currentBlendValues, const uint16_t* currentBlendBlock, const hkMatrix4f* compositeMatrices, Buffer** positionAccess)
{
    _mm_prefetch((const char*)currentBlendBlock, _MM_HINT_NTA);
    const uint16_t* matIndex = currentBlendBlock + 4;
    for (int64_t i = 0; i < 4; ++i)
    {
        uint32_t vertex = currentBlendBlock[i];
        __m128 acc = _mm_setzero_ps();
        for (int64_t j = 4; j != 0; --j)
        {
            const hkMatrix4f& m = compositeMatrices[*matIndex];
            __m128 v = *currentBlendValues++;
            ++matIndex;
            __m128 t = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.r1);
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.r0));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.r2));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.r3));
            acc = _mm_add_ps(acc, t);
        }
        Buffer* b = *positionAccess;
        *(__m128*)(b->data + b->stride * vertex) = acc;
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_FourBlendEntryBlock

// @f4 0x141e60650  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_ThreeBlendEntryBlock {
struct Buffer
{
    char* data;             // 0x00
    char pad08[4];
    uint8_t stride;         // 0x0c
};

void hclBoneSpaceDeformer_boneSpaceDeformBlock_SIMDComponent_ThreeBlendEntryBlock(const __m128* currentBlendValues, const uint16_t* currentBlendBlock, const __m128* compositeMatrices, Buffer** positionAccess) throw()
{
    _mm_prefetch((const char*)currentBlendBlock, _MM_HINT_NTA);
    const uint16_t* bones = currentBlendBlock + 5;
    for (int64_t i = 0; i < 5; ++i) {
        uint32_t slot = currentBlendBlock[i];
        __m128 sum = _mm_setzero_ps();
        for (int64_t j = 0; j < 3; ++j) {
            const __m128* m = compositeMatrices + (uint64_t)*bones * 4;
            __m128 w = *currentBlendValues++;
            ++bones;
            __m128 r = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), m[1]);
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0), m[0]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), m[2]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0xff), m[3]));
            sum = _mm_add_ps(sum, r);
        }
        Buffer* b = *positionAccess;
        *(__m128*)(b->data + b->stride * slot) = sum;
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_ThreeBlendEntryBlock

// @f4 0x141e60710  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_TwoBlendEntryBlock {
struct hkMatrix4f {
    __m128 col[4];
};

struct TwoBlendEntryBlock {
    uint16_t outIdx[8];
    uint16_t matIdx[16];
};

struct hclVectorBuffer {
    uint8_t* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
};

struct SIMDComponent {
    hclVectorBuffer* buf;
};

void hclBoneSpaceDeformer_boneSpaceDeformBlock_TwoBlendEntryBlock(const __m128* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock, const hkMatrix4f* compositeMatrices, SIMDComponent* positionAccess)
{
    _mm_prefetch((const char*)currentBlendBlock, _MM_HINT_NTA);
    const uint16_t* matIdx = currentBlendBlock->matIdx;
    for (int i = 0; i < 8; ++i)
    {
        __m128 acc = _mm_setzero_ps();
        uint32_t dstIdx = currentBlendBlock->outIdx[i];
        for (int j = 0; j < 2; ++j)
        {
            const hkMatrix4f& m = compositeMatrices[*matIdx];
            __m128 v = *currentBlendValues++;
            acc = _mm_add_ps(acc,
                _mm_add_ps(
                    _mm_add_ps(
                        _mm_add_ps(
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.col[1]),
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.col[0])),
                        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.col[2])),
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.col[3])));
            ++matIdx;
        }
        hclVectorBuffer* buf = positionAccess->buf;
        *(__m128*)(buf->m_bufferStart + dstIdx * buf->m_stride) = acc;
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent_TwoBlendEntryBlock

// @f4 0x141e607d0  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct UnpackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockUnpackedP {
        __m128 m_v[16];
    };
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockUnpackedP* currentBlendValues,
        const FourBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e607d0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const FourBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 4; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 4; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu

// @f4 0x141e60890  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_2 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct PackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockP {
        __m128 m_v[15];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockP* currentBlendValues,
        const ThreeBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e60890
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock
>(
    const LocalBlockP* currentBlendValues,
    const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 5; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 3; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_2

// @f4 0x141e60950  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_3 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct UnpackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockUnpackedP {
        __m128 m_v[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];

    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockUnpackedP* currentBlendValues,
        const TwoBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e60950
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 8; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 2; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_3

// @f4 0x141e60a10  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_4 {
struct hkMatrix4f
{
    __m128 column[4];
};

struct VertexBuffer
{
    char* data;                 // 0x00
    char pad08[0x4];
    uint8_t stride;             // 0x0C
};

// Blends four vertices, each from four weighted bone transforms, and writes them to the buffer
// (Havok skinning: vertex indices first, then four bone indices per vertex).
void hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedP(const __m128* currentBlendValues, const uint16_t* currentBlendBlock, const hkMatrix4f* compositeMatrices, VertexBuffer** positionAccess)
{
    _mm_prefetch((const char*)currentBlendBlock, _MM_HINT_NTA);
    const uint16_t* boneIndex = currentBlendBlock + 4;
    for (__int64 i = 0; i < 4; ++i)
    {
        uint32_t vertex = currentBlendBlock[i];
        __m128 sum = _mm_setzero_ps();
        for (__int64 j = 4; j; --j)
        {
            const __m128& v = *currentBlendValues;
            const hkMatrix4f& m = compositeMatrices[*boneIndex];
            __m128 r = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.column[1]), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.column[0]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.column[2]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.column[3]));
            sum = _mm_add_ps(sum, r);
            ++currentBlendValues;
            ++boneIndex;
        }
        VertexBuffer* buffer = *positionAccess;
        *(__m128*)(buffer->data + buffer->stride * vertex) = sum;
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_4

// @f4 0x141e60ad0  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_5 {


struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct SIMDComponent : public BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;

    __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
    {
        __m128* p = reinterpret_cast<__m128*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                              m_vectorBuffer.m_stride * vertexIndex);
        *p = v.m_quad;
    }
};
struct IgnoreComponent : public BaseComponent {};
struct UnpackedBlockData {};
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const A* currentBlendValues,
        const G* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const C& positionAccess,
        const D& normalAccess,
        const E& tangentAccess,
        const F& biTangentAccess);
};

// src: PC_PDB_2019 0x141e60ad0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f* pos = currentBlendValues->m_localPosition;
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    for (int64_t v = 0; v < 5; v++) {
        uint32_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f accP; accP.setZero();
        for (int32_t k = 0; k < 3; k++) {
            hkVector4f rp; compositeMatrices[*bones].multiplyVector(*pos, rp);
            accP.add(rp);
            pos++;
            bones++;
        }
        positionAccess.store(vertexIndex, accP);
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_5

// @f4 0x141e60b90  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:277
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_6 {


struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct SIMDComponent : public BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;

    __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
    {
        __m128* p = reinterpret_cast<__m128*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                              m_vectorBuffer.m_stride * vertexIndex);
        *p = v.m_quad;
    }
};
struct IgnoreComponent : public BaseComponent {};
struct UnpackedBlockData {};
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const A* currentBlendValues,
        const G* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const C& positionAccess,
        const D& normalAccess,
        const E& tangentAccess,
        const F& biTangentAccess);
};

// src: PC_PDB_2019 0x141e60b90
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f* pos = currentBlendValues->m_localPosition;
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    for (int64_t v = 0; v < 8; v++) {
        uint32_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f accP; accP.setZero();
        for (int32_t k = 0; k < 2; k++) {
            hkVector4f rp; compositeMatrices[*bones].multiplyVector(*pos, rp);
            accP.add(rp);
            pos++;
            bones++;
        }
        positionAccess.store(vertexIndex, accP);
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPOperatorCpu_6

// @f4 0x141e60c50  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformercpu.cxx:18
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};


class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};


class hclBuffer {
public:
    uint8_t unk00[0x10];             // hkReferencedObject
    hclVectorBuffer m_positions;     // +0x10
};

namespace hclNSBoneSpaceDeformer {
    struct PackedBlockData;

    struct BaseComponent {
    };

    // Writes the xyz of a blended vector into a float3 vertex buffer.
    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit FloatComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct IgnoreComponent {
    };
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    void _boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                             const hclBuffer& bufferOut) const;

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;    // +0x00
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;  // +0x10
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;      // +0x20
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;      // +0x30
    hkArray<uint8_t> m_controlBytes;                    // +0x40
    uint16_t m_startVertexIndex;                        // +0x50
    uint16_t m_endVertexIndex;                          // +0x52
    uint16_t m_batchSizeSpu;                            // +0x54
    bool m_partialWrite;                                // +0x56
};

extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

static __forceinline void Prefetch256(const void* p)
{
    const char* q = static_cast<const char*>(p);
    Prefetch128(q);
    Prefetch128(q + 64);
    Prefetch128(q + 128);
    Prefetch128(q + 192);
}

// src: PC_PDB_2019 0x141e60c50
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                                               const hclBuffer& bufferOut) const
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtBone Space Deformer");

    POS positions(bufferOut.m_positions);

    const FourBlendEntryBlock* four = m_fourBlendEntries.m_data;
    const ThreeBlendEntryBlock* three = m_threeBlendEntries.m_data;
    const TwoBlendEntryBlock* two = m_twoBlendEntries.m_data;
    const OneBlendEntryBlock* one = m_oneBlendEntries.m_data;
    const uint8_t* control = m_controlBytes.m_data;
    int32_t numBlocks = m_controlBytes.m_size;

    for (int32_t b = 0; b < numBlocks; b++) {
        Prefetch256(currentBlendValues + 1);
        switch (*control) {
        case 0: {
            Prefetch128(four);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = four->m_boneIndices;
            for (int64_t v = 0; v < 4; v++) {
                uint32_t vertexIndex = four->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 4; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            four++;
            Prefetch256(four);
            break;
        }
        case 1: {
            Prefetch128(three);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = three->m_boneIndices;
            for (int64_t v = 0; v < 5; v++) {
                uint32_t vertexIndex = three->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 3; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            three++;
            Prefetch256(three);
            break;
        }
        case 2: {
            Prefetch128(two);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = two->m_boneIndices;
            for (int64_t v = 0; v < 8; v++) {
                uint32_t vertexIndex = two->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 2; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            two++;
            Prefetch256(two);
            break;
        }
        case 3: {
            Prefetch128(one);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = one->m_boneIndices;
            for (int64_t v = 0; v < 16; v++) {
                uint32_t vertexIndex = one->m_vertexIndices[v];
                hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                positions.store(vertexIndex, t);
                in++;
                bones++;
            }
            currentBlendValues++;
            one++;
            Prefetch256(one);
            break;
        }
        }
        control++;
    }

    TimerCommand(stream, str_Et);
}

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockP,
                                                        hclNSBoneSpaceDeformer::PackedBlockData,
                                                        hclNSBoneSpaceDeformer::FloatComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent

// @f4 0x141e610f0  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformercpu.cxx:18
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};


class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};


class hclBuffer {
public:
    uint8_t unk00[0x10];             // hkReferencedObject
    hclVectorBuffer m_positions;     // +0x10
};

namespace hclNSBoneSpaceDeformer {
    struct PackedBlockData;

    struct BaseComponent {
    };

    // Writes a blended vector into an aligned hkVector4f vertex buffer.
    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            hkVector4f* p = reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                          vertexIndex * m_vectorBuffer.m_stride);
            *p = v;
        }
    };

    struct IgnoreComponent {
    };
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    void _boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                             const hclBuffer& bufferOut) const;

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;    // +0x00
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;  // +0x10
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;      // +0x20
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;      // +0x30
    hkArray<uint8_t> m_controlBytes;                    // +0x40
    uint16_t m_startVertexIndex;                        // +0x50
    uint16_t m_endVertexIndex;                          // +0x52
    uint16_t m_batchSizeSpu;                            // +0x54
    bool m_partialWrite;                                // +0x56
};

extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

static __forceinline void Prefetch256(const void* p)
{
    const char* q = static_cast<const char*>(p);
    Prefetch128(q);
    Prefetch128(q + 64);
    Prefetch128(q + 128);
    Prefetch128(q + 192);
}

// src: PC_PDB_2019 0x141e610f0
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                                               const hclBuffer& bufferOut) const
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtBone Space Deformer");

    POS positions(bufferOut.m_positions);

    const FourBlendEntryBlock* four = m_fourBlendEntries.m_data;
    const ThreeBlendEntryBlock* three = m_threeBlendEntries.m_data;
    const TwoBlendEntryBlock* two = m_twoBlendEntries.m_data;
    const OneBlendEntryBlock* one = m_oneBlendEntries.m_data;
    const uint8_t* control = m_controlBytes.m_data;
    int32_t numBlocks = m_controlBytes.m_size;

    for (int32_t b = 0; b < numBlocks; b++) {
        Prefetch256(currentBlendValues + 1);
        switch (*control) {
        case 0: {
            Prefetch128(four);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = four->m_boneIndices;
            for (int64_t v = 0; v < 4; v++) {
                uint32_t vertexIndex = four->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 4; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            four++;
            Prefetch256(four);
            break;
        }
        case 1: {
            Prefetch128(three);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = three->m_boneIndices;
            for (int64_t v = 0; v < 5; v++) {
                uint32_t vertexIndex = three->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 3; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            three++;
            Prefetch256(three);
            break;
        }
        case 2: {
            Prefetch128(two);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = two->m_boneIndices;
            for (int64_t v = 0; v < 8; v++) {
                uint32_t vertexIndex = two->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 2; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            two++;
            Prefetch256(two);
            break;
        }
        case 3: {
            Prefetch128(one);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = one->m_boneIndices;
            for (int64_t v = 0; v < 16; v++) {
                uint32_t vertexIndex = one->m_vertexIndices[v];
                hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                positions.store(vertexIndex, t);
                in++;
                bones++;
            }
            currentBlendValues++;
            one++;
            Prefetch256(one);
            break;
        }
        }
        control++;
    }

    TimerCommand(stream, str_Et);
}

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockP,
                                                        hclNSBoneSpaceDeformer::PackedBlockData,
                                                        hclNSBoneSpaceDeformer::SIMDComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e61560  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformercpu.cxx:18
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};


class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};


class hclBuffer {
public:
    uint8_t unk00[0x10];             // hkReferencedObject
    hclVectorBuffer m_positions;     // +0x10
};

namespace hclNSBoneSpaceDeformer {
    struct UnpackedBlockData;

    struct BaseComponent {
    };

    // Writes the xyz of a blended vector into a float3 vertex buffer.
    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit FloatComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct IgnoreComponent {
    };
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    void _boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                             const hclBuffer& bufferOut) const;

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;    // +0x00
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;  // +0x10
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;      // +0x20
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;      // +0x30
    hkArray<uint8_t> m_controlBytes;                    // +0x40
    uint16_t m_startVertexIndex;                        // +0x50
    uint16_t m_endVertexIndex;                          // +0x52
    uint16_t m_batchSizeSpu;                            // +0x54
    bool m_partialWrite;                                // +0x56
};

extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

static __forceinline void Prefetch256(const void* p)
{
    const char* q = static_cast<const char*>(p);
    Prefetch128(q);
    Prefetch128(q + 64);
    Prefetch128(q + 128);
    Prefetch128(q + 192);
}

// src: PC_PDB_2019 0x141e61560
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                                               const hclBuffer& bufferOut) const
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtBone Space Deformer");

    POS positions(bufferOut.m_positions);

    const FourBlendEntryBlock* four = m_fourBlendEntries.m_data;
    const ThreeBlendEntryBlock* three = m_threeBlendEntries.m_data;
    const TwoBlendEntryBlock* two = m_twoBlendEntries.m_data;
    const OneBlendEntryBlock* one = m_oneBlendEntries.m_data;
    const uint8_t* control = m_controlBytes.m_data;
    int32_t numBlocks = m_controlBytes.m_size;

    for (int32_t b = 0; b < numBlocks; b++) {
        Prefetch256(currentBlendValues + 1);
        switch (*control) {
        case 0: {
            Prefetch128(four);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = four->m_boneIndices;
            for (int64_t v = 0; v < 4; v++) {
                uint32_t vertexIndex = four->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 4; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            four++;
            Prefetch256(four);
            break;
        }
        case 1: {
            Prefetch128(three);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = three->m_boneIndices;
            for (int64_t v = 0; v < 5; v++) {
                uint32_t vertexIndex = three->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 3; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            three++;
            Prefetch256(three);
            break;
        }
        case 2: {
            Prefetch128(two);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = two->m_boneIndices;
            for (int64_t v = 0; v < 8; v++) {
                uint32_t vertexIndex = two->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 2; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            two++;
            Prefetch256(two);
            break;
        }
        case 3: {
            Prefetch128(one);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = one->m_boneIndices;
            for (int64_t v = 0; v < 16; v++) {
                uint32_t vertexIndex = one->m_vertexIndices[v];
                hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                positions.store(vertexIndex, t);
                in++;
                bones++;
            }
            currentBlendValues++;
            one++;
            Prefetch256(one);
            break;
        }
        }
        control++;
    }

    TimerCommand(stream, str_Et);
}

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP,
                                                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                                                        hclNSBoneSpaceDeformer::FloatComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent

// @f4 0x141e61a00  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformercpu.cxx:18
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};


class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};


class hclBuffer {
public:
    uint8_t unk00[0x10];             // hkReferencedObject
    hclVectorBuffer m_positions;     // +0x10
};

namespace hclNSBoneSpaceDeformer {
    struct UnpackedBlockData;

    struct BaseComponent {
    };

    // Writes a blended vector into an aligned hkVector4f vertex buffer.
    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            hkVector4f* p = reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                          vertexIndex * m_vectorBuffer.m_stride);
            *p = v;
        }
    };

    struct IgnoreComponent {
    };
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    void _boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                             const hclBuffer& bufferOut) const;

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;    // +0x00
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;  // +0x10
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;      // +0x20
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;      // +0x30
    hkArray<uint8_t> m_controlBytes;                    // +0x40
    uint16_t m_startVertexIndex;                        // +0x50
    uint16_t m_endVertexIndex;                          // +0x52
    uint16_t m_batchSizeSpu;                            // +0x54
    bool m_partialWrite;                                // +0x56
};

extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

static __forceinline void Prefetch256(const void* p)
{
    const char* q = static_cast<const char*>(p);
    Prefetch128(q);
    Prefetch128(q + 64);
    Prefetch128(q + 128);
    Prefetch128(q + 192);
}

// src: PC_PDB_2019 0x141e61a00
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                                               const hclBuffer& bufferOut) const
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtBone Space Deformer");

    POS positions(bufferOut.m_positions);

    const FourBlendEntryBlock* four = m_fourBlendEntries.m_data;
    const ThreeBlendEntryBlock* three = m_threeBlendEntries.m_data;
    const TwoBlendEntryBlock* two = m_twoBlendEntries.m_data;
    const OneBlendEntryBlock* one = m_oneBlendEntries.m_data;
    const uint8_t* control = m_controlBytes.m_data;
    int32_t numBlocks = m_controlBytes.m_size;

    for (int32_t b = 0; b < numBlocks; b++) {
        Prefetch256(currentBlendValues + 1);
        switch (*control) {
        case 0: {
            Prefetch128(four);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = four->m_boneIndices;
            for (int64_t v = 0; v < 4; v++) {
                uint32_t vertexIndex = four->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 4; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            four++;
            Prefetch256(four);
            break;
        }
        case 1: {
            Prefetch128(three);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = three->m_boneIndices;
            for (int64_t v = 0; v < 5; v++) {
                uint32_t vertexIndex = three->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 3; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            three++;
            Prefetch256(three);
            break;
        }
        case 2: {
            Prefetch128(two);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = two->m_boneIndices;
            for (int64_t v = 0; v < 8; v++) {
                uint32_t vertexIndex = two->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 2; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            two++;
            Prefetch256(two);
            break;
        }
        case 3: {
            Prefetch128(one);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = one->m_boneIndices;
            for (int64_t v = 0; v < 16; v++) {
                uint32_t vertexIndex = one->m_vertexIndices[v];
                hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                positions.store(vertexIndex, t);
                in++;
                bones++;
            }
            currentBlendValues++;
            one++;
            Prefetch256(one);
            break;
        }
        }
        control++;
    }

    TimerCommand(stream, str_Et);
}

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP,
                                                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                                                        hclNSBoneSpaceDeformer::SIMDComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent

// @f4 0x141e61e70  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:349
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockP_PackedBlockData_FloatComponent {





static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e61e70
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM&,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        positionAccess.store(vertexIndex, pOut);
        localPos++;
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockP_PackedBlockData_FloatComponent

// @f4 0x141e61f10  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockP_PackedBlockData_SIMDComponent {
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace hclNSBoneSpaceDeformer {
    struct BaseComponent {};
    struct SIMDComponent : BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
    };
    struct IgnoreComponent {};
    struct PackedBlockData;
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct OneBlendEntryBlock {
        unsigned short m_vertexIndices[16];
        unsigned short m_boneIndices[16];
    };

    template<class Local, class Packed, class Position, class Normal, class Tangent, class Bitangent>
    static void _boneSpaceDeformOneBlendBlock(const Local*, const OneBlendEntryBlock*,
        const hkMatrix4f*, const Position&, const Normal&, const Tangent&, const Bitangent&);
};

using namespace hclNSBoneSpaceDeformer;

// src: PC_PDB_2019 0x141e61f10
template<>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<hclBoneSpaceDeformer::LocalBlockP,
    PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent, IgnoreComponent>(
    const LocalBlockP* currentBlendValues, const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent&, const IgnoreComponent&, const IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    const hkVector4f* localPosition = currentBlendValues->m_localPosition;
    const unsigned short* boneIndex = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i) {
        unsigned vertexIndex = current1BlendBlock->m_vertexIndices[i];
        const hkMatrix4f& matrix = compositeMatrices[*boneIndex];
        hkVector4f result;
        matrix.multiplyVector(*localPosition, result);
        ++localPosition;
        ++boneIndex;
        const hclVectorBuffer& buffer = positionAccess.m_vectorBuffer;
        unsigned char* base = static_cast<unsigned char*>(buffer.m_bufferStart);
        *reinterpret_cast<hkVector4f*>(base + vertexIndex * buffer.m_stride) = result;
    }
}

}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockP_PackedBlockData_SIMDComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e61fa0  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:349
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent {
struct VertexBuffer {
    char* base;
    char pad[4];
    uint8_t stride;
};

void hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock(const __m128* currentBlendValues, const uint16_t* current1BlendBlock, const __m128* compositeMatrices, VertexBuffer** positionAccess)
{
    _mm_prefetch((const char*)current1BlendBlock, _MM_HINT_NTA);
    const uint16_t* bones = current1BlendBlock + 16;
    for (int64_t i = 0; i < 16; ++i) {
        __m128 v = *currentBlendValues++;
        const __m128* m = compositeMatrices + (uint64_t)*bones++ * 4;
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m[3]);
        __m128 r = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
        VertexBuffer* vb = *positionAccess;
        char* dst = vb->base + (uint32_t)vb->stride * current1BlendBlock[i];
        _mm_store_sd((double*)dst, _mm_castps_pd(r));
        _mm_store_ss((float*)(dst + 8), _mm_movehl_ps(r, r));
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent

// @f4 0x141e62040  Havok/cloth/cloth/operator/deformer/bonespacedeformer/hclBoneSpaceDeformer.cxx:349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent {
#define HK_DISABLE_MATH_CONSTRUCTORS
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace hclNSBoneSpaceDeformer {
    struct BaseComponent {};
    struct SIMDComponent : BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
    };
    struct IgnoreComponent {};
    struct PackedBlockData;
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct OneBlendEntryBlock {
        unsigned short m_vertexIndices[16];
        unsigned short m_boneIndices[16];
    };

    template<class Local, class Packed, class Position, class Normal, class Tangent, class Bitangent>
    static void boneSpaceDeformOneBlendBlock(const Local*, const OneBlendEntryBlock*,
        const hkMatrix4f*, const Position&, const Normal&, const Tangent&, const Bitangent&);
};

using namespace hclNSBoneSpaceDeformer;

// src: PC_PDB_2019 0x141e62040
template<>
void hclBoneSpaceDeformer::boneSpaceDeformOneBlendBlock<hclBoneSpaceDeformer::LocalBlockP,
    PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent, IgnoreComponent>(
    const LocalBlockP* currentBlendValues, const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent&, const IgnoreComponent&, const IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    const hkVector4f* localPosition = currentBlendValues->m_localPosition;
    const unsigned short* boneIndex = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i) {
        unsigned vertexIndex = current1BlendBlock->m_vertexIndices[i];
        const hkMatrix4f& matrix = compositeMatrices[*boneIndex];
        hkVector4f result;
        matrix.multiplyVector(*localPosition, result);
        ++localPosition;
        ++boneIndex;
        const hclVectorBuffer& buffer = positionAccess.m_vectorBuffer;
        unsigned char* base = static_cast<unsigned char*>(buffer.m_bufferStart);
        *reinterpret_cast<hkVector4f*>(base + vertexIndex * buffer.m_stride) = result;
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e620d0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cxx:18
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void transformDirection(const hkVector4f& directionIn, hkVector4f& directionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(directionIn);
        hkVector4f yb; yb.setBroadcast<1>(directionIn);
        hkVector4f zb; zb.setBroadcast<2>(directionIn);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4f& positionIn, hkVector4f& positionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(positionIn);
        hkVector4f yb; yb.setBroadcast<1>(positionIn);
        hkVector4f zb; zb.setBroadcast<2>(positionIn);
        hkVector4f t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4f& a, const hkMatrix4f& b)
    {
        hkVector4f col0; a.transformDirection(b.m_col0, col0);
        hkVector4f col1; a.transformDirection(b.m_col1, col1);
        hkVector4f col2; a.transformDirection(b.m_col2, col2);
        hkVector4f col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclTransformSet {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4f> m_matrices;   // +0x10
};

struct hclBuffer {
    uint8_t unk00[0xc0];
    hkMatrix4f m_meshFromWorld;           // +0xc0
};

struct hclBoneSpaceSkinOperator {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent(void* consumer, void* context, hkMatrix4f* matrices, hclBuffer* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent(hclBoneSpaceSkinOperator* self, void* currentBlendValues, hclTransformSet* transformSetIn, hclBuffer* bufferOut)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = transformSetIn->m_matrices.m_size;
    }

    hkMatrix4f* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4f*>(cur);
        } else {
            matrices = static_cast<hkMatrix4f*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4f* src = transformSetIn->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent(self->m_consumer, currentBlendValues, matrices, bufferOut);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4f)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_FloatComponent_IgnoreComponent

// @f4 0x141e624f0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cxx:18
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void transformDirection(const hkVector4f& directionIn, hkVector4f& directionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(directionIn);
        hkVector4f yb; yb.setBroadcast<1>(directionIn);
        hkVector4f zb; zb.setBroadcast<2>(directionIn);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4f& positionIn, hkVector4f& positionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(positionIn);
        hkVector4f yb; yb.setBroadcast<1>(positionIn);
        hkVector4f zb; zb.setBroadcast<2>(positionIn);
        hkVector4f t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4f& a, const hkMatrix4f& b)
    {
        hkVector4f col0; a.transformDirection(b.m_col0, col0);
        hkVector4f col1; a.transformDirection(b.m_col1, col1);
        hkVector4f col2; a.transformDirection(b.m_col2, col2);
        hkVector4f col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclTransformSet {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4f> m_matrices;   // +0x10
};

struct hclBuffer {
    uint8_t unk00[0xc0];
    hkMatrix4f m_meshFromWorld;           // +0xc0
};

struct hclBoneSpaceSkinOperator {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent(void* consumer, void* context, hkMatrix4f* matrices, hclBuffer* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent(hclBoneSpaceSkinOperator* self, void* currentBlendValues, hclTransformSet* transformSetIn, hclBuffer* bufferOut)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = transformSetIn->m_matrices.m_size;
    }

    hkMatrix4f* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4f*>(cur);
        } else {
            matrices = static_cast<hkMatrix4f*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4f* src = transformSetIn->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent(self->m_consumer, currentBlendValues, matrices, bufferOut);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4f)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockP_PackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e62910  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cxx:18
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void transformDirection(const hkVector4f& directionIn, hkVector4f& directionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(directionIn);
        hkVector4f yb; yb.setBroadcast<1>(directionIn);
        hkVector4f zb; zb.setBroadcast<2>(directionIn);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4f& positionIn, hkVector4f& positionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(positionIn);
        hkVector4f yb; yb.setBroadcast<1>(positionIn);
        hkVector4f zb; zb.setBroadcast<2>(positionIn);
        hkVector4f t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4f& a, const hkMatrix4f& b)
    {
        hkVector4f col0; a.transformDirection(b.m_col0, col0);
        hkVector4f col1; a.transformDirection(b.m_col1, col1);
        hkVector4f col2; a.transformDirection(b.m_col2, col2);
        hkVector4f col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclTransformSet {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4f> m_matrices;   // +0x10
};

struct hclBuffer {
    uint8_t unk00[0xc0];
    hkMatrix4f m_meshFromWorld;           // +0xc0
};

struct hclBoneSpaceSkinOperator {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent(void* consumer, void* context, hkMatrix4f* matrices, hclBuffer* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent(hclBoneSpaceSkinOperator* self, void* currentBlendValues, hclTransformSet* transformSetIn, hclBuffer* bufferOut)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = transformSetIn->m_matrices.m_size;
    }

    hkMatrix4f* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4f*>(cur);
        } else {
            matrices = static_cast<hkMatrix4f*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4f* src = transformSetIn->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent(self->m_consumer, currentBlendValues, matrices, bufferOut);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4f)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent

// @f4 0x141e62d30  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cxx:18
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void transformDirection(const hkVector4f& directionIn, hkVector4f& directionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(directionIn);
        hkVector4f yb; yb.setBroadcast<1>(directionIn);
        hkVector4f zb; zb.setBroadcast<2>(directionIn);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4f& positionIn, hkVector4f& positionOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(positionIn);
        hkVector4f yb; yb.setBroadcast<1>(positionIn);
        hkVector4f zb; zb.setBroadcast<2>(positionIn);
        hkVector4f t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4f& a, const hkMatrix4f& b)
    {
        hkVector4f col0; a.transformDirection(b.m_col0, col0);
        hkVector4f col1; a.transformDirection(b.m_col1, col1);
        hkVector4f col2; a.transformDirection(b.m_col2, col2);
        hkVector4f col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclTransformSet {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4f> m_matrices;   // +0x10
};

struct hclBuffer {
    uint8_t unk00[0xc0];
    hkMatrix4f m_meshFromWorld;           // +0xc0
};

struct hclBoneSpaceSkinOperator {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent(void* consumer, void* context, hkMatrix4f* matrices, hclBuffer* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent(hclBoneSpaceSkinOperator* self, void* currentBlendValues, hclTransformSet* transformSetIn, hclBuffer* bufferOut)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = transformSetIn->m_matrices.m_size;
    }

    hkMatrix4f* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4f*>(cur);
        } else {
            matrices = static_cast<hkMatrix4f*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4f* src = transformSetIn->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4f* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(bufferOut->m_meshFromWorld, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent(self->m_consumer, currentBlendValues, matrices, bufferOut);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4f)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent
