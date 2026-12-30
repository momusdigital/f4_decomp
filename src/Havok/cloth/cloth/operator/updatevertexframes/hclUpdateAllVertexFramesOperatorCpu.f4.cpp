// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e284c0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:171
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput {
#define HK_DISABLE_MATH_CONSTRUCTORS 1

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline char* __cdecl getStart() { return m_start.val(); }
    __forceinline char* __cdecl getEnd() { return m_end.val(); }
    __forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline char* __cdecl getCapacity() { return m_capacity.val(); }

    __forceinline hkBool __cdecl memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    __forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd( reinterpret_cast<char*>(h + 1) ); } }

#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, "T", OBJECT ); }
#define HK_TIMER_END( ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", "E", 0 ); }

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

enum hclOperatorType
{
    HCL_OPERATOR_INVALID = 0,
    HCL_OPERATOR_UPDATE_ALL_VERTEX_FRAMES = 12
};


struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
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
    hkUint32 m_currentShadowIndex;
};

class hclBufferUtils
{
public:
    static __forceinline void* getVectorStart(const hclVectorBuffer& buffer, hkUint16 index)
    {
        return hkAddByteOffset(buffer.m_bufferStart, static_cast<int>(index) * static_cast<int>(buffer.m_stride));
    }

    static __forceinline void getVector(const hclVectorBuffer& buffer, const void* ptr, hkVector4f& v)
    {
        v.load<4, HK_IO_NATIVE_ALIGNED>(static_cast<const hkFloat32*>(ptr));
    }

    static __forceinline void getVector(const hclVectorBuffer& buffer, hkUint16 index, hkVector4f& v)
    {
        getVector(buffer, getVectorStart(buffer, index), v);
    }

    static __forceinline void setVector(const hclVectorBuffer& buffer, void* ptr, const hkVector4f& v)
    {
        v.store<3, HK_IO_NATIVE_ALIGNED>(static_cast<hkFloat32*>(ptr));
    }

    static __forceinline void getTriangleIndices(
        const hclTriangleBuffer& triangleBuffer, const void* triangleStart,
        hkUint16& i0, hkUint16& i1, hkUint16& i2)
    {
        if (triangleBuffer.m_use16BitsIndices)
        {
            const hkUint16* idx = static_cast<const hkUint16*>(triangleStart);
            i0 = idx[0];
            i1 = idx[1];
            i2 = idx[2];
        }
        else
        {
            const hkUint32* idx = static_cast<const hkUint32*>(triangleStart);
            i0 = static_cast<hkUint16>(idx[0]);
            i1 = static_cast<hkUint16>(idx[1]);
            i2 = static_cast<hkUint16>(idx[2]);
        }
    }
};

class FloatVertexFrameUpdateInput
{
public:
    static __forceinline void getVector(hkUint16 vertexIndex, hkVector4f& v, const hclVectorBuffer& buffer)
    {
        hclBufferUtils::getVector(buffer, vertexIndex, v);
    }
};

class FloatVertexFrameUpdateOutput
{
public:
    static __forceinline void setVector(void* ptr, const hkVector4f& v, const hclVectorBuffer& buffer)
    {
        hclBufferUtils::setVector(buffer, ptr, v);
    }

    static __forceinline void setVector(hkUint16 vertexIndex, const hkVector4f& v, const hclVectorBuffer& buffer)
    {
        hkFloat32* ptr = static_cast<hkFloat32*>(
            hkAddByteOffset(buffer.m_bufferStart, static_cast<int>(vertexIndex) * static_cast<int>(buffer.m_stride)));
        v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
    }
};


class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
    hkArray<hkUint16, hkContainerHeapAllocator> m_vertToNormalID;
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
    template <typename Input, typename Output>
    void _execute_N(hclBuffer& meshInOut) const;
};

