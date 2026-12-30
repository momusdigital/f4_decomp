// Functions of Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/BaseMeshMeshDeformOutput.h"
#include "types/FloatMeshMeshDeformOutput.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu[16 * 4]; }
#include <xmmintrin.h>
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu[16*4]; }
#include "havok_base.h"
extern "C"
{
    extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu[16 * 4];
}

// @f4 0x141eb3650  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperatorgeneric.inl:18
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_meshMesDeformBlendGeneric_FloatMeshMeshDeformOutput {
// This unit's float mask table (the prelude's HK_MASKTOCMP_F hook). Q14: declared 16-byte aligned, in the prelude's own
// extern "C" form, so its rows load with movaps as in the game.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu


// src: PC_PDB_2019 (hclMeshMeshDeformOperator::TriangleVertexPair named by m_influences' type); layout reasoned from
// the loop: 0x30-byte records, local position, local normal, triangle index at +0x20, weight at +0x24
class hclMeshMeshDeformOperator
{
public:
    struct TriangleVertexPair
    {
        hkVector4f m_localPosition;
        hkVector4f m_localNormal;
        unsigned short m_triangleIndex;
        float m_weight;
    };
};

// src: PC_PDB_2019 hclMeshMeshDeformBlendParameters (24 bytes)
struct hclMeshMeshDeformBlendParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    unsigned int m_numInfluences;
};

// src: reasoned name (the template argument in the decorated name); writes x, y, z as three floats
class FloatMeshMeshDeformOutput
{
public:
    void set(hkVector4fParameter value)
    {
        value.store<3>(m_value);
    }

    float m_value[3];
};

template <typename TPositionOutput, typename TNormalOutput>
void _meshMesDeformBlendGeneric(const hclMeshMeshDeformBlendParameters& parameters, void* __restrict positionOut,
    void* __restrict normalOut);

// src: PC_PDB_2019 0x141eb3650
template <>
void _meshMesDeformBlendGeneric<FloatMeshMeshDeformOutput, FloatMeshMeshDeformOutput>(
    const hclMeshMeshDeformBlendParameters& parameters, void* __restrict positionOut, void* __restrict normalOut)
{
    const hclMeshMeshDeformOperator::TriangleVertexPair* influence = parameters.m_influences;

    hkVector4f positionSum;
    positionSum.setZero();
    hkVector4f normalSum;
    normalSum.setZero();

    for (unsigned int i = 0; i < parameters.m_numInfluences; ++i)
    {
        hkMath::prefetch128(influence + 1);

        const hkMatrix4f& transform = parameters.m_triangleTransforms[influence->m_triangleIndex];

        hkVector4f position;
        transform.transformPosition(influence->m_localPosition, position);
        hkVector4f normal;
        transform.transformDirection(influence->m_localNormal, normal);

        hkVector4f weights;
        weights.load<4, HK_IO_NATIVE_ALIGNED>(&influence->m_weight);
        // Q14: the weight as a broadcast vector (vector-by-vector multiplies) gives the game's register use
        hkVector4f weight;
        weight.setAll(weights.getComponent(0));

        positionSum.addMul(weight, position);
        normalSum.addMul(weight, normal);

        ++influence;
    }

    reinterpret_cast<FloatMeshMeshDeformOutput*>(positionOut)->set(positionSum);

    normalSum.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    reinterpret_cast<FloatMeshMeshDeformOutput*>(normalOut)->set(normalSum);
}
}   // namespace ns_meshMesDeformBlendGeneric_FloatMeshMeshDeformOutput
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141eb3850  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperatorgeneric.inl:18
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_meshMesDeformBlendGeneric_SimdMeshMeshDeformOutput {
// This unit's float comparison mask table (hkVector4fComparison_maskToComparison); the SDK declares it 16-byte aligned.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu


struct hclMeshMeshDeformOperator
{
    struct TriangleVertexPair
    {
        hkVector4f m_localPosition;
        hkVector4f m_localNormal;
        unsigned short m_triangleIndex;
        unsigned short m_unk22;
        float m_weight;
    };
};

struct hclMeshMeshDeformBlendParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    unsigned int m_numInfluences;
};

struct SimdMeshMeshDeformOutput;

// src: PC_PDB_2019 0x141eb3850
template <typename PosOut, typename NormOut>
void _meshMesDeformBlendGeneric(const hclMeshMeshDeformBlendParameters& parameters, void* positionOut, void* normalOut);

