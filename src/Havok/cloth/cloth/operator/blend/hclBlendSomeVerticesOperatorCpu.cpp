// Functions of Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141eb0060  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:20
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclBlendSomeVerticesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclBlendSomeVerticesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0xa;
    apArg1->m0 = hclBlendSomeVerticesOperator_vftable;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Blend Some Vertices");
    return apArg1;
}

// @f4 0x141eb00d0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:67
class hclBlendSomeVerticesOperator;

unsigned int hclBlendSomeVerticesOperator_spuElfsSupported(const hclBlendSomeVerticesOperator*)
{
    return 0x1u;
}

// @f4 0x141eb00e0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:72
unsigned char* hclBlendSomeVerticesOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141eb00f0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:77
struct Context;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t* values;
    int count;
    uint32_t unk2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
};

void hclBufferUsageTracker_flagVertexRead(void* context, uint32_t a, uint32_t b, uint8_t flag);
void hclBufferUsageTracker_flagVertexWritten(Context*,int,uint32_t,int);

void hclBlendSomeVerticesOperator_getBufferUsage(Owner* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint16_t value = *(uint16_t*)((uintptr_t)(index * 8) + (uintptr_t)owner->values);
        hclBufferUsageTracker_flagVertexRead(context, owner->field30, value, 0);
        hclBufferUsageTracker_flagVertexRead(context, owner->field34, value, 0);
        hclBufferUsageTracker_flagVertexWritten((Context*)context, owner->field38, value, 0);
    }
}

// @f4 0x141eb0190  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:62
class hclBlendSomeVerticesOperator;

// src: RTTI (slot 8 of hclBlendSomeVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclBlendSomeVerticesOperator_getTransformSetUsage(hclBlendSomeVerticesOperator* object)
{
}

// @f4 0x141eb01a0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu.cpp:25
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBlendSomeVerticesOperator_executeCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern unsigned hkMonitorStream_m_instance;       // the TLS slot holding this thread's hkMonitorStream
extern const char str_TtBlend_Some_Vertices[];   // "TtBlend Some Vertices"
extern const char str_Et[];   // "Et"

// --- Havok cloth types of the operator (layouts from the game's PDB, 1.10.155) ---


struct hclTriangleBuffer
{
    const void* m_bufferStart;     // 0x00
    unsigned int m_numElements;    // 0x08
    unsigned __int8 m_stride;      // 0x0C
    hkBool m_use16BitsIndices;     // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    unsigned int m_currentShadowIndex;  // 0x100
};


// The game's Havok monitor stream, whose timer commands bracket the operator body: the write pointer may not reach the
// last 16 bytes of the buffer, and a timer command is the command name, its start and its end time.
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };

    char* m_start;                          // 0x00
    char* m_end;                            // 0x08
    char* m_capacity;                       // 0x10
    char* m_capacityMinus16;                // 0x18
    bool m_isBufferAllocatedOnTheHeap;      // 0x20

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
};

