// Functions of Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f901a0  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:144
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor_EmptyFunctor {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
}

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    __forceinline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

struct hclSimdVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclSimdVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        return *reinterpret_cast<const hkVector4f*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + static_cast<size_t>(index) * m_buffer->m_stride);
    }
};

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    class EmptyFunctor {
    public:
        __forceinline EmptyFunctor(hclSimClothInstance*, uint16_t) {}
        __forceinline void update(hkVector4fParameter) {}
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclTransitionConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
        float m_toAnimDelay;
        float m_toSimDelay;
        float m_toSimMaxDistance;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        int32_t m_state;
        float m_transitionTimer;
    };

private:
    template <typename VECTOR_ACCESSOR, typename FUNCTOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData, float constraintStiffness) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toAnimPlusDelayPeriod;
    float m_toSimPeriod;
    float m_toSimPlusDelayPeriod;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f901a0
template <>
void hclTransitionConstraintSet::applyConstraintSetGeneric<hclSimdVectorAccessor, hclConstraintSet::EmptyFunctor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData,
    float constraintStiffness) const
{
    Runtime* runtime = static_cast<Runtime*>(constraintData);
    int32_t state = runtime->m_state;
    if (state == 0) {
        return;
    }
    if (constraintStiffness <= 0.0f && (state == 2 || state == 3)) {
        return;
    }

    ClothMonitorFrameInfo timer("TtTransition Constraints");

    float elapsed = runtime->m_transitionTimer;
    int32_t numParticles = m_perParticleData.getSize();
    hclSimdVectorAccessor refPositions(referenceBuffer.m_positions);

    switch (state) {
    case 1:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            hkVector4f refLocal = refPositions.getVector(p.m_referenceVertex);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[p.m_particleIndex] = refWorld;
        }
        break;

    case 2:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f partPos = simClothInstance->m_particlePositions[partIdx];
            hclConstraintSet::EmptyFunctor pv(simClothInstance, partIdx);

            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            hkVector4f diff;
            diff.setSub(partPos, refWorld);
            float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

            float t = elapsed - p.m_toAnimDelay;
            if (t <= 0.0f) {
                runtime->m_referenceDistances[partIdx] = dist;
            } else if (t >= m_toAnimPeriod) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                float maxDist = (1.0f - (1.0f / m_toAnimPeriod) * t) * runtime->m_referenceDistances[partIdx] * (1.0f / constraintStiffness);
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    hkVector4f newPos;
                    newPos.setAddMul(partPos, diff, s);
                    simClothInstance->m_particlePositions[partIdx] = newPos;
                    pv.update(newPos);
                }
            }
        }
        break;

    case 3:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            float t = elapsed - p.m_toSimDelay;

            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            if (t <= 0.0f) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                if (t >= m_toSimPeriod) {
                    break;
                }
                hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
                hclConstraintSet::EmptyFunctor pv(simClothInstance, partIdx);

                hkVector4f diff;
                diff.setSub(partPos, refWorld);
                float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

                float invStiff = 1.0f / constraintStiffness;
                float maxDist = (1.0f / m_toSimPeriod) * t * p.m_toSimMaxDistance * invStiff;
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    default:
        break;
    }

    timer.finish();
}
}   // namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f90610  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:144
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor_PreserveVelocityFunctor {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
}

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    __forceinline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

struct hclSimdVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclSimdVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        return *reinterpret_cast<const hkVector4f*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + static_cast<size_t>(index) * m_buffer->m_stride);
    }
};

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    class PreserveVelocityFunctor {
    public:
        hkVector4f& m_prevPos;
        hkVector4f m_delta;

        __forceinline PreserveVelocityFunctor(hclSimClothInstance* inst, uint16_t pIdx, hkVector4fParameter curPos)
            : m_prevPos(inst->m_particlePositionsPrevious[pIdx])
        {
            m_delta.setSub(curPos, m_prevPos);
        }
        __forceinline void update(hkVector4fParameter newPos)
        {
            m_prevPos.setSub(newPos, m_delta);
        }
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclTransitionConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
        float m_toAnimDelay;
        float m_toSimDelay;
        float m_toSimMaxDistance;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        int32_t m_state;
        float m_transitionTimer;
    };

private:
    template <typename VECTOR_ACCESSOR, typename FUNCTOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData, float constraintStiffness) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toAnimPlusDelayPeriod;
    float m_toSimPeriod;
    float m_toSimPlusDelayPeriod;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f90610
template <>
void hclTransitionConstraintSet::applyConstraintSetGeneric<hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData,
    float constraintStiffness) const
{
    Runtime* runtime = static_cast<Runtime*>(constraintData);
    int32_t state = runtime->m_state;
    if (state == 0) {
        return;
    }
    if (constraintStiffness <= 0.0f && (state == 2 || state == 3)) {
        return;
    }

    ClothMonitorFrameInfo timer("TtTransition Constraints");

    float elapsed = runtime->m_transitionTimer;
    int32_t numParticles = m_perParticleData.getSize();
    hclSimdVectorAccessor refPositions(referenceBuffer.m_positions);

    switch (state) {
    case 1:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            hkVector4f refLocal = refPositions.getVector(p.m_referenceVertex);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[p.m_particleIndex] = refWorld;
        }
        break;

    case 2:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
            hclConstraintSet::PreserveVelocityFunctor pv(simClothInstance, partIdx, partPos);

            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            hkVector4f diff;
            diff.setSub(partPos, refWorld);
            float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

            float t = elapsed - p.m_toAnimDelay;
            if (t <= 0.0f) {
                runtime->m_referenceDistances[partIdx] = dist;
            } else if (t >= m_toAnimPeriod) {
                partPos = refWorld;
            } else {
                float maxDist = (1.0f - (1.0f / m_toAnimPeriod) * t) * runtime->m_referenceDistances[partIdx] * (1.0f / constraintStiffness);
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    case 3:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            float t = elapsed - p.m_toSimDelay;

            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            if (t <= 0.0f) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                if (t >= m_toSimPeriod) {
                    break;
                }
                hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
                hclConstraintSet::PreserveVelocityFunctor pv(simClothInstance, partIdx, partPos);

                hkVector4f diff;
                diff.setSub(partPos, refWorld);
                float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

                float invStiff = 1.0f / constraintStiffness;
                float maxDist = (1.0f / m_toSimPeriod) * t * p.m_toSimMaxDistance * invStiff;
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    default:
        break;
    }

    timer.finish();
}
}   // namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
