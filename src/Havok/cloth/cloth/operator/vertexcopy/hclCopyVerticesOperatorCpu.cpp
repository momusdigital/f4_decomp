// Functions of Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/hclOperator.h"
#include "fields/hclCopyVerticesOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e27230  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:15
// src: PC_PDB_2019 0x141e27230 (declaration types; members are read and written at byte offsets)

extern uint8_t hclOperator_vftable[];
extern uint8_t hclCopyVerticesOperator_vftable[];
extern uint8_t str_Copy_All_Vertices[];
uint8_t* hkStringPtr_operator_assign_char(uint8_t*, uint8_t*);
void hkStringPtr_ctor_char(uint8_t*, uint8_t*);

uint64_t hclCopyVerticesOperator_ctor(uint8_t* self)
{
    ((fields::hclCopyVerticesOperator *)self)->m_memSizeAndRefCount = 0xffff0001u;
    *(uint64_t*)(self) = (uint64_t)hclOperator_vftable;
    hkStringPtr_ctor_char((self + 0x10), 0);
    ((fields::hclCopyVerticesOperator *)self)->m_type_m_storage = 4;
    ((uint64_t*)(self))[0] = (uint64_t)hclCopyVerticesOperator_vftable;
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
    ((fields::hclCopyVerticesOperator *)self)->m_startVertexOut = 0;
    hkStringPtr_operator_assign_char((self + 0x10), str_Copy_All_Vertices);
    *(uint8_t *)&((fields::hclCopyVerticesOperator *)self)->m_copyNormals_m_bool = (uint8_t)0x0;
    return (uint64_t)self;
}

// @f4 0x141e272a0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:239
class hclCopyVerticesOperator;

unsigned int hclCopyVerticesOperator_spuElfsSupported(const hclCopyVerticesOperator*)
{
    return 0x1u;
}

// @f4 0x141e272b0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:52
unsigned char* hclCopyVerticesOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141e272c0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:218
// Each call copies one vertex attribute: the destination object, a source
// attribute index, a running vertex index and a flag selecting the direction.
void hclBufferUsageTracker_flagVertexRead(void* dest, uint32_t srcIndex, uint32_t vertexIndex, uint32_t reverse);
void hclBufferUsageTracker_flagVertexWritten(void* dest, uint32_t srcIndex, uint32_t vertexIndex, uint32_t reverse);

struct CopyVerticesOperator {
    char reserved0[0x20];
    uint32_t field20;
    uint32_t field24;
    uint32_t vertexCount;
    uint32_t field2c;
    uint32_t field30;
    uint8_t flag34;
};

// hclCopyVerticesOperator (virtual slot 7): copy every tracked vertex into
// the destination, optionally copying back the second attribute set.
void hclCopyVerticesOperator_getBufferUsage(CopyVerticesOperator* self, void* dest)
{
    for (uint32_t i = 0; i < self->vertexCount; i++) {
        hclBufferUsageTracker_flagVertexRead(dest, self->field20, self->field2c + i, 0);
        hclBufferUsageTracker_flagVertexWritten(dest, self->field24, self->field30 + i, 0);
        if (self->flag34 != 0) {
            hclBufferUsageTracker_flagVertexRead(dest, self->field20, self->field2c + i, 1);
            hclBufferUsageTracker_flagVertexWritten(dest, self->field24, self->field30 + i, 1);
        }
    }
}

// @f4 0x141e27360  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:232
class hclCopyVerticesOperator;

// src: RTTI (slot 8 of hclCopyVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclCopyVerticesOperator_getTransformSetUsage(hclCopyVerticesOperator* object)
{
}

// @f4 0x141e274a0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:192
namespace ns_hclCopyVerticesOperator_execute_simd_P {
struct hclVectorBuffer
{
    char* m_bufferStart;
    hkUint32 m_numVertices;
    hkUint8 m_stride;
    hkUint8 m_formatMetadata[3];
    hkUint32 m_accessFlags;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hkUint8 m_triangleData[0x10];
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_bitangents;
    hkMatrix4f m_bufferToWorld;
    hkMatrix4f m_worldToBuffer;
};


class hclCopyVerticesOperator : public hclOperator
{
protected:
    hkResult _execute_simd_P(const hclBuffer& input, const hclBuffer& output) const;

private:
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e274a0
hkResult hclCopyVerticesOperator::_execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const hkUint32 inputStride = meshIn.m_positions.m_stride;
    const char* inputVertex = meshIn.m_positions.m_bufferStart + m_startVertexIn * inputStride;
    const hkUint32 outputStride = meshOut.m_positions.m_stride;
    char* outputVertex = meshOut.m_positions.m_bufferStart + m_startVertexOut * outputStride;
    const int numVertices = static_cast<int>(m_numberOfVertices);
    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_worldToBuffer, meshIn.m_bufferToWorld);
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        hkVector4f position = *reinterpret_cast<const hkVector4f*>(inputVertex);
        inputVertex += inputStride;
        transform.transformPosition(position, position);
        *reinterpret_cast<hkVector4f*>(outputVertex) = position;
        outputVertex += outputStride;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hclCopyVerticesOperator_execute_simd_P

// @f4 0x141e27610  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:160
namespace ns_hclCopyVerticesOperator_execute_simd_PN {

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned __int8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};


class hclCopyVerticesOperator : public hclOperator
{
public:
    hkResult _execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;

    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_numberOfVertices;
    unsigned int m_startVertexIn;
    unsigned int m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e27610
hkResult hclCopyVerticesOperator::_execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int positionStrideIn = meshIn.m_positions.m_stride;
    const unsigned int normalStrideIn = meshIn.m_normals.m_stride;
    const unsigned int positionStrideOut = meshOut.m_positions.m_stride;
    const unsigned int normalStrideOut = meshOut.m_normals.m_stride;