static __forceinline void flipNormal(hkVector4f& normal, hkUint8 flipBit)
{
    hkVector4f f;
    f.setAll(static_cast<hkReal>(flipBit));
    hkVector4f four;
    four.setAll(4.0f);
    f.setMul(f, four);
    hkVector4f sign;
    sign.setConstant<HK_QUADREAL_1>();
    sign.sub(f);
    normal.mul(sign);
}

static __forceinline void flipNormals8(
    hkVector4f& n0, hkVector4f& n1, hkVector4f& n2, hkVector4f& n3,
    hkVector4f& n4, hkVector4f& n5, hkVector4f& n6, hkVector4f& n7,
    hkUint8 flips)
{
    flipNormal(n0, static_cast<hkUint8>((flips & (1 << 7)) >> 7));
    flipNormal(n1, static_cast<hkUint8>((flips & (1 << 6)) >> 6));
    flipNormal(n2, static_cast<hkUint8>((flips & (1 << 5)) >> 5));
    flipNormal(n3, static_cast<hkUint8>((flips & (1 << 4)) >> 4));
    flipNormal(n4, static_cast<hkUint8>((flips & (1 << 3)) >> 3));
    flipNormal(n5, static_cast<hkUint8>((flips & (1 << 2)) >> 2));
    flipNormal(n6, static_cast<hkUint8>((flips & (1 << 1)) >> 1));
    flipNormal(n7, static_cast<hkUint8>((flips & (1 << 0)) >> 0));
}

