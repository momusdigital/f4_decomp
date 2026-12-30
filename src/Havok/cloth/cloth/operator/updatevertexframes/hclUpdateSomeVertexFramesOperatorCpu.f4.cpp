// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e30020  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:187
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Q5: The kit lacks these cloth, monitor and stack-array declarations.
// Q14: The two complete class layouts follow the PC PDB. The helper names,
// monitor fields and partial buffer descriptors are inferred from their uses.
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }

    void addTimer(const char* name)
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

// Q14: array whose first storage comes from the thread's stack allocator
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->m_size = 0;
        }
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
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};


// Q14: reads the vertex vector of a float buffer of any stride
class FloatVertexFrameUpdateInput
{
public:
    FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}

    void getVector(const hkUint16& index, hkVector4f& vectorOut) const
    {
        vectorOut.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32*>(static_cast<const hkUint8*>(m_buffer.m_bufferStart) + m_buffer.m_stride * index));
    }

    hclVectorBuffer m_buffer;
};

// Q14: writes the three components of a vertex vector of a float buffer of any stride
class FloatVertexFrameUpdateOutput
{
public:
    FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}

    void setVector(int index, hkVector4fParameter vector)
    {
        vector.store<3, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkFloat32*>(static_cast<hkUint8*>(m_buffer.m_bufferStart) + m_buffer.m_stride * index));
    }

    hclVectorBuffer m_buffer;
};

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle, hkContainerHeapAllocator> m_involvedTriangles;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertices;
    hkArray<hkUint16, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertexToNormalID;
    hkArray<hkUint8, hkContainerHeapAllocator> m_triangleFlips;
    hkArray<hkUint16, hkContainerHeapAllocator> m_referenceVertices;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeCosAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeSinAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

protected:
    template <typename PositionsInput, typename NormalsOutput>
    void _execute_N(hclBuffer& meshInOut) const;
};

static_assert(sizeof(hclBuffer) == 0x110, "hclBuffer layout");
static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xc0, "operator layout");

static inline hkSimdFloat32 byteToReal(hkUint8 x)
{
    hkSimdFloat32 result;
    result = hkSimdFloat32(float(x));
    return result;
}

