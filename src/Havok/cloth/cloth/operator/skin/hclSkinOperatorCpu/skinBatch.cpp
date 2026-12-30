// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e380a0, 0x141e55390
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PC_PDB_2019 (hclVectorBuffer, hclTriangleBuffer, hclBuffer, hclDualQuaternion, hclSkinOperator, hclSkinningParameters)
struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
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

struct hclDualQuaternion
{
    hkQuaternionf m_nondualQuaternion;
    hkQuaternionf m_dualQuaternion;
};

class hclSkinOperator
{
public:
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

// src: Havok 2010.2.0 SDK hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(current);
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class SimdSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformPosition(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformPosition(original, transformedOut);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformDirection(original, transformedOut);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        *(reinterpret_cast<hkVector4f*>(current)) = blended;
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class FloatSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(current));
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class FloatSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformPosition(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformPosition(original, transformedOut);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkMatrix4f& boneTransform, hkVector4f& transformedOut)
    {
        boneTransform.transformDirection(original, transformedOut);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32*>(current));
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class EmptySkinInputOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict, hkUint32) {}
    __forceinline static void getCurrentVector(const void* __restrict, hkVector4f&) {}
    __forceinline static void next(const void* __restrict&, hkUint32) {}
    __forceinline static void transformPosition(const hkVector4f&, const hkMatrix4f&, hkVector4f&) {}
    __forceinline static void transformDirection(const hkVector4f&, const hkMatrix4f&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e55390
class LinearBlendSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_compositeMatrices);
    }
    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_compositeMatrices;
    }
    template <class PositionOutput, class NormalOutput, class TangentOutput, class BiTangentOutput>
    __forceinline static void skinVertex(
        const hkUint16& numEntries,
        const hclSkinOperator::BoneInfluence* __restrict& inf,
        const void* __restrict bones,
        const hkVector4f& Pin,
        const hkVector4f& Nin,
        const hkVector4f& Tin,
        const hkVector4f& Bin,
        void* __restrict Pout,
        void* __restrict Nout,
        void* __restrict Tout,
        void* __restrict Bout)
    {
        const hkMatrix4f* boneMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f inv255; inv255.setAll(1.0f/255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended; blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex]; inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                const hkMatrix4f& m6 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                w6.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), m6);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
                blended._add(t6);
            }
            break;
        case 8:
            {
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
                const hkMatrix4f& m5 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight; inf++;
                const hkMatrix4f& m6 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight; inf++;
                const hkMatrix4f& m7 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight; inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);
                w4.mul4(inv255);
                w5.mul4(inv255);
                w6.mul4(inv255);
                w7.mul4(inv255);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1; t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2; t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3; t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4; t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5; t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6; t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7; t7.setMul(w7.getComponent<0>(), m7);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
                blended._add(t6);
                blended._add(t7);
            }
            break;
        }
        PositionOutput::transformPosition(Pin, blended, blendedPosition);
        NormalOutput::transformDirection(Nin, blended, blendedNormal);
        TangentOutput::transformDirection(Tin, blended, blendedTangent);
        BiTangentOutput::transformDirection(Bin, blended, blendedBiTangent);
        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e380a0
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtSkinBatch";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + firstInfluence;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hkUint32 numVertices = parameters.m_bufferIn.m_positions.m_numElements;

    const void* __restrict positionsIn  = parameters.m_bufferIn.m_positions.m_bufferStart;
    void*       __restrict positionsOut = parameters.m_bufferOut.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = parameters.m_bufferIn.m_positions.m_stride;
    const hkUint32 positionsOutStride   = parameters.m_bufferOut.m_positions.m_stride;

    const void* __restrict normalsIn    = parameters.m_bufferIn.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = parameters.m_bufferOut.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = parameters.m_bufferIn.m_normals.m_stride;
    const hkUint32 normalsOutStride     = parameters.m_bufferOut.m_normals.m_stride;

    const void* __restrict tangentsIn   = parameters.m_bufferIn.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = parameters.m_bufferOut.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = parameters.m_bufferIn.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = parameters.m_bufferOut.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = parameters.m_bufferIn.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = parameters.m_bufferOut.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = parameters.m_bufferIn.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = parameters.m_bufferOut.m_biTangents.m_stride;

    for (hkUint32 i = 0; i < numVertices; i++)
    {
        PositionInput::prefetchNext(positionsIn, positionsInStride * 4);
        NormalInput::prefetchNext(normalsIn, normalsInStride * 4);
        TangentInput::prefetchNext(tangentsIn, tangentsInStride * 4);
        BiTangentInput::prefetchNext(biTangentsIn, biTangentsInStride * 4);
        PositionOutput::prefetchNext(positionsOut, positionsOutStride * 4);
        NormalOutput::prefetchNext(normalsOut, normalsOutStride * 4);
        TangentOutput::prefetchNext(tangentsOut, tangentsOutStride * 4);
        BiTangentOutput::prefetchNext(biTangentsOut, biTangentsOutStride * 4);

        const hkUint16 startEntry = *currentStartInfluence;
        const hkUint16 endEntry = *(++currentStartInfluence);
        hkMath::prefetch128(currentStartInfluence + 1);

        if (endEntry > startEntry)
        {
            const hkUint16 numEntries = endEntry - startEntry;
            hkMath::prefetch128(currentInfluence + numEntries);

            hkVector4f originalPosition, originalNormal, originalTangent, originalBiTangent;
            PositionInput::getCurrentVector(positionsIn, originalPosition);
            NormalInput::getCurrentVector(normalsIn, originalNormal);
            TangentInput::getCurrentVector(tangentsIn, originalTangent);
            BiTangentInput::getCurrentVector(biTangentsIn, originalBiTangent);

            Skinning::template skinVertex<PositionOutput, NormalOutput, TangentOutput, BiTangentOutput>(
                numEntries, currentInfluence, bones,
                originalPosition, originalNormal, originalTangent, originalBiTangent,
                positionsOut, normalsOut, tangentsOut, biTangentsOut);
        }

        PositionInput::next(positionsIn, positionsInStride);
        NormalInput::next(normalsIn, normalsInStride);
        TangentInput::next(tangentsIn, tangentsInStride);
        BiTangentInput::next(biTangentsIn, biTangentsInStride);

        PositionOutput::next(positionsOut, positionsOutStride);
        NormalOutput::next(normalsOut, normalsOutStride);
        TangentOutput::next(tangentsOut, tangentsOutStride);
        BiTangentOutput::next(biTangentsOut, biTangentsOutStride);
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<LinearBlendSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput>(const hclSkinningParameters& parameters);