// src: PC_PDB_2019 0x141e284c0
template <typename Input, typename Output>
void hclUpdateAllVertexFramesOperator::_execute_N(hclBuffer& meshInOut) const
{
    HK_TIMER_BEGIN("Update All Vertex Frames (N)", 0);

    hkLocalArray<hkVector4f> normalsTmp(m_numUniqueNormalIDs);
    normalsTmp.setSize(m_numUniqueNormalIDs);
    hkString::memClear16(normalsTmp.begin(), m_numUniqueNormalIDs);

    {
        const int triangleStride = meshInOut.m_triangles.m_stride;
        const hclVectorBuffer positionsPlug = meshInOut.m_positions;
        const int numTriangles = meshInOut.m_triangles.m_numElements;
        const hclTriangleBuffer trianglePlug = meshInOut.m_triangles;

        const void* trianglePtr = trianglePlug.m_bufferStart;
        const hkUint8* __restrict triangleFlipsPtr = m_triangleFlips.begin();
        const int numBlocks = numTriangles >> 3;
        const int stride2 = 2 * triangleStride;
        const int stride3 = 3 * triangleStride;
        const int stride4 = 4 * triangleStride;
        const int stride5 = 5 * triangleStride;
        const int stride6 = 6 * triangleStride;
        const int stride7 = 7 * triangleStride;
        const int stride8 = 8 * triangleStride;

        for (int i = 0; i < numBlocks; ++i)
        {
            const void* nextTrianglePtr = hkAddByteOffsetConst(trianglePtr, stride8);
            hkMath::prefetch128(nextTrianglePtr);

            hkUint16 i0_0, i0_1, i0_2;
            hkUint16 i1_0, i1_1, i1_2;
            hkUint16 i2_0, i2_1, i2_2;
            hkUint16 i3_0, i3_1, i3_2;
            hkUint16 i4_0, i4_1, i4_2;
            hkUint16 i5_0, i5_1, i5_2;
            hkUint16 i6_0, i6_1, i6_2;
            hkUint16 i7_0, i7_1, i7_2;

            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, trianglePtr, i0_0, i0_1, i0_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, triangleStride), i1_0, i1_1, i1_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride2), i2_0, i2_1, i2_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride3), i3_0, i3_1, i3_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride4), i4_0, i4_1, i4_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride5), i5_0, i5_1, i5_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride6), i6_0, i6_1, i6_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride7), i7_0, i7_1, i7_2);

            hkVector4f p0_0, p0_1, p0_2;
            hkVector4f p1_0, p1_1, p1_2;
            hkVector4f p2_0, p2_1, p2_2;
            hkVector4f p3_0, p3_1, p3_2;
            hkVector4f p4_0, p4_1, p4_2;
            hkVector4f p5_0, p5_1, p5_2;
            hkVector4f p6_0, p6_1, p6_2;
            hkVector4f p7_0, p7_1, p7_2;

            Input::getVector(i0_0, p0_0, positionsPlug);
            Input::getVector(i0_1, p0_1, positionsPlug);
            Input::getVector(i0_2, p0_2, positionsPlug);

            Input::getVector(i1_0, p1_0, positionsPlug);
            Input::getVector(i1_1, p1_1, positionsPlug);
            Input::getVector(i1_2, p1_2, positionsPlug);

            Input::getVector(i2_0, p2_0, positionsPlug);
            Input::getVector(i2_1, p2_1, positionsPlug);
            Input::getVector(i2_2, p2_2, positionsPlug);

            Input::getVector(i3_0, p3_0, positionsPlug);
            Input::getVector(i3_1, p3_1, positionsPlug);
            Input::getVector(i3_2, p3_2, positionsPlug);

            Input::getVector(i4_0, p4_0, positionsPlug);
            Input::getVector(i4_1, p4_1, positionsPlug);
            Input::getVector(i4_2, p4_2, positionsPlug);

            Input::getVector(i5_0, p5_0, positionsPlug);
            Input::getVector(i5_1, p5_1, positionsPlug);
            Input::getVector(i5_2, p5_2, positionsPlug);

            Input::getVector(i6_0, p6_0, positionsPlug);
            Input::getVector(i6_1, p6_1, positionsPlug);
            Input::getVector(i6_2, p6_2, positionsPlug);

            Input::getVector(i7_0, p7_0, positionsPlug);
            Input::getVector(i7_1, p7_1, positionsPlug);
            Input::getVector(i7_2, p7_2, positionsPlug);

            hkVector4f e0_0, e1_0, e2_0, e3_0, e4_0, e5_0, e6_0, e7_0;
            e0_0.setSub(p0_1, p0_0);
            e1_0.setSub(p1_1, p1_0);
            e2_0.setSub(p2_1, p2_0);
            e3_0.setSub(p3_1, p3_0);
            e4_0.setSub(p4_1, p4_0);
            e5_0.setSub(p5_1, p5_0);
            e6_0.setSub(p6_1, p6_0);
            e7_0.setSub(p7_1, p7_0);

            hkVector4f e0_1, e1_1, e2_1, e3_1, e4_1, e5_1, e6_1, e7_1;
            e0_1.setSub(p0_2, p0_0);
            e1_1.setSub(p1_2, p1_0);
            e2_1.setSub(p2_2, p2_0);
            e3_1.setSub(p3_2, p3_0);
            e4_1.setSub(p4_2, p4_0);
            e5_1.setSub(p5_2, p5_0);
            e6_1.setSub(p6_2, p6_0);
            e7_1.setSub(p7_2, p7_0);

            hkVector4f n0, n1, n2, n3, n4, n5, n6, n7;
            n0.setCross(e0_0, e0_1);
            n1.setCross(e1_0, e1_1);
            n2.setCross(e2_0, e2_1);
            n3.setCross(e3_0, e3_1);
            n4.setCross(e4_0, e4_1);
            n5.setCross(e5_0, e5_1);
            n6.setCross(e6_0, e6_1);
            n7.setCross(e7_0, e7_1);

            const hkUint8 flips = *triangleFlipsPtr;
            flipNormals8(n0, n1, n2, n3, n4, n5, n6, n7, flips);

            normalsTmp[m_vertToNormalID[i0_0]].add(n0);
            normalsTmp[m_vertToNormalID[i0_1]].add(n0);
            normalsTmp[m_vertToNormalID[i0_2]].add(n0);

            normalsTmp[m_vertToNormalID[i1_0]].add(n1);
            normalsTmp[m_vertToNormalID[i1_1]].add(n1);
            normalsTmp[m_vertToNormalID[i1_2]].add(n1);

            normalsTmp[m_vertToNormalID[i2_0]].add(n2);
            normalsTmp[m_vertToNormalID[i2_1]].add(n2);
            normalsTmp[m_vertToNormalID[i2_2]].add(n2);

            normalsTmp[m_vertToNormalID[i3_0]].add(n3);
            normalsTmp[m_vertToNormalID[i3_1]].add(n3);
            normalsTmp[m_vertToNormalID[i3_2]].add(n3);

            normalsTmp[m_vertToNormalID[i4_0]].add(n4);
            normalsTmp[m_vertToNormalID[i4_1]].add(n4);
            normalsTmp[m_vertToNormalID[i4_2]].add(n4);

            normalsTmp[m_vertToNormalID[i5_0]].add(n5);
            normalsTmp[m_vertToNormalID[i5_1]].add(n5);
            normalsTmp[m_vertToNormalID[i5_2]].add(n5);

            normalsTmp[m_vertToNormalID[i6_0]].add(n6);
            normalsTmp[m_vertToNormalID[i6_1]].add(n6);
            normalsTmp[m_vertToNormalID[i6_2]].add(n6);

            normalsTmp[m_vertToNormalID[i7_0]].add(n7);
            normalsTmp[m_vertToNormalID[i7_1]].add(n7);
            normalsTmp[m_vertToNormalID[i7_2]].add(n7);

            trianglePtr = nextTrianglePtr;
            triangleFlipsPtr++;
        }

        const hkUint8 numRemaining = static_cast<hkUint8>(static_cast<hkUint8>(numTriangles) % 8);
        for (hkUint8 i = 0; i < numRemaining; ++i)
        {
            hkUint16 i0, i1, i2;
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, trianglePtr, i0, i1, i2);

            hkVector4f p0, p1, p2;
            Input::getVector(i0, p0, positionsPlug);
            Input::getVector(i1, p1, positionsPlug);
            Input::getVector(i2, p2, positionsPlug);

            hkVector4f e0, e1, n;
            e0.setSub(p1, p0);
            e1.setSub(p2, p0);
            n.setCross(e0, e1);

            hkUint8 flipBit = (*triangleFlipsPtr) & (1 << (7 - i));
            flipBit >>= (7 - i);
            flipNormal(n, flipBit);

            normalsTmp[m_vertToNormalID[i0]].add(n);
            normalsTmp[m_vertToNormalID[i1]].add(n);
            normalsTmp[m_vertToNormalID[i2]].add(n);

            trianglePtr = hkAddByteOffsetConst(trianglePtr, triangleStride);
        }
    }

    {
        hkUint32 normalIdx = 0;
        const hkUint32 numBlocks = m_numUniqueNormalIDs >> 3;
        for (hkUint32 i = 0; i < numBlocks; ++i)
        {
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
        }
        for (hkUint32 i = 0; i < (m_numUniqueNormalIDs % 8); ++i)
        {
            normalsTmp[normalIdx++].fastNormalize3();
        }
    }

    {
        const hclVectorBuffer normalsPlug = meshInOut.m_normals;
        void* __restrict normalPtr = normalsPlug.m_bufferStart;
        const hkUint8 normalStride = normalsPlug.m_stride;
        const int numVertices = meshInOut.m_positions.m_numElements;
        for (int i = 0; i < numVertices; ++i)
        {
            const hkUint16 normalID = m_vertToNormalID[i];
            Output::setVector(normalPtr, normalsTmp[normalID], normalsPlug);
            normalPtr = hkAddByteOffset(normalPtr, normalStride);
        }
    }

    HK_TIMER_END();
}

