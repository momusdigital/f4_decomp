// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141e397b0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e397b0, 0x141e59860
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::forcePrefetch<64>(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::forcePrefetch<64>(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::forcePrefetch<64>(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::forcePrefetch<64>(reinterpret_cast<const char*>(current) + stride);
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

// src: PC_PDB_2019 0x141e59860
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
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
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
// src: PC_PDB_2019 0x141e397b0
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

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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
                        SimdSkinInput, FloatSkinOutput,
                        SimdSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e3ae50  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_2 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e3ae50, 0x141e59860
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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

// src: PC_PDB_2019 0x141e59860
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
        hkVector4f inv255; inv255.set(1.0f/255.0f, 1.0f/255.0f, 1.0f/255.0f, 1.0f/255.0f);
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
                // Q14: declare w0..w4 before m0 and t1..t3 before m1 (exact same locals, count-preserving) to match case 5 col0 mulps operand order (without this: 20 diff bytes / 1 mulps flip at +0x07b5/+0x07c7).
                hkVector4f w0, w1, w2, w3, w4;
                const hkMatrix4f& m0 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                hkMatrix4f t1, t2, t3;
                const hkMatrix4f& m1 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;
                const hkMatrix4f& m2 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight; inf++;
                const hkMatrix4f& m3 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight; inf++;
                const hkMatrix4f& m4 = boneMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight; inf++;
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
                t1.setMul(w1.getComponent<0>(), m1);
                t2.setMul(w2.getComponent<0>(), m2);
                t3.setMul(w3.getComponent<0>(), m3);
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
// src: PC_PDB_2019 0x141e3ae50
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

    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + *currentStartInfluence;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_2
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e3c4e0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e3c4e0, 0x141e4f8d0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

// src: PC_PDB_2019 0x141e4f8d0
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
// src: PC_PDB_2019 0x141e3c4e0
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
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e3dbc0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_3 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e3dbc0, 0x141e56ac0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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

// src: PC_PDB_2019 0x141e56ac0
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
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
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
// src: PC_PDB_2019 0x141e3dbc0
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

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_3
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e3f170  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_4 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e3f170, 0x141e5af60
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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

// src: PC_PDB_2019 0x141e5af60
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
        hkVector4f inv255; inv255.set(1.0f/255.0f, 1.0f/255.0f, 1.0f/255.0f, 1.0f/255.0f);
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
// src: PC_PDB_2019 0x141e3f170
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
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_4
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e40790  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_2 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e40790, 0x141e51010
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
            m_time0 = static_cast<hkUint32>(__rdtsc());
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        const hkReal* vsReal = reinterpret_cast<const hkReal*>(current);
        vectorOut.load4(vsReal);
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkReal* v = reinterpret_cast<hkReal*>(current);
        blended.store3(v);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e51010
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.setAll(1.0f / 255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                w7.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e40790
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
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_2
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e41dd0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_5 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e41dd0, 0x141e58110
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e58110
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.setAll(1.0f / 255.0f);
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                blended = m0;
                inf++;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                w6.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                w6.mul(oneOver255Vec);
                w7.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e41dd0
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

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;
    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;
    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;
    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_5
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e433c0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_6 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e433c0, 0x141e5db40
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return getEnd() < getCapacityMinus16();
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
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
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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
        const hkReal* vsReal = reinterpret_cast<const hkReal*>(current);
        vectorOut.load4(vsReal);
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
        hkReal* v = reinterpret_cast<hkReal*>(current);
        blended.store3(v);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e5db40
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.set(1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                w7.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e433c0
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

    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;
    const hkUint16 firstInfluence = startInfluencePerVertex[0];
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
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_6
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e44900  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_3 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e44900, 0x141e526a0
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return getEnd() < getCapacityMinus16();
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        const hkReal* vsReal = reinterpret_cast<const hkReal*>(current);
        vectorOut.load4(vsReal);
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkReal* v = reinterpret_cast<hkReal*>(current);
        blended.store3(v);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e526a0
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.setAll(1.0f / 255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                w7.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e44900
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
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_3
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e45e30  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_7 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e45e30, 0x141e5c530
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        blended.store4a(reinterpret_cast<hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e5c530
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.setAll(1.0f / 255.0f);
        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                w6.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul(oneOver255Vec);
                w1.mul(oneOver255Vec);
                w2.mul(oneOver255Vec);
                w3.mul(oneOver255Vec);
                w4.mul(oneOver255Vec);
                w5.mul(oneOver255Vec);
                w6.mul(oneOver255Vec);
                w7.mul(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e45e30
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
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_7
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e47210  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_4 {
// Linear-blend batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e47210, 0x141e53c70
// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return getEnd() < getCapacityMinus16();
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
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

struct hclDualQuaternion;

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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        const hkReal* vsReal = reinterpret_cast<const hkReal*>(current);
        vectorOut.load4(vsReal);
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
        hkMath::forcePrefetch<64>(hkAddByteOffsetConst(current, stride));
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
        hkReal* v = reinterpret_cast<hkReal*>(current);
        blended.store3(v);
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

// src: PC_PDB_2019 (LinearBlendSkinning) 0x141e53c70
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
        const hkMatrix4f* compositeMatrices = static_cast<const hkMatrix4f*>(bones);
        hkVector4f oneOver255Vec;
        oneOver255Vec.setAll(1.0f / 255.0f);
        hkMatrix4f blended;
        blended.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                inf++;
                blended = m0;
            }
            break;
        case 2:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                blended._add(t1);
            }
            break;
        case 3:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                blended._add(t1);
                blended._add(t2);
            }
            break;
        case 4:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
            }
            break;
        case 5:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
            }
            break;
        case 6:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                blended._add(t1);
                blended._add(t2);
                blended._add(t3);
                blended._add(t4);
                blended._add(t5);
            }
            break;
        case 7:
            {
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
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
                const hkMatrix4f& m0 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight;
                inf++;
                const hkMatrix4f& m1 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight;
                inf++;
                const hkMatrix4f& m2 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w2i = inf->m_weight;
                inf++;
                const hkMatrix4f& m3 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w3i = inf->m_weight;
                inf++;
                const hkMatrix4f& m4 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w4i = inf->m_weight;
                inf++;
                const hkMatrix4f& m5 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w5i = inf->m_weight;
                inf++;
                const hkMatrix4f& m6 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w6i = inf->m_weight;
                inf++;
                const hkMatrix4f& m7 = compositeMatrices[inf->m_boneIndex];
                const hkUint8& w7i = inf->m_weight;
                inf++;
                hkVector4f w0, w1, w2, w3, w4, w5, w6, w7;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                loadUCharToVector4(&w4i, w4);
                loadUCharToVector4(&w5i, w5);
                loadUCharToVector4(&w6i, w6);
                loadUCharToVector4(&w7i, w7);
                w0.mul4(oneOver255Vec);
                w1.mul4(oneOver255Vec);
                w2.mul4(oneOver255Vec);
                w3.mul4(oneOver255Vec);
                w4.mul4(oneOver255Vec);
                w5.mul4(oneOver255Vec);
                w6.mul4(oneOver255Vec);
                w7.mul4(oneOver255Vec);
                blended.setMul(w0.getComponent<0>(), m0);
                hkMatrix4f t1;
                t1.setMul(w1.getComponent<0>(), m1);
                hkMatrix4f t2;
                t2.setMul(w2.getComponent<0>(), m2);
                hkMatrix4f t3;
                t3.setMul(w3.getComponent<0>(), m3);
                hkMatrix4f t4;
                t4.setMul(w4.getComponent<0>(), m4);
                hkMatrix4f t5;
                t5.setMul(w5.getComponent<0>(), m5);
                hkMatrix4f t6;
                t6.setMul(w6.getComponent<0>(), m6);
                hkMatrix4f t7;
                t7.setMul(w7.getComponent<0>(), m7);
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

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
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

// src: Havok 2010.2.0, hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e47210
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

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;
    const hkUint16 firstInfluence = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + firstInfluence;
    hkMath::forcePrefetch<64>(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;
    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;
    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;
    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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
        hkMath::forcePrefetch<64>(currentStartInfluence + 1);

        if (endEntry > startEntry)
        {
            const hkUint16 numEntries = endEntry - startEntry;
            hkMath::forcePrefetch<64>(currentInfluence + numEntries);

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
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_4
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e48660  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_5 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e48660, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.m_vec, dual.m_vec);
        trans.subMul4(dual.m_vec.getSimdAt(3), nonDual.m_vec);
        trans.addMul4(nonDual.m_vec.getSimdAt(3), dual.m_vec);
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e48660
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

    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        endEntry = *(++currentStartInfluence);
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

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_5
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e48fe0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_DualQuaternionSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e48fe0, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.m_vec, dual.m_vec);
        trans.subMul4(dual.m_vec.getSimdAt(3), nonDual.m_vec);
        trans.addMul4(nonDual.m_vec.getSimdAt(3), dual.m_vec);
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e48fe0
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

    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        endEntry = *(++currentStartInfluence);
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

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, FloatSkinOutput,
                        SimdSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_DualQuaternionSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e499a0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_6 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e499a0, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
__forceinline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getComponent(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getComponent(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero();
        dual.m_vec.setZero();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(inv255);
                w1.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);
                w3.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        trans.subMul(nonDual.getImag(), dual.m_vec.getComponent(3));
        trans.addMul(dual.getImag(), nonDual.m_vec.getComponent(3));
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul(two);
        blendedPosition.add(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e499a0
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_6
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4a360  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_7 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4a360, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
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
__forceinline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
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
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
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

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        transformedOut.setAddMul4(original, t2, hkSimdFloat32(2.0f));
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
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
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

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        transformedOut.setAddMul4(original, t2, hkSimdFloat32(2.0f));
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setConstant<HK_QUADREAL_0>();
        dual.m_vec.setConstant<HK_QUADREAL_0>();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                // Q14: bind dual-quaternion references before weight pointers and declare w0, w1 between influences to match addps operand order.
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                const hkUint8* w0i = &inf->m_weight; inf++;
                hkVector4f w0, w1;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex];
                const hkUint8* w1i = &inf->m_weight; inf++;

                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8* w0i = &inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w1i = &inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w2i = &inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                loadUCharToVector4(w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8* w0i = &inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w1i = &inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w2i = &inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w3i = &inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                loadUCharToVector4(w2i, w2);
                loadUCharToVector4(w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        hkVector4f dw;
        dw.setBroadcast(3, dual.m_vec);
        trans.subMul4(dw, nonDual.getImag());
        hkVector4f ndw;
        ndw.setBroadcast(3, nonDual.m_vec);
        trans.addMul4(ndw, dual.getImag());
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4a360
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    hkUint16 endEntry = firstInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_7
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4ad30  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_8 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4ad30, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkVector4f qw;
        qw.setBroadcast(3, q.m_vec);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setMul4(two, t2);
        transformedOut.add4(original);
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
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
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

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkVector4f qw;
        qw.setBroadcast(3, q.m_vec);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setMul4(two, t2);
        transformedOut.add4(original);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        hkVector4f dw;
        dw.setBroadcast(dual.m_vec, 3);
        trans.subMul4(nonDual.getImag(), dw);
        hkVector4f ndw;
        ndw.setBroadcast(nonDual.m_vec, 3);
        trans.addMul4(dual.getImag(), ndw);
        trans.mul4(hkSimdFloat32(2.0f));
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4ad30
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
            hkUint64 ticks = __rdtsc();
            h->m_time0 = hkUint32(ticks);
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    hkUint16 endEntry = firstInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    // Q14: bind const hclVectorBuffer& stream references before cursor reads to match andps operand order.
    const hclVectorBuffer& posInBuf     = inputBuffer.m_positions;
    const hclVectorBuffer& posOutBuf    = outputBuffer.m_positions;
    const void* __restrict positionsIn  = posInBuf.m_bufferStart;
    void*       __restrict positionsOut = posOutBuf.m_bufferStart;
    const hkUint32 positionsInStride    = posInBuf.m_stride;
    const hkUint32 positionsOutStride   = posOutBuf.m_stride;

    const hclVectorBuffer& normInBuf    = inputBuffer.m_normals;
    const hclVectorBuffer& normOutBuf   = outputBuffer.m_normals;
    const void* __restrict normalsIn    = normInBuf.m_bufferStart;
    void*       __restrict normalsOut   = normOutBuf.m_bufferStart;
    const hkUint32 normalsInStride      = normInBuf.m_stride;
    const hkUint32 normalsOutStride     = normOutBuf.m_stride;

    const hclVectorBuffer& tanInBuf     = inputBuffer.m_tangents;
    const hclVectorBuffer& tanOutBuf    = outputBuffer.m_tangents;
    const void* __restrict tangentsIn   = tanInBuf.m_bufferStart;
    void*       __restrict tangentsOut  = tanOutBuf.m_bufferStart;
    const hkUint32 tangentsInStride     = tanInBuf.m_stride;
    const hkUint32 tangentsOutStride    = tanOutBuf.m_stride;

    const hclVectorBuffer& biTanInBuf    = inputBuffer.m_biTangents;
    const hclVectorBuffer& biTanOutBuf   = outputBuffer.m_biTangents;
    const void* __restrict biTangentsIn  = biTanInBuf.m_bufferStart;
    void*       __restrict biTangentsOut = biTanOutBuf.m_bufferStart;
    const hkUint32 biTangentsInStride    = biTanInBuf.m_stride;
    const hkUint32 biTangentsOutStride   = biTanOutBuf.m_stride;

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

        const hkUint16 startEntry = endEntry;
        endEntry = *(++currentStartInfluence);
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
            hkUint64 ticks = __rdtsc();
            h->m_time0 = hkUint32(ticks);
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_8
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4b5b0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_9 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4b5b0, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul4(two);
        transformedOut.setAdd4(original, t2);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        trans.subMul4(dual.m_vec.getSimdAt(3), nonDual.getImag());
        trans.addMul4(nonDual.m_vec.getSimdAt(3), dual.getImag());
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4b5b0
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + endEntry;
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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_9
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4be70  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_10 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4be70, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setAddMul(original, t2, two);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store4a(reinterpret_cast<hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setAddMul(original, t2, two);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero();
        dual.m_vec.setZero();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(inv255);
                w1.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);
                w3.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.m_vec, dual.m_vec);
        trans.subMul(nonDual.m_vec, dual.m_vec.getSimdAt(3));
        trans.addMul(dual.m_vec, nonDual.m_vec.getSimdAt(3));
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul(two);
        blendedPosition.add(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4be70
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    hkUint16 endEntry = firstInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_10
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4c700  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_11 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4c700, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);
        nonDual.m_vec.setZero();
        dual.m_vec.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                // Q14: bind dual-quaternion references before weight references to match addps operand order.
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(inv255);
                w1.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);
                w3.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        trans.subMul(nonDual.getImag(), dual.m_vec.getSimdAt(3));
        trans.addMul(dual.getImag(), nonDual.m_vec.getSimdAt(3));
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul(two);
        blendedPosition.add(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4c700
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtSkinBatch";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_11
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4ce80  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_12 {
// 6 rows (cur.cpp 10): Havok _skinGeneric-shaped outer locals (boneInfluences/startInfluencePerVertex + inputStream/outputStream refs)
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStream_local
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline void addTimer(const char* name)
    {
        if (m_end < m_capacityMinus16)
        {
            struct Cmd
            {
                const char* m_commandAndMonitor;
                hkUint32 m_time0;
            };
            Cmd* h = reinterpret_cast<Cmd*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hclDualQuaternion
{
    hkVector4f m_real;
    hkVector4f m_dual;
    __forceinline const hkVector4f& getReal() const { return m_real; }
    __forceinline const hkVector4f& getDual() const { return m_dual; }
};

struct hclSkinOperator
{
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

class SimdSkinIO
{
public:
    static __forceinline void prefetch(const char* p, hkUint32 stride) { _mm_prefetch(p + stride * 4, _MM_HINT_NTA); }
    static __forceinline void load(const char* p, hkVector4f& v) { v = *reinterpret_cast<const hkVector4f*>(p); }
    static __forceinline void store(void* __restrict out, hkVector4fParameter v) { *reinterpret_cast<hkVector4f*>(out) = v; }
    static __forceinline void advance(const char*& p, hkUint32 stride) { p += stride; }
    static __forceinline void advanceOut(char* __restrict& p, hkUint32 stride) { p += stride; }
};

class FloatSkinIO
{
public:
    static __forceinline void prefetch(const char* p, hkUint32 stride) { _mm_prefetch(p + stride * 4, _MM_HINT_NTA); }
    static __forceinline void load(const char* p, hkVector4f& v) { v.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32*>(p)); }
    static __forceinline void store(void* __restrict out, hkVector4fParameter v) { v.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkFloat32*>(out)); }
    static __forceinline void advance(const char*& p, hkUint32 stride) { p += stride; }
    static __forceinline void advanceOut(char* __restrict& p, hkUint32 stride) { p += stride; }
};

class EmptySkinIO
{
public:
    static __forceinline void prefetch(const char*, hkUint32) {}
    static __forceinline void load(const char*, hkVector4f&) {}
    static __forceinline void store(void* __restrict, hkVector4fParameter) {}
    static __forceinline void advance(const char*&, hkUint32) {}
    static __forceinline void advanceOut(char* __restrict&, hkUint32) {}
};

struct hclSkinningParameters
{
    unsigned char pad00[0x08];
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_startInfluencePerVertex;
    unsigned char pad20[0x10];
    const char* m_bufferIn_m_positions_m_bufferStart;
    hkUint32 m_numVertices;
    hkUint8 m_inPosStride;
    unsigned char pad3D[0x1B];
    const char* m_bufferIn_m_normals_m_bufferStart;
    unsigned char pad60[0x04];
    hkUint8 m_inNormStride;
    unsigned char pad65[0x0B];
    const char* m_bufferIn_m_tangents_m_bufferStart;
    unsigned char pad78[0x04];
    hkUint8 m_inTanStride;
    unsigned char pad7D[0x0B];
    const char* m_bufferIn_m_biTangents_m_bufferStart;
    unsigned char pad90[0x04];
    hkUint8 m_inBiTanStride;
    unsigned char pad95[0xAB];
    char* m_bufferOut_m_positions_m_bufferStart;
    unsigned char pad148[0x04];
    hkUint8 m_outPosStride;
    unsigned char pad14D[0x1B];
    char* m_bufferOut_m_normals_m_bufferStart;
    unsigned char pad170[0x04];
    hkUint8 m_outNormStride;
    unsigned char pad175[0x0B];
    char* m_bufferOut_m_tangents_m_bufferStart;
    unsigned char pad188[0x04];
    hkUint8 m_outTanStride;
    unsigned char pad18D[0x0B];
    char* m_bufferOut_m_biTangents_m_bufferStart;
    unsigned char pad1A0[0x04];
    hkUint8 m_outBiTanStride;
};


static __forceinline hkSimdFloat32 gc3m(const hkVector4f& v, const hkVector4fComparison& cmp)
{
    __m128 selected = _mm_and_ps(cmp.m_mask, v.m_quad);
    __m128 zwxy = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1,0,3,2));
    selected = _mm_or_ps(selected, zwxy);
    __m128 yxwz = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2,3,0,1));
    selected = _mm_or_ps(selected, yxwz);
    return hkSimdFloat32::convert(selected);
}
struct DualQuaternionSkinning
{
    static __forceinline hkSimdFloat32 weightToSimd(hkUint8 w, hkSimdFloat32Parameter inv255)
    {
        hkSimdFloat32 s((hkFloat32)w); s.mul(inv255); return s;
    }

    static __forceinline hkVector4f rotateDir(hkVector4fParameter q0, hkVector4fParameter v, const hkVector4fComparison& m3)
    {
        hkVector4f t;
        t.setCross(q0, v);
        t.addMul(gc3m(q0, m3), v);
        hkVector4f r;
        r.setCross(q0, t);
        r.mul(hkSimdFloat32(2.0f));
        r.add(v);
        return r;
    }

    template <typename PosOut, typename NormOut, typename TanOut, typename BiTanOut>
    static __forceinline void skinVertex(
        const hkUint16& numInfluences,
        const hclSkinOperator::BoneInfluence* __restrict& boneInfluence,
        const void* __restrict transforms,
        const hkVector4f& pos,
        const hkVector4f& norm,
        const hkVector4f& tan,
        const hkVector4f& bitan,
        void* __restrict outPos,
        void* __restrict outNorm,
        void* __restrict outTan,
        void* __restrict outBiTan)
    {
        const hclDualQuaternion* __restrict dualQuats = static_cast<const hclDualQuaternion*>(transforms);
        const hkSimdFloat32 inv255(1.0f / 255.0f);

        hkVector4fComparison m3; m3.set((hkVector4ComparisonMask::Mask)(hkVector4ComparisonMask::MASK_X << 3));
        hkVector4f q0; q0.setZero();
        hkVector4f q1; q1.setZero();

        switch (numInfluences)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                ++boneInfluence;
                q0 = dq0.m_real;
                q1 = dq0.m_dual;
            }
            break;
        case 2:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkVector4f r0, r1, d0, d1;
                r0.setMul(dq0.m_real, w0); r1.setMul(dq1.m_real, w1);
                q0.setAdd(r0, r1);
                d0.setMul(dq0.m_dual, w0); d1.setMul(dq1.m_dual, w1);
                q1.setAdd(d0, d1);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        case 3:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq2 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w2r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkSimdFloat32 w2 = weightToSimd(w2r, inv255);
                hkVector4f r0, r1, r2, d0, d1, d2;
                r0.setMul(dq0.m_real, w0); r1.setMul(dq1.m_real, w1); r2.setMul(dq2.m_real, w2);
                q0.setAdd(r0, r1); q0.add(r2);
                q1.setMul(dq0.m_dual, w0); q1.addMul(dq1.m_dual, w1); q1.addMul(dq2.m_dual, w2);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        case 4:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                int __dz27 = 0; (void)__dz27;
                ++boneInfluence;
                const hclDualQuaternion& dq2 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w2r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq3 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w3r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkSimdFloat32 w2 = weightToSimd(w2r, inv255);
                hkSimdFloat32 w3 = weightToSimd(w3r, inv255);
                q0.setMul(dq0.m_real, w0); q0.addMul(dq1.m_real, w1); q0.addMul(dq2.m_real, w2); q0.addMul(dq3.m_real, weightToSimd(w3r, inv255));
                q1.setMul(dq0.m_dual, w0); q1.addMul(dq1.m_dual, w1); q1.addMul(dq2.m_dual, w2); q1.addMul(dq3.m_dual, w3);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        default:
            break;
        }
        hkVector4f rotP = rotateDir(q0, pos, m3);
        hkVector4f rotN = rotateDir(q0, norm, m3);
        hkVector4f rotT = rotateDir(q0, tan, m3);
        hkVector4f rotB = rotateDir(q0, bitan, m3);
        hkVector4f trans;
        trans.setCross(q0, q1);
        trans.subMul(gc3m(q1, m3), q0);
        trans.addMul(gc3m(q0, m3), q1);
        trans.mul(hkSimdFloat32(2.0f));
        hkVector4f outP;
        outP.setAdd(rotP, trans);
        PosOut::store(outPos, outP);
        NormOut::store(outNorm, rotN);
        TanOut::store(outTan, rotT);
        BiTanOut::store(outBiTan, rotB);
    }
};

void skinBatch_hclSkinOperatorCpu_12(const hclSkinningParameters* parameters)
{
    static_cast<hkMonitorStream_local*>(TlsGetValue(hkMonitorStream_m_instance))->addTimer("TtSkinBatch");

    const hkUint16* startInfluencePerVertex = parameters->m_startInfluencePerVertex;
    const hkUint16* startIndices = startInfluencePerVertex;
    hkUint16 curStart = *startIndices;
    const hclSkinOperator::BoneInfluence* boneInfluences = parameters->m_boneInfluences;
    const hclSkinOperator::BoneInfluence* __restrict bw = boneInfluences + curStart;
    _mm_prefetch(reinterpret_cast<const char*>(bw), _MM_HINT_NTA);

    const hclDualQuaternion* __restrict dualQuats = parameters->m_dualQuaternions;
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x00, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x40, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x80, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0xC0, _MM_HINT_NTA);

    const hkUint32 numVertices = parameters->m_numVertices;
    const hclSkinningParameters& inputStream = *parameters;
    const hclSkinningParameters& outputStream = *parameters;
    const char* inPos = inputStream.m_bufferIn_m_positions_m_bufferStart;
    char* __restrict outPos = outputStream.m_bufferOut_m_positions_m_bufferStart;
    const hkUint32 inPosStride = inputStream.m_inPosStride;
    const hkUint32 outPosStride = outputStream.m_outPosStride;
    const char* inNorm = inputStream.m_bufferIn_m_normals_m_bufferStart;
    char* __restrict outNorm = outputStream.m_bufferOut_m_normals_m_bufferStart;
    const hkUint32 inNormStride = inputStream.m_inNormStride;
    const hkUint32 outNormStride = outputStream.m_outNormStride;
    const char* inTan = inputStream.m_bufferIn_m_tangents_m_bufferStart;
    char* __restrict outTan = outputStream.m_bufferOut_m_tangents_m_bufferStart;
    const hkUint32 inTanStride = inputStream.m_inTanStride;
    const hkUint32 outTanStride = outputStream.m_outTanStride;
    const char* inBiTan = inputStream.m_bufferIn_m_biTangents_m_bufferStart;
    char* __restrict outBiTan = outputStream.m_bufferOut_m_biTangents_m_bufferStart;
    const hkUint32 inBiTanStride = inputStream.m_inBiTanStride;
    const hkUint32 outBiTanStride = outputStream.m_outBiTanStride;

    for (hkUint32 v = 0; v < numVertices; ++v)
    {
        SimdSkinIO::prefetch(inPos, inPosStride);
        FloatSkinIO::prefetch(inNorm, inNormStride);
        EmptySkinIO::prefetch(inTan, inTanStride);
        EmptySkinIO::prefetch(inBiTan, inBiTanStride);
        SimdSkinIO::prefetch(outPos, outPosStride);
        FloatSkinIO::prefetch(outNorm, outNormStride);
        EmptySkinIO::prefetch(outTan, outTanStride);
        EmptySkinIO::prefetch(outBiTan, outBiTanStride);

        ++startIndices;
        hkUint16 prevStart = curStart;
        curStart = *startIndices;
        _mm_prefetch(reinterpret_cast<const char*>(startIndices + 1), _MM_HINT_NTA);

        if (curStart > prevStart)
        {
            hkUint16 numInfluences = static_cast<hkUint16>(curStart - prevStart);
            _mm_prefetch(reinterpret_cast<const char*>(bw + numInfluences), _MM_HINT_NTA);

            hkVector4f vPos; SimdSkinIO::load(inPos, vPos);
            hkVector4f vNorm; FloatSkinIO::load(inNorm, vNorm);
            hkVector4f vTan; EmptySkinIO::load(inTan, vTan);
            hkVector4f vBiTan; EmptySkinIO::load(inBiTan, vBiTan);
            DualQuaternionSkinning::skinVertex<SimdSkinIO, FloatSkinIO, EmptySkinIO, EmptySkinIO>(
                numInfluences, bw, dualQuats, vPos, vNorm, vTan, vBiTan, outPos, outNorm, outTan, outBiTan);
        }

        SimdSkinIO::advance(inPos, inPosStride);
        FloatSkinIO::advance(inNorm, inNormStride);
        EmptySkinIO::advance(inTan, inTanStride);
        EmptySkinIO::advance(inBiTan, inBiTanStride);
        SimdSkinIO::advanceOut(outPos, outPosStride);
        FloatSkinIO::advanceOut(outNorm, outNormStride);
        EmptySkinIO::advanceOut(outTan, outTanStride);
        EmptySkinIO::advanceOut(outBiTan, outBiTanStride);
    }

    static_cast<hkMonitorStream_local*>(TlsGetValue(hkMonitorStream_m_instance))->addTimer("Et");
}
}   // namespace ns_skinBatch_hclSkinOperatorCpu_12
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4d620  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_13 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4d620, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        t.addMul4(q.getImag().getComponent(3), original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setAddMul4(original, t2, two);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        t.addMul4(q.getImag().getComponent(3), original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setAddMul4(original, t2, two);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.getImag(), w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.getImag(), w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.getImag(), w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.getImag(), w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.getImag(), w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.getImag(), w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.getImag(), w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.getImag(), w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.getImag(), w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.getImag(), w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.getImag(), w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.getImag(), w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.getImag(), w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.getImag(), w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.getImag(), w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.getImag(), w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.getImag(), w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.getImag(), w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.m_vec, dual.m_vec);
        hkVector4f dw;
        dw.setBroadcast(3, dual.m_vec);
        trans.subMul4(nonDual.m_vec, dw);
        hkVector4f ndw;
        ndw.setBroadcast(3, nonDual.m_vec);
        trans.addMul4(dual.m_vec, ndw);
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4d620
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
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

        const hkUint16 startEntry = endEntry;
        endEntry = *(++currentStartInfluence);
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
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_13
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4ddc0  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_14 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4ddc0, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkSimdFloat32 qw = q.getImag().getSimdAt(3);
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);
        nonDual.m_vec.setZero();
        dual.m_vec.setZero();

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                // Q14: bind dual-quaternion references before weight references to match addps operand order.
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                const hkUint8& w0i = inf->m_weight; inf++;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex];
                const hkUint8& w1i = inf->m_weight; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(inv255);
                w1.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);
                w3.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        trans.subMul(nonDual.getImag(), dual.m_vec.getSimdAt(3));
        trans.addMul(dual.getImag(), nonDual.m_vec.getSimdAt(3));
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul(two);
        blendedPosition.add(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4ddc0
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtSkinBatch";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    const hkUint16* currentStartInfluence = parameters.m_startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = parameters.m_boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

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

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_14
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4e430  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:711
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_skinBatch_hclSkinOperatorCpu_15 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4e430, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclSkinOperatorCpu
#define HKMASKALIGN_SPECIAL_MEMBERS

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

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkVector4f qw;
        qw.setBroadcast(3, q.getImag());
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store4a(reinterpret_cast<hkReal*>(current));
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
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
        hkMath::prefetch128(reinterpret_cast<const char*>(current) + stride);
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.getImag(), original);
        hkVector4f qw;
        qw.setBroadcast(3, q.getImag());
        t.addMul(qw, original);
        hkVector4f t2;
        t2.setCross(q.getImag(), t);
        hkVector4f two;
        two.setAll(2.0f);
        t2.mul(two);
        transformedOut.setAdd(original, t2);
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
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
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
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setZero();
        dual.m_vec.setZero();
        hkVector4f inv255;
        inv255.setAll(hkSimdFloat32(1.0f / 255.0f));

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                // Q14: declare w0, w1 before influence bindings to match addps operand order.
                hkVector4f w0, w1;
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul(inv255);
                w1.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul(inv255);
                w1.mul(inv255);
                w2.mul(inv255);
                w3.mul(inv255);

                nonDual.m_vec.setMul(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul(invLen);
                dual.m_vec.mul(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        hkVector4f dw;
        dw.setBroadcast(3, dual.m_vec);
        trans.subMul(nonDual.getImag(), dw);
        hkVector4f ndw;
        ndw.setBroadcast(3, nonDual.m_vec);
        trans.addMul(dual.getImag(), ndw);
        blendedPosition.addMul(trans, hkSimdFloat32(2.0f));

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4e430
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtSkinBatch";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    hkUint16 endEntry = *currentStartInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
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

    for (hkUint32 i = 0; i < numVertices; ++i)
    {
        PositionInput::prefetchNext(positionsIn, positionsInStride << 2);
        NormalInput::prefetchNext(normalsIn, normalsInStride << 2);
        TangentInput::prefetchNext(tangentsIn, tangentsInStride << 2);
        BiTangentInput::prefetchNext(biTangentsIn, biTangentsInStride << 2);
        PositionOutput::prefetchNext(positionsOut, positionsOutStride << 2);
        NormalOutput::prefetchNext(normalsOut, normalsOutStride << 2);
        TangentOutput::prefetchNext(tangentsOut, tangentsOutStride << 2);
        BiTangentOutput::prefetchNext(biTangentsOut, biTangentsOutStride << 2);

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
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
        if (mStream.m_end < mStream.m_capacityMinus16)
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.m_end = reinterpret_cast<char*>(h + 1);
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        FloatSkinInput, FloatSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace ns_skinBatch_hclSkinOperatorCpu_15
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
