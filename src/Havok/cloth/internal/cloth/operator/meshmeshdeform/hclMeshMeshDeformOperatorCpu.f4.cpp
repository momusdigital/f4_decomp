// Functions of Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"
#include "types/FloatMeshMeshDeformOutput.h"

// @f4 0x141eb2270  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:188
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    __forceinline void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numTriangles;
    hkUint8 m_stride;
    hkUint8 m_unk0d;
    hkUint16 m_unk0e;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclBuffer();
    virtual ~hclBuffer();

    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};


struct hclMeshMeshDeformParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const void* m_triangleVertexPairs;
    const hkUint16* m_triangleVertexStartForVertex;
};

struct MethodAPPLY
{
    static __forceinline void scaleNormal(hkVector4f& normal) { normal.normalize<3>(); }
};
struct MethodIGNORE
{
    static __forceinline void scaleNormal(hkVector4f& normal) {}
};
struct MethodINVERT
{
    static __forceinline void scaleNormal(hkVector4f& normal) { normal.setNeg<4>(normal); }
};

class SimdMeshMeshDeformOutput {};
class EmptyMeshMeshDeformOutput {};

template <class PositionOutput, class NormalOutput>
void _meshMesDeformGeneric(const hclMeshMeshDeformParameters& params, const hclBuffer& buffer);

class hclMeshMeshDeformOperator : public hclOperator
{
public:
    enum ScaleNormalBehaviour
    {
        SCALE_NORMAL_IGNORE = 0,
        SCALE_NORMAL_APPLY = 1,
        SCALE_NORMAL_INVERT = 2
    };

    struct TriangleVertexPair
    {
        hkUint16 m_localTriangleIndex;
        hkUint16 m_localVertexIndex;
        float m_weight;
    };

    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& outputMesh) const;

private:
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& transformsOut) const
    {
        // Q14: stand-in body: builds one frame per triangle, writes only the elements of the array, never its header
        const int numTriangles = transformsOut.getSize();
        const bool useSubset = m_inputTrianglesSubset.getSize() != 0;
        for (int i = 0; i < numTriangles; i++)
        {
            const int triangleIndex = useSubset ? m_inputTrianglesSubset[i] : i;
            const hkUint16* triangle = reinterpret_cast<const hkUint16*>(static_cast<const char*>(inputMesh.m_triangles.m_bufferStart) + triangleIndex * inputMesh.m_triangles.m_stride);
            const char* positions = static_cast<const char*>(inputMesh.m_positions.m_bufferStart);
            const hkVector4f& v0 = *reinterpret_cast<const hkVector4f*>(positions + triangle[0] * inputMesh.m_positions.m_stride);
            const hkVector4f& v1 = *reinterpret_cast<const hkVector4f*>(positions + triangle[1] * inputMesh.m_positions.m_stride);
            const hkVector4f& v2 = *reinterpret_cast<const hkVector4f*>(positions + triangle[2] * inputMesh.m_positions.m_stride);

            hkVector4f e1; e1.setSub(v1, v0);
            hkVector4f e2; e2.setSub(v2, v0);
            hkVector4f normal; normal.setCross(e1, e2);
            Method::scaleNormal(normal);

            hkMatrix4f& transform = transformsOut[i];
            transform.setCols(e1, e2, normal, v0);
            hkMatrix4f inverse;
            inverse.setInverse(transform, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
            transform = inverse;
        }
    }

public:
    hkArray<hkUint16> m_inputTrianglesSubset;
    hkArray<TriangleVertexPair> m_triangleVertexPairs;
    hkArray<hkUint16> m_triangleVertexStartForVertex;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
    hkEnum<ScaleNormalBehaviour, hkUint32> m_scaleNormalBehaviour;
    hkBool m_deformNormals;
    hkBool m_partialDeform;
};