// Blends the vertices of buffer A with those of buffer B into buffer C.
// src: PC_PDB_2019 (layout)
class hclBlendSomeVerticesOperator : public hclOperator
{
    // One blended vertex: the vertex index and buffer A's weight for it.
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkFloat32 m_blendWeight;
    };

    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;

    static __forceinline hkVector4f rotateDirection(const hkMatrix4f& matrix, hkVector4f input)
    {
        hkVector4f result;
        matrix.transformDirection(input, result);
        return result;
    }

    static __forceinline void blendNormal(float* destination, hkVector4fParameter b, float weightB,
        float weightA, hkVector4fParameter a)
    {
        destination[0] = weightA * a(0) + weightB * b(0);
        destination[1] = weightA * a(1) + weightB * b(1);
        destination[2] = weightA * a(2) + weightB * b(2);
    }

    // Apply the linear transform without translating the tangent or bitangent.
    static __forceinline hkVector4f rotateTangent(const hkMatrix4f& matrix, hkVector4fParameter direction)
    {
        hkVector4f result;
        hkVector4f columnX;
        columnX.m_quad = _mm_load_ps(matrix.getColumn<0>().m_quad.m128_f32);
        result.setMul(direction.getComponent<0>(), columnX);
        result.addMul(direction.getComponent<1>(), matrix.getColumn<1>());
        result.addMul(direction.getComponent<2>(), matrix.getColumn<2>());
        return result;
    }

    static __forceinline void writeTangent(const hkVector4f& vectorB, const hkVector4f& vectorA, float weightA, float* destination)
    {
        destination[0] = vectorA.m_quad.m128_f32[0] * weightA + (1.0f - weightA) * vectorB.m_quad.m128_f32[0];
        destination[1] = vectorA.m_quad.m128_f32[1] * weightA + (1.0f - weightA) * vectorB.m_quad.m128_f32[1];
        destination[2] = vectorA.m_quad.m128_f32[2] * weightA + (1.0f - weightA) * vectorB.m_quad.m128_f32[2];
    }

public:
    void executeCpu(hclBuffer const& meshA, hclBuffer const& meshB, hclBuffer& meshC) const;
};