    const unsigned char* positionIn = static_cast<const unsigned char*>(meshIn.m_positions.m_bufferStart) +
        positionStrideIn * m_startVertexIn;

    hkMatrix4f combinedTransform;
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<0>();
        hkVector4f col0;
        col0.setMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col0.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col0.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<0>(col0);
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<1>();
        hkVector4f& col1 = combinedTransform.getColumn(1);
        col1.setMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col1.addMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col1.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<2>();
        hkVector4f col2;
        col2.setMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col2.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col2.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<2>(col2);
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<3>();
        hkVector4f col3;
        col3.setAddMul(meshOut.m_meshFromWorld.getColumn<3>(), meshOut.m_meshFromWorld.getColumn<0>(), columnIn.getComponent<0>());
        col3.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col3.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<3>(col3);
    }

    unsigned char* positionOut = static_cast<unsigned char*>(meshOut.m_positions.m_bufferStart) +
        positionStrideOut * m_startVertexOut;
    const unsigned char* normalIn = static_cast<const unsigned char*>(meshIn.m_normals.m_bufferStart) +
        normalStrideIn * m_startVertexIn;
    unsigned char* normalOut = static_cast<unsigned char*>(meshOut.m_normals.m_bufferStart) +
        normalStrideOut * m_startVertexOut;

    const int numVertices = static_cast<int>(m_numberOfVertices);
    for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex)
    {
        combinedTransform.transformPosition(*reinterpret_cast<const hkVector4f*>(positionIn),
                                            *reinterpret_cast<hkVector4f*>(positionOut));
        positionIn += positionStrideIn;
        positionOut += positionStrideOut;

        combinedTransform.transformDirection(*reinterpret_cast<const hkVector4f*>(normalIn),
                                             *reinterpret_cast<hkVector4f*>(normalOut));
        normalIn += normalStrideIn;
        normalOut += normalStrideOut;
    }

    return HK_SUCCESS;
}
}   // namespace ns_hclCopyVerticesOperator_execute_simd_PN

// @f4 0x141e277f0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:118
namespace ns_hclCopyVerticesOperator_execute_float_P {
// src: reasoned from the position buffer layout
struct hclVectorBuffer
{
    unsigned char* m_data;
    hkUint32 m_numVectors;
    hkUint8 m_stride;
    unsigned char* m_shadowData;
};

// src: reasoned from the triangle buffer layout
struct hclTriangleBuffer
{
    void* m_indices;
    hkUint32 m_numTriangles;
};

// src: PC_PDB_2019 0x141e277f0
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};


// src: PC_PDB_2019 0x141e277f0
class hclCopyVerticesOperator : public hclOperator
{
protected:
    hkResult _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;

    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e277f0
hkResult hclCopyVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned char* input = meshIn.m_positions.m_data;
    unsigned char* output = meshOut.m_positions.m_data;
    const hkUint8 inputStride = meshIn.m_positions.m_stride;
    const hkUint8 outputStride = meshOut.m_positions.m_stride;
    input += m_startVertexIn * inputStride;
    output += outputStride * m_startVertexOut;

    hkMatrix4f outFromIn;
    const hkMatrix4f& worldFromIn = meshIn.m_worldFromMesh;
    const hkMatrix4f& outFromWorld = meshOut.m_meshFromWorld;
    outFromWorld.transformDirection(worldFromIn.getColumn<0>(), outFromIn.getColumn(0));
    outFromWorld.transformDirection(worldFromIn.getColumn<1>(), outFromIn.getColumn(1));

    hkVector4f& outZ = outFromIn.getColumn(2);
    const hkVector4f& inZ = worldFromIn.getColumn<2>();
    outZ.setMul(inZ.getComponent<1>(), outFromWorld.getColumn<1>());
    outZ.addMul(inZ.getComponent<0>(), outFromWorld.getColumn<0>());
    outZ.addMul(inZ.getComponent<2>(), outFromWorld.getColumn<2>());