// src: PC_PDB_2019 0x141e30020
template <>
void hclUpdateSomeVertexFramesOperator::_execute_N<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const
{
    hkMonitorStream::getInstancePtr()->addTimer("TtUpdate Some Vertex Frames (N)");

    hkLocalArray<hkVector4f> normalsTmp(m_numUniqueNormalIDs);
    normalsTmp.setSize(m_numUniqueNormalIDs);
    hkString::memClear16(normalsTmp.begin(), m_numUniqueNormalIDs);

    FloatVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);

    const hkUint8* flips = m_triangleFlips.begin();
    const Triangle* triangles = m_involvedTriangles.begin();
    const int numBatches = m_involvedTriangles.getSize() >> 3;
    for (int b = 0; b < numBatches; b++)
    {
        hkMath::prefetch128(triangles + 8);

        const hkUint16* vertices = m_involvedVertices.begin();
        // Gather each triangle in index order 1, 2, 0 and load the positions in order 0, 1, 2.
        hkUint16 slots[8][3];

        const hkUint16 i01 = triangles[0].m_indices[1];
        slots[0][1] = vertices[i01];
        const hkUint16 i02 = triangles[0].m_indices[2];
        slots[0][2] = vertices[i02];
        const hkUint16 i00 = triangles[0].m_indices[0];
        slots[0][0] = vertices[i00];
        hkVector4f p00; positionsPlug.getVector(slots[0][0], p00);
        hkVector4f p01; positionsPlug.getVector(slots[0][1], p01);
        hkVector4f p02; positionsPlug.getVector(slots[0][2], p02);

        const hkUint16 i11 = triangles[1].m_indices[1];
        slots[1][1] = vertices[i11];
        const hkUint16 i12 = triangles[1].m_indices[2];
        slots[1][2] = vertices[i12];
        const hkUint16 i10 = triangles[1].m_indices[0];
        slots[1][0] = vertices[i10];
        hkVector4f p10; positionsPlug.getVector(slots[1][0], p10);
        hkVector4f p11; positionsPlug.getVector(slots[1][1], p11);
        hkVector4f p12; positionsPlug.getVector(slots[1][2], p12);

        const hkUint16 i21 = triangles[2].m_indices[1];
        slots[2][1] = vertices[i21];
        const hkUint16 i22 = triangles[2].m_indices[2];
        slots[2][2] = vertices[i22];
        const hkUint16 i20 = triangles[2].m_indices[0];
        slots[2][0] = vertices[i20];
        hkVector4f p20; positionsPlug.getVector(slots[2][0], p20);
        hkVector4f p21; positionsPlug.getVector(slots[2][1], p21);
        hkVector4f p22; positionsPlug.getVector(slots[2][2], p22);

        const hkUint16 i31 = triangles[3].m_indices[1];
        slots[3][1] = vertices[i31];
        const hkUint16 i32 = triangles[3].m_indices[2];
        slots[3][2] = vertices[i32];
        const hkUint16 i30 = triangles[3].m_indices[0];
        slots[3][0] = vertices[i30];
        hkVector4f p30; positionsPlug.getVector(slots[3][0], p30);
        hkVector4f p31; positionsPlug.getVector(slots[3][1], p31);
        hkVector4f p32; positionsPlug.getVector(slots[3][2], p32);

        const hkUint16 i41 = triangles[4].m_indices[1];
        slots[4][1] = vertices[i41];
        const hkUint16 i42 = triangles[4].m_indices[2];
        slots[4][2] = vertices[i42];
        const hkUint16 i40 = triangles[4].m_indices[0];
        slots[4][0] = vertices[i40];
        hkVector4f p40; positionsPlug.getVector(slots[4][0], p40);
        hkVector4f p41; positionsPlug.getVector(slots[4][1], p41);
        hkVector4f p42; positionsPlug.getVector(slots[4][2], p42);

        const hkUint16 i51 = triangles[5].m_indices[1];
        slots[5][1] = vertices[i51];
        const hkUint16 i52 = triangles[5].m_indices[2];
        slots[5][2] = vertices[i52];
        const hkUint16 i50 = triangles[5].m_indices[0];
        slots[5][0] = vertices[i50];
        hkVector4f p50; positionsPlug.getVector(slots[5][0], p50);
        hkVector4f p51; positionsPlug.getVector(slots[5][1], p51);
        hkVector4f p52; positionsPlug.getVector(slots[5][2], p52);

        const hkUint16 i61 = triangles[6].m_indices[1];
        slots[6][1] = vertices[i61];
        const hkUint16 i62 = triangles[6].m_indices[2];
        slots[6][2] = vertices[i62];
        const hkUint16 i60 = triangles[6].m_indices[0];
        slots[6][0] = vertices[i60];
        hkVector4f p60; positionsPlug.getVector(slots[6][0], p60);
        hkVector4f p61; positionsPlug.getVector(slots[6][1], p61);
        hkVector4f p62; positionsPlug.getVector(slots[6][2], p62);

        const hkUint16 i71 = triangles[7].m_indices[1];
        slots[7][1] = vertices[i71];
        const hkUint16 i72 = triangles[7].m_indices[2];
        slots[7][2] = vertices[i72];
        const hkUint16 i70 = triangles[7].m_indices[0];
        slots[7][0] = vertices[i70];
        hkVector4f p70; positionsPlug.getVector(slots[7][0], p70);
        hkVector4f p71; positionsPlug.getVector(slots[7][1], p71);
        hkVector4f p72; positionsPlug.getVector(slots[7][2], p72);

        p01.sub(p00);
        p11.sub(p10);
        p21.sub(p20);
        p31.sub(p30);
        p41.sub(p40);
        p51.sub(p50);
        p61.sub(p60);
        p71.sub(p70);
        p02.sub(p00);
        p12.sub(p10);
        p22.sub(p20);
        p32.sub(p30);
        p42.sub(p40);
        p52.sub(p50);
        p62.sub(p60);
        p72.sub(p70);

        hkVector4f n0; n0.setCross(p01, p02);
        hkVector4f n1; n1.setCross(p11, p12);
        hkVector4f n2; n2.setCross(p21, p22);
        hkVector4f n3; n3.setCross(p31, p32);
        hkVector4f n4; n4.setCross(p41, p42);
        hkVector4f n5; n5.setCross(p51, p52);
        hkVector4f n6; n6.setCross(p61, p62);
        hkVector4f n7; n7.setCross(p71, p72);

        // Q14: The high bit describes the first triangle. The observed scale is 4.0f,
        // so the two weights before normalization are 1 and -3. Separate results
        // for the first four products preserve the register use in the accumulation.
        const hkSimdFloat32 four(4.0f);
        const hkSimdFloat32& one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkUint8 flipBits = *flips;
        hkUint8 bits[8];
        bits[0] = hkUint8((flipBits >> 7) & 1);
        hkSimdFloat32 s0;
        s0.setSubMul(one, four, byteToReal(bits[0]));
        hkVector4f weighted0;
        weighted0.m_quad = _mm_mul_ps(n0.m_quad, s0.m_real);
        bits[1] = hkUint8((flipBits >> 6) & 1);
        hkSimdFloat32 s1;
        s1.setSubMul(one, four, byteToReal(bits[1]));
        hkVector4f weighted1;
        weighted1.m_quad = _mm_mul_ps(n1.m_quad, s1.m_real);
        bits[2] = hkUint8((flipBits >> 5) & 1);
        hkSimdFloat32 s2;
        s2.setSubMul(one, four, byteToReal(bits[2]));
        hkVector4f weighted2;
        weighted2.m_quad = _mm_mul_ps(n2.m_quad, s2.m_real);
        bits[3] = hkUint8((flipBits >> 4) & 1);
        hkSimdFloat32 s3;
        s3.setSubMul(one, four, byteToReal(bits[3]));
        hkVector4f weighted3;
        weighted3.m_quad = _mm_mul_ps(n3.m_quad, s3.m_real);
        bits[4] = hkUint8((flipBits >> 3) & 1);
        hkSimdFloat32 s4;
        s4.setSubMul(one, four, byteToReal(bits[4]));
        n4.setMul(s4, n4);
        bits[5] = hkUint8((flipBits >> 2) & 1);
        hkSimdFloat32 s5;
        s5.setSubMul(one, four, byteToReal(bits[5]));
        n5.setMul(s5, n5);
        bits[6] = hkUint8((flipBits >> 1) & 1);
        hkSimdFloat32 s6;
        s6.setSubMul(one, four, byteToReal(bits[6]));
        n6.setMul(s6, n6);
        bits[7] = hkUint8((flipBits >> 0) & 1);
        hkSimdFloat32 s7;
        s7.setSubMul(one, four, byteToReal(bits[7]));
        n7.setMul(s7, n7);

        normalsTmp[m_involvedVertexToNormalID[i00]].add(weighted0);
        normalsTmp[m_involvedVertexToNormalID[i01]].add(weighted0);
        normalsTmp[m_involvedVertexToNormalID[i02]].add(weighted0);
        normalsTmp[m_involvedVertexToNormalID[i10]].add(weighted1);
        normalsTmp[m_involvedVertexToNormalID[i11]].add(weighted1);
        normalsTmp[m_involvedVertexToNormalID[i12]].add(weighted1);
        normalsTmp[m_involvedVertexToNormalID[i20]].add(weighted2);
        normalsTmp[m_involvedVertexToNormalID[i21]].add(weighted2);
        normalsTmp[m_involvedVertexToNormalID[i22]].add(weighted2);
        normalsTmp[m_involvedVertexToNormalID[i30]].add(weighted3);
        normalsTmp[m_involvedVertexToNormalID[i31]].add(weighted3);
        normalsTmp[m_involvedVertexToNormalID[i32]].add(weighted3);
        normalsTmp[m_involvedVertexToNormalID[i40]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i41]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i42]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i50]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i51]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i52]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i60]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i61]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i62]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i70]].add(n7);
        normalsTmp[m_involvedVertexToNormalID[i71]].add(n7);
        normalsTmp[m_involvedVertexToNormalID[i72]].add(n7);

        triangles += 8;
        flips++;
    }

    // Read one bit at a time from the partial final batch.
    const int rest = m_involvedTriangles.getSize() % 8;
    for (hkUint8 i = 0; i < rest; ++i)
    {
        const hkUint16* vertexMap = m_involvedVertices.begin();
        hkUint16 ids[3];
        ids[1] = triangles->m_indices[1];
        const hkUint16 s1 = vertexMap[ids[1]];
        ids[2] = triangles->m_indices[2];
        const hkUint16 s2 = vertexMap[ids[2]];
        ids[0] = triangles->m_indices[0];
        const hkUint16 s0 = vertexMap[ids[0]];
        hkVector4f p0; positionsPlug.getVector(s0, p0);
        hkVector4f p1; positionsPlug.getVector(s1, p1);
        hkVector4f p2; positionsPlug.getVector(s2, p2);
        p1.sub(p0);
        p2.sub(p0);
        hkVector4f n; n.setCross(p1, p2);
        const int index = 7 - i;
        hkUint8 bit[1];
        bit[0] = hkUint8(1 << index) & *flips;
        bit[0] >>= index;
        hkSimdFloat32 factor;
        factor.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), hkSimdFloat32(4.0f) * byteToReal(bit[0]));
        n.setMul(factor, n);
        normalsTmp[m_involvedVertexToNormalID[ids[0]]].add(n);
        normalsTmp[m_involvedVertexToNormalID[ids[1]]].add(n);
        normalsTmp[m_involvedVertexToNormalID[ids[2]]].add(n);
        triangles++;
    }

    hkUint32 nid = 0;
    const hkUint32 numNormalBatches = m_numUniqueNormalIDs / 4;
    for (hkUint32 b = 0; b < numNormalBatches; b++)
    {
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }
    for (hkUint32 i = 0; i < m_numUniqueNormalIDs % 4; i++)
    {
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    FloatVertexFrameUpdateOutput normalsPlug(meshInOut.m_normals);
    for (int s = 0; s < m_selectionVertexToInvolvedVertex.getSize(); s++)
    {
        const hkUint16 involved = m_selectionVertexToInvolvedVertex[s];
        const hkUint16 normalID = m_involvedVertexToNormalID[involved];
        normalsPlug.setVector(m_involvedVertices[involved], normalsTmp[normalID]);
    }

    hkMonitorStream::getInstancePtr()->addTimer("Et");
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e30f80  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:187
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclUpdateSomeVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Q5: the kit has no cloth operator, buffer, monitor or local-array declarations.
// Q14: local helper names and the visible parts of the monitor and buffer
// descriptors are inferred. The two complete class layouts follow the PC PDB.
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }

    void addTimer(const char* name)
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