// Transform selected vertices from A and B into C's coordinate space and blend them into C.
// Positions include the translation. Normals, tangents and bitangents use only the linear part.
// src: PC_PDB_2019 0x141eb01a0
void hclBlendSomeVerticesOperator::executeCpu(hclBuffer const& meshA, hclBuffer const& meshB, hclBuffer& meshC) const
{
    {
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* command =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_commandAndMonitor = str_TtBlend_Some_Vertices;
            command->setTime();
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    const hkMatrix4f& fromWorld = meshC.m_meshFromWorld;
    hkMatrix4f cFromA, cFromB;
    cFromA.setMulAffine(fromWorld, meshA.m_worldFromMesh);
    cFromB.setMulAffine(fromWorld, meshB.m_worldFromMesh);

    {
        const hclVectorBuffer* bufferB = &meshB.m_positions;
        const unsigned char* dataA = static_cast<const unsigned char*>(meshA.m_positions.m_bufferStart);
        const unsigned char strideA = meshA.m_positions.m_stride;
        const unsigned char* dataB = static_cast<const unsigned char*>(bufferB->m_bufferStart);
        const unsigned char strideB = bufferB->m_stride;
        unsigned char* dataC = static_cast<unsigned char*>(meshC.m_positions.m_bufferStart);
        const unsigned char strideC = meshC.m_positions.m_stride;

        if ((meshA.m_positions.m_flags & 1) != 0 && (bufferB->m_flags & 1) != 0 &&
            (meshC.m_positions.m_flags & 1) != 0)
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16 vertexIndex = entry.m_vertexIndex;
                hkVector4f* destination = reinterpret_cast<hkVector4f*>(dataC + strideC * entry.m_vertexIndex);
                const hkVector4f inputA = *reinterpret_cast<const hkVector4f*>(dataA + hkUlong(strideA) * vertexIndex);
                const hkVector4f inputB = *reinterpret_cast<const hkVector4f*>(dataB + hkUlong(strideB) * vertexIndex);
                hkVector4f positionA;
                cFromA.transformPosition(inputA, positionA);
                hkVector4f positionB;
                cFromB.transformPosition(inputB, positionB);
                const float w = entry.m_blendWeight;
                hkSimdFloat32 wA;
                wA.m_real = _mm_set1_ps(w);
                hkSimdFloat32 wB;
                wB.m_real = _mm_set1_ps(1.0f - w);
                positionA.mul(wA);
                destination->setMul(positionB, wB);
                destination->add(positionA);
            }
        }
        else
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16 vertexIndex = entry.m_vertexIndex;
                const float* sourceA = reinterpret_cast<const float*>(dataA + strideA * vertexIndex);
                const float* sourceB = reinterpret_cast<const float*>(dataB + strideB * vertexIndex);
                float* destination = reinterpret_cast<float*>(dataC + strideC * vertexIndex);

                hkVector4f positionA;
                hkVector4f positionB;
                positionA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
                positionB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);

                cFromA.transformPosition(positionA, positionA);
                cFromB.transformPosition(positionB, positionB);

                const float weightA = entry.m_blendWeight;
                const float weightB = 1.0f - weightA;
                destination[0] = weightA * positionA(0) + weightB * positionB(0);
                destination[1] = weightA * positionA(1) + weightB * positionB(1);
                destination[2] = weightA * positionA(2) + weightB * positionB(2);
            }
        }
    }

    if (m_blendNormals)
    {
        const hclVectorBuffer* bufferB = &meshB.m_normals;
        const unsigned char* dataA = static_cast<const unsigned char*>(meshA.m_normals.m_bufferStart);
        const unsigned char strideA = meshA.m_normals.m_stride;
        const unsigned char* dataB = static_cast<const unsigned char*>(bufferB->m_bufferStart);
        const unsigned char strideB = bufferB->m_stride;
        unsigned char* dataC = static_cast<unsigned char*>(meshC.m_normals.m_bufferStart);
        const unsigned char strideC = meshC.m_normals.m_stride;

        if ((meshA.m_normals.m_flags & 1) != 0 && (bufferB->m_flags & 1) != 0 &&
            (meshC.m_normals.m_flags & 1) != 0)
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16 vertexIndex = entry.m_vertexIndex;
                hkVector4f* destination = reinterpret_cast<hkVector4f*>(dataC + strideC * entry.m_vertexIndex);
                const hkVector4f inputA = *reinterpret_cast<const hkVector4f*>(dataA + hkUlong(strideA) * vertexIndex);
                const hkVector4f inputB = *reinterpret_cast<const hkVector4f*>(dataB + hkUlong(strideB) * vertexIndex);
                hkVector4f vectorA;
                cFromA.transformDirection(inputA, vectorA);
                hkVector4f vectorB;
                cFromB.transformDirection(inputB, vectorB);
                const float w = entry.m_blendWeight;
                hkSimdFloat32 wA;
                wA.m_real = _mm_set1_ps(w);
                hkSimdFloat32 wB;
                wB.m_real = _mm_set1_ps(1.0f - w);
                vectorA.mul(wA);
                destination->setMul(vectorB, wB);
                destination->add(vectorA);
            }
        }
        else
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const float& weightA = entry.m_blendWeight;
                const hkUint16& vertexIndex = entry.m_vertexIndex;
                const float* sourceA = reinterpret_cast<const float*>(dataA + strideA * vertexIndex);
                const float* sourceB = reinterpret_cast<const float*>(dataB + strideB * vertexIndex);
                float* destination = reinterpret_cast<float*>(dataC + strideC * vertexIndex);
                hkVector4f vectorA;
                vectorA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
                hkVector4f vectorB;
                vectorB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);
                blendNormal(destination, rotateDirection(cFromB, vectorB),
                    1.0f - m_blendEntries[i].m_blendWeight, weightA, rotateDirection(cFromA, vectorA));
            }
        }
    }

    if (m_blendTangents)
    {
        const hclVectorBuffer* bufferB = &meshB.m_tangents;
        const unsigned char* dataA = static_cast<const unsigned char*>(meshA.m_tangents.m_bufferStart);
        const unsigned char strideA = meshA.m_tangents.m_stride;
        const unsigned char* dataB = static_cast<const unsigned char*>(bufferB->m_bufferStart);
        const unsigned char strideB = bufferB->m_stride;
        unsigned char* dataC = static_cast<unsigned char*>(meshC.m_tangents.m_bufferStart);
        const unsigned char strideC = meshC.m_tangents.m_stride;

        if ((meshA.m_tangents.m_flags & 1) != 0 && (bufferB->m_flags & 1) != 0 &&
            (meshC.m_tangents.m_flags & 1) != 0)
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16 vertexIndex = entry.m_vertexIndex;
                hkVector4f& destination = *reinterpret_cast<hkVector4f*>(dataC + vertexIndex * strideC);
                const hkVector4f inputA = *reinterpret_cast<const hkVector4f*>(dataA + strideA * hkUlong(entry.m_vertexIndex));
                const hkVector4f inputB = *reinterpret_cast<const hkVector4f*>(dataB + hkUlong(strideB) * entry.m_vertexIndex);
                hkVector4f vectorA;
                cFromA.transformDirection(inputA, vectorA);
                hkVector4f vectorB;
                cFromB.transformDirection(inputB, vectorB);
                const float w = entry.m_blendWeight;
                hkSimdFloat32 wA;
                wA.m_real = _mm_set1_ps(w);
                hkSimdFloat32 wB;
                wB.m_real = _mm_set1_ps(1.0f - w);
                destination.setMul(vectorB, wB);
                destination.addMul(vectorA, wA);
            }
        }
        else
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16& vertexIndex = entry.m_vertexIndex;
                const float* sourceA = reinterpret_cast<const float*>(dataA + strideA * vertexIndex);
                const float* sourceB = reinterpret_cast<const float*>(dataB + strideB * vertexIndex);
                float* destination = reinterpret_cast<float*>(dataC + strideC * vertexIndex);
                hkVector4f localA;
                localA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
                hkVector4f localB;
                localB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);
                hkVector4f vectorA;
                cFromA.transformDirection(localA, vectorA);
                const float& w = m_blendEntries[i].m_blendWeight;
                hkVector4f vectorB;
                vectorB = rotateTangent(cFromB, localB);
                writeTangent(vectorB, vectorA, w, destination);
            }
        }
    }

    if (m_blendBitangents)
    {
        const hclVectorBuffer* bufferB = &meshB.m_biTangents;
        const unsigned char* dataA = static_cast<const unsigned char*>(meshA.m_biTangents.m_bufferStart);
        const unsigned char strideA = meshA.m_biTangents.m_stride;
        const unsigned char* dataB = static_cast<const unsigned char*>(bufferB->m_bufferStart);
        const unsigned char strideB = bufferB->m_stride;
        unsigned char* dataC = static_cast<unsigned char*>(meshC.m_biTangents.m_bufferStart);
        const unsigned char strideC = meshC.m_biTangents.m_stride;

        if ((meshA.m_biTangents.m_flags & 1) != 0 && (bufferB->m_flags & 1) != 0 &&
            (meshC.m_biTangents.m_flags & 1) != 0)
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            for (unsigned int i = 0; i < numEntries; ++i)
            {
                const BlendEntry& entry = m_blendEntries[i];
                const hkUint16& vertexIndex = entry.m_vertexIndex;
                hkVector4f& destination = *reinterpret_cast<hkVector4f*>(dataC + vertexIndex * strideC);
                const hkVector4f inputA = *reinterpret_cast<const hkVector4f*>(dataA + strideA * vertexIndex);
                const hkVector4f inputB = *reinterpret_cast<const hkVector4f*>(dataB + hkUlong(strideB) * entry.m_vertexIndex);
                hkVector4f vectorA = rotateTangent(cFromA, inputA);
                hkVector4f vectorB;
                cFromB.transformDirection(inputB, vectorB);
                const float w = entry.m_blendWeight;
                hkVector4f wA;
                wA.m_quad = _mm_set1_ps(w);
                hkVector4f wB;
                wB.m_quad = _mm_set1_ps(1.0f - w);
                vectorA.mul(wA);
                destination.setMul(vectorB, wB);
                destination.add(vectorA);
            }
        }
        else
        {
            const hkUint32 numEntries = m_blendEntries.getSize();
            if (numEntries != 0)
            {
                const int stepA = strideA;
                for (unsigned int i = 0; i < numEntries; ++i)
                {
                    const BlendEntry& entry = m_blendEntries[i];
                    const int vertexIndex = entry.m_vertexIndex;
                    const float* sourceA = reinterpret_cast<const float*>(dataA + vertexIndex * stepA);
                    const float* sourceB = reinterpret_cast<const float*>(dataB + vertexIndex * strideB);
                    float* destination = reinterpret_cast<float*>(dataC + vertexIndex * strideC);
                    hkVector4f localA;
                    localA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
                    hkVector4f localB;
                    localB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);
                    hkVector4f vectorA;
                    cFromA.transformDirection(localA, vectorA);
                    hkVector4f vectorB;
                    cFromB.transformDirection(localB, vectorB);
                    const float weightA = entry.m_blendWeight;
                    const float weightB = 1.0f - weightA;
                    destination[0] = vectorA.m_quad.m128_f32[0] * weightA + vectorB.m_quad.m128_f32[0] * weightB;
                    destination[1] = vectorA.m_quad.m128_f32[1] * weightA + vectorB.m_quad.m128_f32[1] * weightB;
                    destination[2] = vectorA.m_quad.m128_f32[2] * weightA + vectorB.m_quad.m128_f32[2] * weightB;
                }
            }
        }
    }

    {
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* command =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_commandAndMonitor = str_Et;
            command->setTime();
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }
}
}   // namespace ns_hclBlendSomeVerticesOperator_executeCpu
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eb13f0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperator.inl:43
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBlendSomeVerticesOperator_blend_vectors_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION


// Blends the vertices of buffer A with those of buffer B into buffer C.
// src: PC_PDB_2019 (layout)
class hclBlendSomeVerticesOperator : public hclOperator
{
    // One blended vertex: the vertex index and buffer A's weight for it.
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkFloat32 m_blendWeight;
    };

    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;

protected:
    template <int IsDirection>
    void _blend_vectors(const unsigned char* inputBufA, const unsigned char* inputBufB,
                        unsigned char* outputBufC, unsigned char strideA, unsigned char strideB,
                        unsigned char strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;
};

// Rotates each entry's vertex of A and of B into C's space and blends them: A by its
// weight, B by the rest of it. The rotation is done in place, so the two vertices are
// the only vectors the loop keeps.
// src: PC_PDB_2019 0x141eb13f0
template <>
void hclBlendSomeVerticesOperator::_blend_vectors<1>(
    const unsigned char* inputBufA, const unsigned char* inputBufB, unsigned char* outputBufC,
    unsigned char strideA, unsigned char strideB, unsigned char strideC,
    const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const unsigned int numEntries = static_cast<unsigned int>(m_blendEntries.getSize());
    for (unsigned int i = 0; i < numEntries; ++i)
    {
        const BlendEntry& entry = m_blendEntries[i];
        const int vertexIndex = entry.m_vertexIndex;
        const float* sourceA = reinterpret_cast<const float*>(inputBufA + strideA * vertexIndex);
        const float* sourceB = reinterpret_cast<const float*>(inputBufB + strideB * vertexIndex);
        float* destination = reinterpret_cast<float*>(outputBufC + strideC * vertexIndex);

        hkVector4f positionA;
        hkVector4f positionB;
        positionA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
        positionB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);

        cFromA.transformDirection(positionA, positionA);
        cFromB.transformDirection(positionB, positionB);

        const float weightA = entry.m_blendWeight;
        destination[0] = weightA * positionA(0) + (1.0f - weightA) * positionB(0);
        destination[1] = weightA * positionA(1) + (1.0f - weightA) * positionB(1);
        destination[2] = weightA * positionA(2) + (1.0f - weightA) * positionB(2);
    }
}
}   // namespace ns_hclBlendSomeVerticesOperator_blend_vectors_1
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