    outFromWorld.transformPosition(worldFromIn.getColumn<3>(), outFromIn.getColumn(3));

    for (hkUint32 vertex = 0; vertex < m_numberOfVertices; ++vertex)
    {
        const float* source = reinterpret_cast<const float*>(input);
        hkVector4f position(source[0], source[1], source[2], 0.0f);
        hkVector4f transformed;
        outFromIn.transformPosition(position, transformed);

        float* destination = reinterpret_cast<float*>(output);
        destination[0] = transformed(0);
        destination[1] = transformed.getComponent<1>().getReal();
        destination[2] = transformed.getComponent<2>().getReal();
        output += outputStride;
        input += inputStride;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hclCopyVerticesOperator_execute_float_P

// @f4 0x141e279a0  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:57
namespace ns_hclCopyVerticesOperator_execute_float_PN {

struct hclTriangleBuffer
{
    void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint16 uiUnknown0C; // meaning unknown
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
};


class hclCopyVerticesOperator : public hclOperator
{
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;

protected:
    hkResult _execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e279a0
hkResult hclCopyVerticesOperator::_execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int startVertexIn = m_startVertexIn;
    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    const unsigned int startVertexOut = m_startVertexOut;
    const hkUint8 inPositionStride = meshIn.m_positions.m_stride;
    const hkUint8 inNormalStride = meshIn.m_normals.m_stride;
    const hkUint8 outPositionStride = meshOut.m_positions.m_stride;
    const hkUint8 outNormalStride = meshOut.m_normals.m_stride;

    hkUint8* outPositions = reinterpret_cast<hkUint8*>(meshOut.m_positions.m_bufferStart) + startVertexOut * outPositionStride;
    const hkUint8* inPositions = reinterpret_cast<const hkUint8*>(meshIn.m_positions.m_bufferStart) + startVertexIn * inPositionStride;
    const hkUint8* inNormals = reinterpret_cast<const hkUint8*>(meshIn.m_normals.m_bufferStart) + startVertexIn * inNormalStride;
    hkUint8* outNormals = reinterpret_cast<hkUint8*>(meshOut.m_normals.m_bufferStart) + startVertexOut * outNormalStride;

    for (unsigned int i = 0; i < m_numberOfVertices; ++i)
    {
        const float* source = reinterpret_cast<const float*>(inPositions);
        hkVector4f position;
        position.set(source[0], source[1], source[2], 0.0f);
        transform.transformPosition(position, position);
        float* target = reinterpret_cast<float*>(outPositions);
        target[0] = position(0);
        target[1] = position(1);
        target[2] = position(2);
        outPositions += outPositionStride;

        const float* sourceNormal = reinterpret_cast<const float*>(inNormals);
        hkVector4f normal;
        normal.set(sourceNormal[0], sourceNormal[1], sourceNormal[2], 0.0f);
        transform.transformDirection(normal, normal);
        float* targetNormal = reinterpret_cast<float*>(outNormals);
        targetNormal[0] = normal(0);
        targetNormal[1] = normal(1);
        targetNormal[2] = normal(2);

        inPositions += inPositionStride;
        outNormals += outNormalStride;
        inNormals += inNormalStride;
    }

    return HK_SUCCESS;
}
}   // namespace ns_hclCopyVerticesOperator_execute_float_PN

// @f4 0x141e27c70  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperator.inl:11
// The strided-buffer job this Havok Cloth helper works on; only the fields it reads are known.
struct PositionTransformJob {
    void TransformPositions();

    int32_t sourceStride;      // 00
    const char* source;        // 08
    char unknown[0x20 - 0x10];
    int32_t destStride;        // 20
    char* dest;                // 28
    char unknown2[0x40 - 0x30];
    int32_t count;             // 40
    __m128 column0;            // 50
    __m128 column1;            // 60
    __m128 column2;            // 70
    __m128 translation;        // 80
};

// src: reasoned name. Transforms count positions from the source buffer by the affine matrix and writes them to the
// destination buffer, both walked with their own byte strides.
void PositionTransformJob::TransformPositions()
{
    int n = count;
    const char* src = source;
    char* dst = dest;
    if (n <= 0)
        return;
    const __m128 c0 = column0;
    const __m128 t = translation;
    const __m128 c1 = column1;
    const int64_t dstStride = destStride;
    const int64_t srcStride = sourceStride;
    const __m128 c2 = column2;
    for (int i = 0; i < n; ++i) {
        __m128 v = *(const __m128*)src;
        src += srcStride;
        __m128 result = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), c0), t),
                                              _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), c1)),
                                   _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), c2));
        *(__m128*)dst = result;
        dst += dstStride;
    }
}