// Q14: array whose first storage comes from the thread's stack allocator
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->m_size = 0;
        }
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
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};


// Q14: reads a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateInput
{
public:
    SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}

    void getVector(const hkUint32& index, hkVector4f& vectorOut) const
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(static_cast<const hkUint8*>(m_buffer.m_bufferStart) + hkLong(index) * m_buffer.m_stride);
    }

    hclVectorBuffer m_buffer;
};

// Q14: writes a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateOutput
{
public:
    SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}

    void setVector(hkUint32 index, hkVector4fParameter vector)
    {
        *reinterpret_cast<hkVector4f*>(static_cast<hkUint8*>(m_buffer.m_bufferStart) + hkLong(index) * m_buffer.m_stride) = vector;
    }

    hclVectorBuffer m_buffer;
};

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle, hkContainerHeapAllocator> m_involvedTriangles;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertices;
    hkArray<hkUint16, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertexToNormalID;
    hkArray<hkUint8, hkContainerHeapAllocator> m_triangleFlips;
    hkArray<hkUint16, hkContainerHeapAllocator> m_referenceVertices;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeCosAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeSinAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

protected:
    template <typename PositionsInput, typename NormalsOutput>
    void _execute_N(hclBuffer& meshInOut) const;
};

static_assert(sizeof(hclBuffer) == 0x110, "hclBuffer layout");
static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xc0, "operator layout");