template void hclUpdateAllVertexFramesOperator::_execute_N<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141e29610  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:171
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hclUpdateAllVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput {
#define HK_DISABLE_MATH_CONSTRUCTORS 1

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline char* __cdecl getStart() { return m_start.val(); }
    __forceinline char* __cdecl getEnd() { return m_end.val(); }
    __forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline char* __cdecl getCapacity() { return m_capacity.val(); }

    __forceinline hkBool __cdecl memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    __forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd( reinterpret_cast<char*>(h + 1) ); } }

#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, "T", OBJECT ); }
#define HK_TIMER_END( ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", "E", 0 ); }

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

enum hclOperatorType
{
    HCL_OPERATOR_INVALID = 0,
    HCL_OPERATOR_UPDATE_ALL_VERTEX_FRAMES = 12
};


struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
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
    hkUint32 m_currentShadowIndex;
};

class hclBufferUtils
{
public:
    static __forceinline void* getVectorStart(const hclVectorBuffer& buffer, hkUint16 index)
    {
        return hkAddByteOffset(buffer.m_bufferStart, static_cast<int>(index) * static_cast<int>(buffer.m_stride));
    }

    static __forceinline void getVector(const hclVectorBuffer& buffer, const void* ptr, hkVector4f& v)
    {
        v.load<4, HK_IO_NATIVE_ALIGNED>(static_cast<const hkFloat32*>(ptr));
    }