// src: PC_PDB_2019 0x141eb2270
void hclMeshMeshDeformOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& outputMesh) const
{
    // Q14: restrict-qualified timer stream pointer, as the library's timer macro declares it
    hkMonitorStream* __restrict timerStream = hkMonitorStream::getInstancePtr();
    timerStream->addTimer("TtMesh Mesh Deform");

    int numTriangles = m_inputTrianglesSubset.getSize();
    if (numTriangles == 0)
    {
        numTriangles = inputMesh.m_triangles.m_numTriangles;
    }
    const int numVertices = m_endVertex - m_startVertex + 1;

    if (inputMesh.m_triangles.m_numTriangles == 0)
    {
        return;
    }

    hkLocalArray<hkMatrix4f> triangleTransforms(numTriangles);
    triangleTransforms.setSizeUnchecked(numTriangles);

    switch (m_scaleNormalBehaviour)
    {
    case SCALE_NORMAL_IGNORE:
        _buildTriangleTransforms<MethodIGNORE>(inputMesh, triangleTransforms);
        break;
    case SCALE_NORMAL_INVERT:
        _buildTriangleTransforms<MethodINVERT>(inputMesh, triangleTransforms);
        break;
    default:
        _buildTriangleTransforms<MethodAPPLY>(inputMesh, triangleTransforms);
        break;
    }

    hkMatrix4f inputToOutput;
    inputToOutput.setMulAffine(outputMesh.m_meshFromWorld, inputMesh.m_worldFromMesh);
    // Q14: unsigned counter: the loop guard tests for zero and the trip count is zero-extended
    for (hkUint32 i = 0; i < hkUint32(numTriangles); i++)
    {
        triangleTransforms[i].setMulAffine(inputToOutput, triangleTransforms[i]);
    }

    // Q14: the deform part in its own scope lets the parameters share the stack slot of the transform array
    {
        hclMeshMeshDeformParameters deformParams;
        deformParams.m_triangleTransforms = triangleTransforms.begin();
        deformParams.m_triangleVertexPairs = m_triangleVertexPairs.begin();
        deformParams.m_triangleVertexStartForVertex = m_triangleVertexStartForVertex.begin();

        hclBuffer fakeBuffer;
        fakeBuffer = outputMesh;
        // Q14: unsigned start vertex: the byte offset is zero-extended
        fakeBuffer.m_positions.m_bufferStart = static_cast<char*>(outputMesh.m_positions.m_bufferStart) + outputMesh.m_positions.m_stride * hkUint32(m_startVertex);
        fakeBuffer.m_positions.m_numElements = numVertices;
        fakeBuffer.m_normals.m_bufferStart = static_cast<char*>(outputMesh.m_normals.m_bufferStart) + outputMesh.m_normals.m_stride * hkUint32(m_startVertex);
        fakeBuffer.m_normals.m_numElements = numVertices;
        fakeBuffer.m_tangents.m_bufferStart = static_cast<char*>(outputMesh.m_tangents.m_bufferStart) + outputMesh.m_tangents.m_stride * hkUint32(m_startVertex);
        fakeBuffer.m_tangents.m_numElements = numVertices;
        fakeBuffer.m_biTangents.m_bufferStart = static_cast<char*>(outputMesh.m_biTangents.m_bufferStart) + outputMesh.m_biTangents.m_stride * hkUint32(m_startVertex);
        fakeBuffer.m_biTangents.m_numElements = numVertices;

        if (m_deformNormals)
        {
            if ((outputMesh.m_positions.m_flags & 1) && (outputMesh.m_normals.m_flags & 1))
            {
                _meshMesDeformGeneric<SimdMeshMeshDeformOutput, SimdMeshMeshDeformOutput>(deformParams, fakeBuffer);
            }
            else
            {
                _meshMesDeformGeneric<FloatMeshMeshDeformOutput, FloatMeshMeshDeformOutput>(deformParams, fakeBuffer);
            }
        }
        else
        {
            // Q14: negated test keeps the float path as the fall-through
            if (!(outputMesh.m_positions.m_flags & 1))
            {
                _meshMesDeformGeneric<FloatMeshMeshDeformOutput, EmptyMeshMeshDeformOutput>(deformParams, fakeBuffer);
            }
            else
            {
                _meshMesDeformGeneric<SimdMeshMeshDeformOutput, EmptyMeshMeshDeformOutput>(deformParams, fakeBuffer);
            }
        }

        hkMonitorStream::getInstancePtr()->addTimer("Et");
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