// Q14: each packed bit is broadcast as a float. The scale in the original
// image is 4.0f, so a set bit contributes a weight of -3 before normalization.
inline void makeFlipFactor(hkUint8 bit, hkVector4fParameter unit, const hkSimdFloat32& scale, hkVector4f& result)
{
    result.m_quad = _mm_set1_ps((hkReal)bit);
    result.mul(scale);
    result.setSub(unit, result);
}

// src: PC_PDB_2019 0x141e30f80
template <>
void hclUpdateSomeVertexFramesOperator::_execute_N<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const
{
    hkMonitorStream::getInstancePtr()->addTimer("TtUpdate Some Vertex Frames (N)");

    hkLocalArray<hkVector4f> normalsTmp(m_numUniqueNormalIDs);
    normalsTmp.setSize(m_numUniqueNormalIDs);
    hkString::memClear16(normalsTmp.begin(), m_numUniqueNormalIDs);

    SimdVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);

    const hkVector4f& unit = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkUint8* flips = m_triangleFlips.begin();
    const Triangle* triangles = m_involvedTriangles.begin();
    const int numBatches = m_involvedTriangles.getSize() >> 3;
    for (int b = 0; b < numBatches; b++)
    {
        hkMath::prefetch128(triangles + 8);

        // Q14: unroll eight triangles, gathering one corner at a time.
        // Local ordering and the flip-factor arguments affect register allocation.
        const hkUint16 i00 = triangles[0].m_indices[0];
        hkVector4f p00; positionsPlug.getVector(m_involvedVertices[i00], p00);
        const hkUint16 i10 = triangles[1].m_indices[0];
        hkVector4f p10; positionsPlug.getVector(m_involvedVertices[i10], p10);
        const hkUint16 i20 = triangles[2].m_indices[0];
        hkVector4f p20; positionsPlug.getVector(m_involvedVertices[i20], p20);
        const hkUint16 i30 = triangles[3].m_indices[0];
        hkVector4f p30; positionsPlug.getVector(m_involvedVertices[i30], p30);
        const hkUint16 i40 = triangles[4].m_indices[0];
        hkVector4f p40; positionsPlug.getVector(m_involvedVertices[i40], p40);
        const hkUint16 i50 = triangles[5].m_indices[0];
        hkVector4f p50; positionsPlug.getVector(m_involvedVertices[i50], p50);
        const hkUint16 i60 = triangles[6].m_indices[0];
        hkVector4f p60; positionsPlug.getVector(m_involvedVertices[i60], p60);
        const hkUint16 i70 = triangles[7].m_indices[0];
        hkVector4f p70; positionsPlug.getVector(m_involvedVertices[i70], p70);

        const hkUint16 i01 = triangles[0].m_indices[1];
        hkVector4f e01; positionsPlug.getVector(m_involvedVertices[i01], e01);
        const hkUint16 i11 = triangles[1].m_indices[1];
        hkVector4f e11; positionsPlug.getVector(m_involvedVertices[i11], e11);
        const hkUint16 i21 = triangles[2].m_indices[1];
        hkVector4f e21; positionsPlug.getVector(m_involvedVertices[i21], e21);
        const hkUint16 i31 = triangles[3].m_indices[1];
        hkVector4f e31; positionsPlug.getVector(m_involvedVertices[i31], e31);
        const hkUint16 i41 = triangles[4].m_indices[1];
        hkVector4f e41; positionsPlug.getVector(m_involvedVertices[i41], e41);
        const hkUint16 i51 = triangles[5].m_indices[1];
        hkVector4f e51; positionsPlug.getVector(m_involvedVertices[i51], e51);
        const hkUint16 i61 = triangles[6].m_indices[1];
        hkVector4f e61; positionsPlug.getVector(m_involvedVertices[i61], e61);
        const hkUint16 i71 = triangles[7].m_indices[1];
        hkVector4f e71; positionsPlug.getVector(m_involvedVertices[i71], e71);

        const hkUint16 i02 = triangles[0].m_indices[2];
        hkVector4f e02; positionsPlug.getVector(m_involvedVertices[i02], e02);
        const hkUint16 i12 = triangles[1].m_indices[2];
        hkVector4f e12; positionsPlug.getVector(m_involvedVertices[i12], e12);
        const hkUint16 i22 = triangles[2].m_indices[2];
        hkVector4f e22; positionsPlug.getVector(m_involvedVertices[i22], e22);
        const hkUint16 i32 = triangles[3].m_indices[2];
        hkVector4f e32; positionsPlug.getVector(m_involvedVertices[i32], e32);
        const hkUint16 i42 = triangles[4].m_indices[2];
        hkVector4f e42; positionsPlug.getVector(m_involvedVertices[i42], e42);
        const hkUint16 i52 = triangles[5].m_indices[2];
        hkVector4f e52; positionsPlug.getVector(m_involvedVertices[i52], e52);
        const hkUint16 i62 = triangles[6].m_indices[2];
        hkVector4f e62; positionsPlug.getVector(m_involvedVertices[i62], e62);
        const hkUint16 i72 = triangles[7].m_indices[2];
        hkVector4f e72; positionsPlug.getVector(m_involvedVertices[i72], e72);

        e01.sub(p00);
        e11.sub(p10);
        e21.sub(p20);
        e31.sub(p30);
        e41.sub(p40);
        e51.sub(p50);
        e61.sub(p60);
        e71.sub(p70);
        e02.sub(p00);
        e12.sub(p10);
        e22.sub(p20);
        e32.sub(p30);
        e42.sub(p40);
        e52.sub(p50);
        e62.sub(p60);
        e72.sub(p70);

        hkVector4f n0; n0.setCross(e01, e02);
        hkVector4f n1; n1.setCross(e11, e12);
        hkVector4f n2; n2.setCross(e21, e22);
        hkVector4f n3; n3.setCross(e31, e32);
        hkVector4f n4; n4.setCross(e41, e42);
        hkVector4f n5; n5.setCross(e51, e52);
        hkVector4f n6; n6.setCross(e61, e62);
        hkVector4f n7; n7.setCross(e71, e72);

        const hkSimdFloat32 scale = hkSimdFloat32(4.0f);
        const hkUint8 flipBits = *flips;
        hkUint8 bit[8];  // The first triangle occupies the high bit.
        hkVector4f f0;
        bit[0] = hkUint8((flipBits & (1 << 7)) >> 7);
        makeFlipFactor(bit[0], unit, scale, f0);
        n0.mul(f0);
        hkVector4f f1;
        bit[1] = hkUint8((flipBits & (1 << 6)) >> 6);
        makeFlipFactor(bit[1], unit, scale, f1);
        n1.mul(f1);
        hkVector4f f2;
        bit[2] = hkUint8((flipBits & (1 << 5)) >> 5);
        makeFlipFactor(bit[2], unit, scale, f2);
        n2.mul(f2);
        hkVector4f f3;
        bit[3] = hkUint8((flipBits & (1 << 4)) >> 4);
        makeFlipFactor(bit[3], unit, scale, f3);
        n3.mul(f3);
        hkVector4f f4;
        bit[4] = hkUint8((flipBits & (1 << 3)) >> 3);
        makeFlipFactor(bit[4], unit, scale, f4);
        n4.mul(f4);
        hkVector4f f5;
        bit[5] = hkUint8((flipBits & (1 << 2)) >> 2);
        makeFlipFactor(bit[5], unit, scale, f5);
        n5.mul(f5);
        hkVector4f f6;
        bit[6] = hkUint8((flipBits & (1 << 1)) >> 1);
        makeFlipFactor(bit[6], unit, scale, f6);
        n6.mul(f6);
        hkVector4f f7;
        bit[7] = hkUint8((flipBits & (1 << 0)) >> 0);
        makeFlipFactor(bit[7], unit, scale, f7);
        n7.mul(f7);

        normalsTmp[m_involvedVertexToNormalID[i00]].add(n0);
        normalsTmp[m_involvedVertexToNormalID[i01]].add(n0);
        normalsTmp[m_involvedVertexToNormalID[i02]].add(n0);
        normalsTmp[m_involvedVertexToNormalID[i10]].add(n1);
        normalsTmp[m_involvedVertexToNormalID[i11]].add(n1);
        normalsTmp[m_involvedVertexToNormalID[i12]].add(n1);
        normalsTmp[m_involvedVertexToNormalID[i20]].add(n2);
        normalsTmp[m_involvedVertexToNormalID[i21]].add(n2);
        normalsTmp[m_involvedVertexToNormalID[i22]].add(n2);
        normalsTmp[m_involvedVertexToNormalID[i30]].add(n3);
        normalsTmp[m_involvedVertexToNormalID[i31]].add(n3);
        normalsTmp[m_involvedVertexToNormalID[i32]].add(n3);
        normalsTmp[m_involvedVertexToNormalID[i40]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i41]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i42]].add(n4);
        normalsTmp[m_involvedVertexToNormalID[i50]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i51]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i52]].add(n5);
        normalsTmp[m_involvedVertexToNormalID[i60]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i61]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i62]].add(n6);
        normalsTmp[m_involvedVertexToNormalID[i70]].add(n7);
        normalsTmp[m_involvedVertexToNormalID[i71]].add(n7);
        normalsTmp[m_involvedVertexToNormalID[i72]].add(n7);

        flips++;
        triangles += 8;
    }

    // Only the leading bits of the last byte are used for the remaining triangles.
    const int rest = m_involvedTriangles.getSize() % 8;
    for (hkUint8 i = 0; i < rest; i++)
    {
        const hkSimdFloat32 scale = hkSimdFloat32(4.0f);
        const hkUint16 i0 = triangles->m_indices[0];
        const hkUint16 i1 = triangles->m_indices[1];
        const hkUint16 i2 = triangles->m_indices[2];
        hkVector4f p0; positionsPlug.getVector(m_involvedVertices[i0], p0);
        hkVector4f e1; positionsPlug.getVector(m_involvedVertices[i1], e1); e1.sub(p0);
        hkVector4f e2; positionsPlug.getVector(m_involvedVertices[i2], e2); e2.sub(p0);
        hkVector4f n; n.setCross(e1, e2);

        const int flipShift = 7 - i;
        hkUint8 bit = hkUint8(1 << flipShift);
        bit = hkUint8(bit & *flips);
        bit = hkUint8(bit >> flipShift);
        hkVector4f f;
        makeFlipFactor(bit, unit, scale, f);
        f.mul(n);
        normalsTmp[m_involvedVertexToNormalID[i0]].add(f);
        normalsTmp[m_involvedVertexToNormalID[i1]].add(f);
        normalsTmp[m_involvedVertexToNormalID[i2]].add(f);
        triangles++;
    }

    hkUint32 nid = 0;
    const hkUint32 numNormalBatches = m_numUniqueNormalIDs / 4;
    for (hkUint32 b = 0; b < numNormalBatches; b++)
    {
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }
    for (hkUint32 i = 0; i < m_numUniqueNormalIDs % 4; i++)
    {
        normalsTmp[nid++].normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    SimdVertexFrameUpdateOutput normalsPlug(meshInOut.m_normals);
    for (int s = 0; s < m_selectionVertexToInvolvedVertex.getSize(); s++)
    {
        const hkUint16 involved = m_selectionVertexToInvolvedVertex[s];
        const hkUint16 normalID = m_involvedVertexToNormalID[involved];
        normalsPlug.setVector(m_involvedVertices[involved], normalsTmp[normalID]);
    }

    hkMonitorStream::getInstancePtr()->addTimer("Et");
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