    static __forceinline void getVector(const hclVectorBuffer& buffer, hkUint16 index, hkVector4f& v)
    {
        getVector(buffer, getVectorStart(buffer, index), v);
    }

    static __forceinline void setVector(const hclVectorBuffer& buffer, void* ptr, const hkVector4f& v)
    {
        v.store<3, HK_IO_NATIVE_ALIGNED>(static_cast<hkFloat32*>(ptr));
    }

    static __forceinline void getTriangleIndices(
        const hclTriangleBuffer& triangleBuffer, const void* triangleStart,
        hkUint16& i0, hkUint16& i1, hkUint16& i2)
    {
        if (triangleBuffer.m_use16BitsIndices)
        {
            const hkUint16* idx = static_cast<const hkUint16*>(triangleStart);
            i0 = idx[0];
            i1 = idx[1];
            i2 = idx[2];
        }
        else
        {
            const hkUint32* idx = static_cast<const hkUint32*>(triangleStart);
            i0 = static_cast<hkUint16>(idx[0]);
            i1 = static_cast<hkUint16>(idx[1]);
            i2 = static_cast<hkUint16>(idx[2]);
        }
    }
};

class SimdVertexFrameUpdateInput
{
public:
    static __forceinline void getVector(hkUint16 vertexIndex, hkVector4f& v, const hclVectorBuffer& buffer)
    {
        const hkVector4f* src = static_cast<const hkVector4f*>(
            hkAddByteOffsetConst(buffer.m_bufferStart, static_cast<hkUlong>(vertexIndex) * static_cast<hkUlong>(buffer.m_stride)));
        v = *src;
    }
};

class SimdVertexFrameUpdateOutput
{
public:
    static __forceinline void setVector(void* ptr, const hkVector4f& v, const hclVectorBuffer& buffer)
    {
        (void)buffer;
        *static_cast<hkVector4f*>(ptr) = v;
    }

    static __forceinline void setVector(hkUint16 vertexIndex, const hkVector4f& v, const hclVectorBuffer& buffer)
    {
        hkVector4f* ptr = static_cast<hkVector4f*>(
            hkAddByteOffset(buffer.m_bufferStart, static_cast<hkUlong>(vertexIndex) * static_cast<hkUlong>(buffer.m_stride)));
        *ptr = v;
    }
};


class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
    hkArray<hkUint16, hkContainerHeapAllocator> m_vertToNormalID;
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
    template <typename Input, typename Output>
    void _execute_N(hclBuffer& meshInOut) const;
};