template <>
void _meshMesDeformBlendGeneric<SimdMeshMeshDeformOutput, SimdMeshMeshDeformOutput>(const hclMeshMeshDeformBlendParameters& parameters, void* positionOut, void* normalOut)
{
    hkVector4f position; position.setZero();
    hkVector4f normal; normal.setZero();
    const hclMeshMeshDeformOperator::TriangleVertexPair* influence = parameters.m_influences;
    for (unsigned int i = 0; i < parameters.m_numInfluences; i++, influence++)
    {
        _mm_prefetch(reinterpret_cast<const char*>(influence + 1), _MM_HINT_NTA);
        const hkMatrix4f& t = parameters.m_triangleTransforms[influence->m_triangleIndex];
        hkVector4f pos;
        t.transformPosition(influence->m_localPosition, pos);
        hkVector4f nrm;
        t.transformDirection(influence->m_localNormal, nrm);
        hkVector4f wv;
        wv.load<4, HK_IO_BYTE_ALIGNED>(&influence->m_weight);
        const hkSimdFloat32 w = wv.getComponent(0);
        pos.mul(w);
        nrm.mul(w);
        position.add(pos);
        normal.add(nrm);
    }
    *static_cast<__m128*>(positionOut) = position.m_quad;
    __m128 sq = _mm_mul_ps(normal.m_quad, normal.m_quad);
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 inv = _mm_andnot_ps(_mm_cmple_ps(len2, _mm_setzero_ps()), _mm_rsqrt_ps(len2));
    *static_cast<__m128*>(normalOut) = _mm_mul_ps(inv, normal.m_quad);
}
}   // namespace ns_meshMesDeformBlendGeneric_SimdMeshMeshDeformOutput
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141eb3a30  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperatorgeneric.inl:63
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_meshMesDeformGeneric_FloatMeshMeshDeformOutput_FloatMeshMeshDeformOutput {
// This unit's float comparison mask table (hkVector4fComparison_maskToComparison);
// the SDK declares it 16-byte aligned.

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclMeshMeshDeformOperatorCpu


// Cloth buffer types: not in include/ yet, layouts from the PDB. // src: PDB 1.10.155
struct hclVectorBuffer
{
    void* m_bufferStart;        // 0x00
    hkUint32 m_numElements;     // 0x08
    unsigned char m_stride;     // 0x0c
    hkUint32 m_flags;           // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    unsigned char m_stride;             // 0x0c
    hkBool m_use16BitsIndices;          // 0x0d
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
};

struct hclMeshMeshDeformOperator
{
    // One vertex/triangle pair of the deform table. // src: PDB 1.10.155
    struct __declspec(align(16)) TriangleVertexPair
    {
        hkVector4f m_localPosition;     // 0x00
        hkVector4f m_localNormal;       // 0x10
        unsigned short m_triangleIndex; // 0x20
        float m_weight;                 // 0x24
    };
};

struct hclMeshMeshDeformParameters
{
    const hkMatrix4f* m_triangleTransforms;                             // 0x00
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;  // 0x08
    const unsigned short* m_influenceStartPerVertex;                    // 0x10
};



template <class PositionOutput, class NormalOutput>
void _meshMesDeformGeneric(const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer);

// src: PC_PDB_2019 0x141eb3a30
template <>
void _meshMesDeformGeneric<FloatMeshMeshDeformOutput, FloatMeshMeshDeformOutput>(
    const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer)
{
    const hkUint32 numVertices = buffer.m_positions.m_numElements;
    hkFloat32* __restrict positions = (hkFloat32*)buffer.m_positions.m_bufferStart;
    hkFloat32* __restrict normals = (hkFloat32*)buffer.m_normals.m_bufferStart;
    const hkUint32 positionStride = buffer.m_positions.m_stride;
    const hkUint32 normalStride = buffer.m_normals.m_stride;
    const hkMatrix4f* triangleTransforms = parameters.m_triangleTransforms;

    for (hkUint32 v = 0; v < numVertices; ++v)
    {
        hkMath::prefetch128(hkAddByteOffset(positions, 4 * positionStride));
        hkMath::prefetch128(hkAddByteOffset(normals, 4 * normalStride));

        const int startInfluence = parameters.m_influenceStartPerVertex[v];
        const int endInfluence = parameters.m_influenceStartPerVertex[v + 1];
        const int numInfluences = endInfluence - startInfluence;
        if (numInfluences > 0)
        {
            hkVector4f position; position.setZero();
            hkVector4f normal; normal.setZero();

            const hclMeshMeshDeformOperator::TriangleVertexPair* influence = &parameters.m_influences[startInfluence];
            for (hkUint32 i = 0; i < (hkUint32)numInfluences; ++i)
            {
                const hclMeshMeshDeformOperator::TriangleVertexPair& pair = influence[i];
                hkMath::prefetch128(&pair + 1);


                const hkMatrix4f& transform = triangleTransforms[pair.m_triangleIndex];

                hkVector4f transformedPosition;
                transform.transformPosition(pair.m_localPosition, transformedPosition);

                hkVector4f transformedNormal;
                transform.transformDirection(pair.m_localNormal, transformedNormal);

                hkVector4f weightQuad;
                weightQuad.load<4, HK_IO_BYTE_ALIGNED>(&pair.m_weight);
                const hkSimdFloat32 weight = weightQuad.getComponent(0);

                transformedPosition.setMul(transformedPosition, weight);
                transformedNormal.setMul(transformedNormal, weight);

                position.add(transformedPosition);
                normal.add(transformedNormal);
            }

            position.store3(positions);
            normal.fastNormalize3();
            normal.store3(normals);
        }

        positions = hkAddByteOffset(positions, positionStride);
        normals = hkAddByteOffset(normals, normalStride);
    }
}
}   // namespace ns_meshMesDeformGeneric_FloatMeshMeshDeformOutput_FloatMeshMeshDeformOutput
#pragma pop_macro("HK_MASKTOCMP_F")