static __forceinline void flipNormal(hkVector4f& normal, hkUint8 flipBit)
{
    hkVector4f f;
    f.setAll(static_cast<hkReal>(flipBit));
    hkVector4f four;
    four.setAll(4.0f);
    f.setMul(f, four);
    hkVector4f sign;
    sign.setConstant<HK_QUADREAL_1>();
    sign.sub(f);
    normal.mul(sign);
}

static __forceinline void flipNormals8(
    hkVector4f& n0, hkVector4f& n1, hkVector4f& n2, hkVector4f& n3,
    hkVector4f& n4, hkVector4f& n5, hkVector4f& n6, hkVector4f& n7,
    hkUint8 flips)
{
    flipNormal(n0, static_cast<hkUint8>((flips & (1 << 7)) >> 7));
    flipNormal(n1, static_cast<hkUint8>((flips & (1 << 6)) >> 6));
    flipNormal(n2, static_cast<hkUint8>((flips & (1 << 5)) >> 5));
    flipNormal(n3, static_cast<hkUint8>((flips & (1 << 4)) >> 4));
    flipNormal(n4, static_cast<hkUint8>((flips & (1 << 3)) >> 3));
    flipNormal(n5, static_cast<hkUint8>((flips & (1 << 2)) >> 2));
    flipNormal(n6, static_cast<hkUint8>((flips & (1 << 1)) >> 1));
    flipNormal(n7, static_cast<hkUint8>((flips & (1 << 0)) >> 0));
}

// src: PC_PDB_2019 0x141e29610
template <typename Input, typename Output>
void hclUpdateAllVertexFramesOperator::_execute_N(hclBuffer& meshInOut) const
{
    HK_TIMER_BEGIN("Update All Vertex Frames (N)", 0);

    hkLocalArray<hkVector4f> normalsTmp(m_numUniqueNormalIDs);
    normalsTmp.setSize(m_numUniqueNormalIDs);
    hkString::memClear16(normalsTmp.begin(), m_numUniqueNormalIDs);

    {
        const int triangleStride = meshInOut.m_triangles.m_stride;
        const hclVectorBuffer positionsPlug = meshInOut.m_positions;
        const int numTriangles = meshInOut.m_triangles.m_numElements;
        const hclTriangleBuffer trianglePlug = meshInOut.m_triangles;

        const void* trianglePtr = trianglePlug.m_bufferStart;
        const hkUint8* triangleFlipsPtr = m_triangleFlips.begin();
        const int numBlocks = numTriangles >> 3;
        const int stride2 = 2 * triangleStride;
        const int stride3 = 3 * triangleStride;
        const int stride4 = 4 * triangleStride;
        const int stride5 = 5 * triangleStride;
        const int stride6 = 6 * triangleStride;
        const int stride7 = 7 * triangleStride;
        const int stride8 = 8 * triangleStride;

        for (int i = 0; i < numBlocks; ++i)
        {
            const void* nextTrianglePtr = hkAddByteOffsetConst(trianglePtr, stride8);
            hkMath::prefetch128(nextTrianglePtr);

            hkUint16 i0_0, i0_1, i0_2;
            hkUint16 i1_0, i1_1, i1_2;
            hkUint16 i2_0, i2_1, i2_2;
            hkUint16 i3_0, i3_1, i3_2;
            hkUint16 i4_0, i4_1, i4_2;
            hkUint16 i5_0, i5_1, i5_2;
            hkUint16 i6_0, i6_1, i6_2;
            hkUint16 i7_0, i7_1, i7_2;

            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, trianglePtr, i0_0, i0_1, i0_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, triangleStride), i1_0, i1_1, i1_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride2), i2_0, i2_1, i2_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride3), i3_0, i3_1, i3_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride4), i4_0, i4_1, i4_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride5), i5_0, i5_1, i5_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride6), i6_0, i6_1, i6_2);
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, hkAddByteOffsetConst(trianglePtr, stride7), i7_0, i7_1, i7_2);

            hkVector4f p0_0, p0_1, p0_2;
            hkVector4f p1_0, p1_1, p1_2;
            hkVector4f p2_0, p2_1, p2_2;
            hkVector4f p3_0, p3_1, p3_2;
            hkVector4f p4_0, p4_1, p4_2;
            hkVector4f p5_0, p5_1, p5_2;
            hkVector4f p6_0, p6_1, p6_2;
            hkVector4f p7_0, p7_1, p7_2;

            Input::getVector(i0_0, p0_0, positionsPlug);
            Input::getVector(i0_1, p0_1, positionsPlug);
            Input::getVector(i0_2, p0_2, positionsPlug);

            Input::getVector(i1_0, p1_0, positionsPlug);
            Input::getVector(i1_1, p1_1, positionsPlug);
            Input::getVector(i1_2, p1_2, positionsPlug);

            Input::getVector(i2_0, p2_0, positionsPlug);
            Input::getVector(i2_1, p2_1, positionsPlug);
            Input::getVector(i2_2, p2_2, positionsPlug);

            Input::getVector(i3_0, p3_0, positionsPlug);
            Input::getVector(i3_1, p3_1, positionsPlug);
            Input::getVector(i3_2, p3_2, positionsPlug);

            Input::getVector(i4_0, p4_0, positionsPlug);
            Input::getVector(i4_1, p4_1, positionsPlug);
            Input::getVector(i4_2, p4_2, positionsPlug);

            Input::getVector(i5_0, p5_0, positionsPlug);
            Input::getVector(i5_1, p5_1, positionsPlug);
            Input::getVector(i5_2, p5_2, positionsPlug);

            Input::getVector(i6_0, p6_0, positionsPlug);
            Input::getVector(i6_1, p6_1, positionsPlug);
            Input::getVector(i6_2, p6_2, positionsPlug);

            Input::getVector(i7_0, p7_0, positionsPlug);
            Input::getVector(i7_1, p7_1, positionsPlug);
            Input::getVector(i7_2, p7_2, positionsPlug);

            hkVector4f e0_0, e1_0, e2_0, e3_0, e4_0, e5_0, e6_0, e7_0;
            e0_0.setSub(p0_1, p0_0);
            e1_0.setSub(p1_1, p1_0);
            e2_0.setSub(p2_1, p2_0);
            e3_0.setSub(p3_1, p3_0);
            e4_0.setSub(p4_1, p4_0);
            e5_0.setSub(p5_1, p5_0);
            e6_0.setSub(p6_1, p6_0);
            e7_0.setSub(p7_1, p7_0);

            hkVector4f e0_1, e1_1, e2_1, e3_1, e4_1, e5_1, e6_1, e7_1;
            e0_1.setSub(p0_2, p0_0);
            e1_1.setSub(p1_2, p1_0);
            e2_1.setSub(p2_2, p2_0);
            e3_1.setSub(p3_2, p3_0);
            e4_1.setSub(p4_2, p4_0);
            e5_1.setSub(p5_2, p5_0);
            e6_1.setSub(p6_2, p6_0);
            e7_1.setSub(p7_2, p7_0);

            hkVector4f n0, n1, n2, n3, n4, n5, n6, n7;
            n0.setCross(e0_0, e0_1);
            n1.setCross(e1_0, e1_1);
            n2.setCross(e2_0, e2_1);
            n3.setCross(e3_0, e3_1);
            n4.setCross(e4_0, e4_1);
            n5.setCross(e5_0, e5_1);
            n6.setCross(e6_0, e6_1);
            n7.setCross(e7_0, e7_1);

            const hkUint8 flips = *triangleFlipsPtr;
            flipNormals8(n0, n1, n2, n3, n4, n5, n6, n7, flips);

            normalsTmp[m_vertToNormalID[i0_0]].add(n0);
            normalsTmp[m_vertToNormalID[i0_1]].add(n0);
            normalsTmp[m_vertToNormalID[i0_2]].add(n0);

            normalsTmp[m_vertToNormalID[i1_0]].add(n1);
            normalsTmp[m_vertToNormalID[i1_1]].add(n1);
            normalsTmp[m_vertToNormalID[i1_2]].add(n1);

            normalsTmp[m_vertToNormalID[i2_0]].add(n2);
            normalsTmp[m_vertToNormalID[i2_1]].add(n2);
            normalsTmp[m_vertToNormalID[i2_2]].add(n2);

            normalsTmp[m_vertToNormalID[i3_0]].add(n3);
            normalsTmp[m_vertToNormalID[i3_1]].add(n3);
            normalsTmp[m_vertToNormalID[i3_2]].add(n3);

            normalsTmp[m_vertToNormalID[i4_0]].add(n4);
            normalsTmp[m_vertToNormalID[i4_1]].add(n4);
            normalsTmp[m_vertToNormalID[i4_2]].add(n4);

            normalsTmp[m_vertToNormalID[i5_0]].add(n5);
            normalsTmp[m_vertToNormalID[i5_1]].add(n5);
            normalsTmp[m_vertToNormalID[i5_2]].add(n5);

            normalsTmp[m_vertToNormalID[i6_0]].add(n6);
            normalsTmp[m_vertToNormalID[i6_1]].add(n6);
            normalsTmp[m_vertToNormalID[i6_2]].add(n6);

            normalsTmp[m_vertToNormalID[i7_0]].add(n7);
            normalsTmp[m_vertToNormalID[i7_1]].add(n7);
            normalsTmp[m_vertToNormalID[i7_2]].add(n7);

            trianglePtr = nextTrianglePtr;
            triangleFlipsPtr++;
        }

        const hkUint8 numRemaining = static_cast<hkUint8>(static_cast<hkUint8>(numTriangles) % 8);
        for (hkUint8 i = 0; i < numRemaining; ++i)
        {
            hkUint16 i0, i1, i2;
            hclBufferUtils::getTriangleIndices(meshInOut.m_triangles, trianglePtr, i0, i1, i2);

            hkVector4f p0, p1, p2;
            Input::getVector(i0, p0, positionsPlug);
            Input::getVector(i1, p1, positionsPlug);
            Input::getVector(i2, p2, positionsPlug);

            hkVector4f e0, e1, n;
            e0.setSub(p1, p0);
            e1.setSub(p2, p0);
            n.setCross(e0, e1);

            hkUint8 flipBit = (*triangleFlipsPtr) & (1 << (7 - i));
            flipBit >>= (7 - i);
            flipNormal(n, flipBit);

            normalsTmp[m_vertToNormalID[i0]].add(n);
            normalsTmp[m_vertToNormalID[i1]].add(n);
            normalsTmp[m_vertToNormalID[i2]].add(n);

            trianglePtr = hkAddByteOffsetConst(trianglePtr, triangleStride);
        }
    }

    {
        hkUint32 normalIdx = 0;
        const hkUint32 numBlocks = m_numUniqueNormalIDs >> 3;
        for (hkUint32 i = 0; i < numBlocks; ++i)
        {
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
            normalsTmp[normalIdx++].fastNormalize3();
        }
        for (hkUint32 i = 0; i < (m_numUniqueNormalIDs % 8); ++i)
        {
            normalsTmp[normalIdx++].fastNormalize3();
        }
    }

    {
        const hclVectorBuffer normalsPlug = meshInOut.m_normals;
        void* __restrict normalPtr = normalsPlug.m_bufferStart;
        const hkUint8 normalStride = normalsPlug.m_stride;
        const int numVertices = meshInOut.m_positions.m_numElements;
        for (int i = 0; i < numVertices; ++i)
        {
            const hkUint16 normalID = m_vertToNormalID[i];
            Output::setVector(normalPtr, normalsTmp[normalID], normalsPlug);
            normalPtr = hkAddByteOffset(normalPtr, normalStride);
        }
    }

    HK_TIMER_END();
}

template void hclUpdateAllVertexFramesOperator::_execute_N<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")
