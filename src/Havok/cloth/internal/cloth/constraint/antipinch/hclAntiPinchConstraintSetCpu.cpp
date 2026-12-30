// Functions of Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hclFloatVectorAccessor.h"
#include "shared/hclConstraintSet.h"
#include "types/hclSimdVectorAccessor.h"
#include "shared/hclCollidable.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f78360  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern "C" {
    extern __m128 hkMath_hkSse_floatThree;
    extern __m128 hkMath_hkSse_floatHalf;
}

__m128 hkMath_quadReciprocalSquareRoot_hclAntiPinchConstraintSetCpu(__m128 input)
{
    __m128 three = hkMath_hkSse_floatThree;
    __m128 half = hkMath_hkSse_floatHalf;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);


    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);


    __m128 diff = _mm_sub_ps(three, inv_input);


    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}

// @f4 0x141f78520  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:37
namespace ns_hclAntiPinchConstraintInstanceData_step {
struct hclAntiPinchConstraintSet
{
	uint8_t unk00[0x28];
	int m_perParticleData_m_size;       // 28
	uint32_t m_perParticleData_m_capacityAndFlags;           // 2C
	float m_toAnimPeriod;   // 30
	float m_toSimPeriod;    // 34
};

class hclAntiPinchConstraintInstanceData
{
public:
	enum State { STATE_FREE = 0, STATE_PINCHED = 1, STATE_ENTERING = 2, STATE_EXITING = 3 };

	void step(float timeStep);

	uint8_t unk00[0x20];
	float* m_timers;                          // 20
	uint64_t unk28;                           // 28
	uint8_t* m_states;                        // 30
	uint64_t unk38;                           // 38
	const hclAntiPinchConstraintSet* m_data; // 40
};

// src: PC_PDB_2019 0x141f78520
void hclAntiPinchConstraintInstanceData::step(float timeStep)
{
	for (int i = 0; i < m_data->m_perParticleData_m_size; ++i) {
		switch (m_states[i]) {
		case STATE_ENTERING:
			m_timers[i] += timeStep;
			if (m_timers[i] > m_data->m_toAnimPeriod)
				m_states[i] = STATE_PINCHED;
			break;
		case STATE_EXITING:
			m_timers[i] += timeStep;
			if (m_timers[i] > m_data->m_toSimPeriod)
				m_states[i] = STATE_FREE;
			break;
		}
	}
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_step

// @f4 0x141f78660  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:77
namespace ns_hclAntiPinchConstraintSet_createInstanceData {
class hclSimClothInstance;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(int size);
    virtual void Free(void* memory, int size);
};

// Per-thread state; the heap allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    hkMemoryAllocator* heap;  // 0x58
};

class hclAntiPinchConstraintSet;
struct hclAntiPinchConstraintSetInstance;

hclAntiPinchConstraintSetInstance* hclAntiPinchConstraintInstanceData_ctor(void* memory, void* context, const hclAntiPinchConstraintSet* set);

// Cloth constraint set that keeps vertices from pinching together.
class hclAntiPinchConstraintSet
{
public:
    virtual ~hclAntiPinchConstraintSet();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hclAntiPinchConstraintSetInstance* hclAntiPinchConstraintSet_createInstanceData(void* context) const;
};

// Creates a runtime instance of this set in a 0x48-byte block from the thread's heap.
hclAntiPinchConstraintSetInstance* hclAntiPinchConstraintSet::hclAntiPinchConstraintSet_createInstanceData(void* simClothInstance) const
{
    ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = state->heap->Allocate(0x48);
    return memory ? hclAntiPinchConstraintInstanceData_ctor(memory, simClothInstance, this) : 0;
}
}   // namespace ns_hclAntiPinchConstraintSet_createInstanceData

// @f4 0x141f786c0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:264
unsigned char* hclAntiPinchConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f786d0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:270
namespace ns_hclAntiPinchConstraintSet_spuElfsSupported {
class hclAntiPinchConstraintSet {
public:
    int hclAntiPinchConstraintSet_spuElfsSupported() const;
};

int hclAntiPinchConstraintSet::hclAntiPinchConstraintSet_spuElfsSupported() const
{
    return 1;
}
}   // namespace ns_hclAntiPinchConstraintSet_spuElfsSupported

// @f4 0x141f786e0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:276
namespace ns_hclAntiPinchConstraintSet_getBufferUsage {
// hclAntiPinchConstraintSet_getBufferUsage: hclAntiPinchConstraintSet, virtual function slot 7.
struct PerParticle {
    uint16_t a;
    uint16_t index;
};

void hclBufferUsageTracker_flagVertexRead(void* target, int value, int index, int zero);

class hclAntiPinchConstraintSet {
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createInstanceData();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void hclAntiPinchConstraintSet_getBufferUsage(void* target);

    char pad8[0x18];
    PerParticle* entries;
    int count;
    char pad2c[0x10];
    int value;
};

void hclAntiPinchConstraintSet::hclAntiPinchConstraintSet_getBufferUsage(void* tracker)
{
    for (int i = 0; i < count; ++i) {
        hclBufferUsageTracker_flagVertexRead(tracker, value, entries[i].index, 0);
    }
}
}   // namespace ns_hclAntiPinchConstraintSet_getBufferUsage

// @f4 0x141f78750  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:84
namespace ns_hclAntiPinchConstraintSet_apply {





class hclBuffer {
public:
    char m_pad00[0x20];
    unsigned char m_flags;
    char m_pad21[0xdf];
    int m_bufferIdx;
};

class hclClothData;
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<void*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
};

class hclSimClothInstance : public hkReferencedObject {
public:
    struct ConstraintInstanceData {
        int m_constraintIndex;
        void* m_data;
    };

    char m_pad10[0xa0];
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;

    void* getAntiPinchInstanceData(int index) const
    {
        for (int i = 0; i < m_antiPinchConstraintInstanceDatas.getSize(); ++i) {
            if (m_antiPinchConstraintInstanceDatas[i].m_constraintIndex == index)
                return m_antiPinchConstraintInstanceDatas[i].m_data;
        }
        return 0;
    }
};



class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <typename ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& buffer, void* instanceData) const;

    char m_perParticleData[0x10];
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    unsigned int m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f78750
void hclAntiPinchConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    const hclBuffer* referenceBuffer = clothInstance->m_buffers[m_referenceMeshBufferIdx];
    const hclBuffer& buffer = *clothInstance->m_buffers[referenceBuffer->m_bufferIdx];

    void* instanceData = simClothInstance->getAntiPinchInstanceData(index);

    if (buffer.m_flags & 1)
        applyConstraintSetGeneric<hclSimdVectorAccessor>(simClothInstance, buffer, instanceData);
    else
        applyConstraintSetGeneric<hclFloatVectorAccessor>(simClothInstance, buffer, instanceData);
}
}   // namespace ns_hclAntiPinchConstraintSet_apply

// @f4 0x141f787f0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:103
namespace ns_hclAntiPinchConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor {
extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
    extern __declspec(align(16)) const hkInt32 g_vectorfConstants_35_m128_f32_0[4];
    extern __declspec(align(16)) const hkInt32 g_vectorfConstants_3_m128_f32_0[4];
}

namespace hkMath {
    extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatThree[4];
    extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatHalf[4];

    __forceinline static hkQuadFloat32 __cdecl quadRsqrt23(const hkQuadFloat32& r)
    {
        const hkQuadFloat32 e = _mm_rsqrt_ps(r);
        const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)hkMath_hkSse_floatHalf, e);
        const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
        return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)hkMath_hkSse_floatThree, ree));
    }
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrt;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return _mm_mul_ps(self.m_real, hkMath::quadRsqrt23(self.m_real)); break;
        case HK_ACC_12_BIT: return _mm_mul_ps(self.m_real, _mm_rsqrt_ps(self.m_real)); break;
        default:            return _mm_sqrt_ps(self.m_real); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrt<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrtInv;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return hkMath::quadRsqrt23(self.m_real); break;
        case HK_ACC_12_BIT: return _mm_rsqrt_ps(self.m_real); break;
        default:            return _mm_setzero_ps(); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrtInv<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

struct SimdRealWrap : public hkSimdFloat32 {
    __forceinline explicit SimdRealWrap(const hkSimdFloat32& x) { m_real = x.m_real; }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrt23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrt<A, S>::apply(*this));
    }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrtInv23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrtInv<A, S>::apply(*this));
    }
};

struct Vec4Wrap : public hkVector4f {
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 length23() const
    {
        const hkSimdFloat32 len2 = lengthSquared<N>();
        return static_cast<const SimdRealWrap&>(len2).sqrt23<A, S>();
    }
};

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

struct hclFloatVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclFloatVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        hkVector4f v;
        v.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + index * m_buffer->m_stride));
        return v;
    }
};


class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
    };
    struct CollidableTransformMap {
        int32_t m_transformSetIndex;
        hkArray<uint32_t, hkContainerHeapAllocator> m_transformIndices;
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;
    };
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<float, hkContainerHeapAllocator> m_particleDatas;
    hkArray<uint16_t, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<uint16_t, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<uint8_t, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<const void*, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkArray<uint32_t, hkContainerHeapAllocator> m_staticCollisionMasks;
    hkArray<hkBool, hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;
    hkArray<const void*, hkContainerHeapAllocator> m_collidablePinchingDatas;
    uint16_t m_minPinchedParticleIndex;
    uint16_t m_maxPinchedParticleIndex;
};

class hclContactPointSet {
public:
    void* m_contactPoints;
    uint16_t* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    char* m_contactPinchPriority;
    int32_t m_numContactPoints;
};

class hclCollisionTriangles;
class hclCollisionConvexes;
class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
    hkArray<void*, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_instanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_worldCollidables;
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
    float m_lastTimeStepUsed;
    float m_effectiveGlobalDampingInv;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    hkArray<const void*, hkContainerHeapAllocator> m_allActions;
    hkArray<int32_t, hkContainerHeapAllocator> m_allActionIds;
    hclContactPointSet m_contactPointSet;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};


class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    enum ParticleState {
        STATE_FREE = 0,
        STATE_PINCHED = 1,
        STATE_TO_ANIM = 2,
        STATE_TO_SIM = 3
    };

    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        hkArray<float, hkContainerHeapAllocator> m_transitionTimers;
        hkArray<hkEnum<ParticleState, uint8_t>, hkContainerHeapAllocator> m_particleStates;
    };

private:
    template <typename VECTOR_ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f787f0
template <>
void hclAntiPinchConstraintSet::applyConstraintSetGeneric<hclFloatVectorAccessor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData) const
{
    ClothMonitorFrameInfo timer("TtAnti-Pinch Constraints");

    Runtime* runtime = static_cast<Runtime*>(constraintData);
    hkSimdFloat32 toAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toAnimPeriod));
    hkSimdFloat32 toSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toSimPeriod));
    hkSimdFloat32 maxSimDist = hkSimdFloat32::convert(_mm_set_ps1(m_toSimMaxDistance));
    hkSimdFloat32 invToSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toSimPeriod));
    hkSimdFloat32 invToAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toAnimPeriod));

    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    uint16_t minPinched = simClothData->m_minPinchedParticleIndex;

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        hkBool isPinched = simClothInstance->m_contactPointSet.m_particlePinched[pIdx - minPinched];
        ParticleState state = runtime->m_particleStates[i];

        switch (state) {
        case STATE_FREE:
        case STATE_TO_SIM:
            if (isPinched) {
                runtime->m_particleStates[i] = STATE_TO_ANIM;
                runtime->m_transitionTimers[i] = 0.0f;
                runtime->m_referenceDistances[i] = 3.40282e+38f;
            }
            break;
        case STATE_PINCHED:
        case STATE_TO_ANIM:
            if (!isPinched) {
                runtime->m_particleStates[i] = STATE_TO_SIM;
                runtime->m_transitionTimers[i] = 0.0f;
            }
            break;
        default:
            break;
        }
    }

    hclFloatVectorAccessor refPositions(referenceBuffer.m_positions);

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        uint16_t refIdx = m_perParticleData[i].m_referenceVertex;
        ParticleState state = runtime->m_particleStates[i];
        if (state == STATE_FREE) {
            continue;
        }

        hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_transitionTimers[i]));

        switch (state) {
        case STATE_PINCHED: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[pIdx] = refWorld;
            break;
        }
        case STATE_TO_ANIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_35_m128_f32_0);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                runtime->m_referenceDistances[i] = dist.getReal();
            } else if (t.isGreaterEqual(toAnimPeriod)) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else {
                hkSimdFloat32 refDist = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_referenceDistances[i]));
                hkSimdFloat32 one = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_3_m128_f32_0);
                hkSimdFloat32 maxDist = (one - t * invToAnimPeriod) * refDist;
                if (dist.isGreater(maxDist)) {
                    hkSimdFloat32 dist2 = dist * dist;
                    hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    hkSimdFloat32 scale = invDist * (maxDist - dist);
                    simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
                }
            }
            break;
        }
        case STATE_TO_SIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_35_m128_f32_0);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else if (t.isLess(toSimPeriod)) {
                hkSimdFloat32 clampedDist = dist;
                if (clampedDist.isGreater(maxSimDist)) {
                    clampedDist = maxSimDist;
                }
                hkSimdFloat32 dist2 = clampedDist * clampedDist;
                hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                simClothInstance->m_particlePositions[pIdx] = refWorld;
                hkSimdFloat32 scale = (t * invToSimPeriod * clampedDist) * invDist;
                simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
            }
            break;
        }
        default:
            break;
        }
    }

    timer.finish();
}
}   // namespace ns_hclAntiPinchConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor

// @f4 0x141f78d10  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:103
namespace ns_hclAntiPinchConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor {
extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
    extern __declspec(align(16)) const hkInt32 g_vectorfConstants_35_m128_f32_0[4];
    extern __declspec(align(16)) const hkInt32 g_vectorfConstants_3_m128_f32_0[4];
}

namespace hkMath {
    extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatThree[4];
    extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatHalf[4];

    __forceinline static hkQuadFloat32 __cdecl quadRsqrt23(const hkQuadFloat32& r)
    {
        const hkQuadFloat32 e = _mm_rsqrt_ps(r);
        const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)hkMath_hkSse_floatHalf, e);
        const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
        return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)hkMath_hkSse_floatThree, ree));
    }
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrt;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return _mm_mul_ps(self.m_real, hkMath::quadRsqrt23(self.m_real)); break;
        case HK_ACC_12_BIT: return _mm_mul_ps(self.m_real, _mm_rsqrt_ps(self.m_real)); break;
        default:            return _mm_sqrt_ps(self.m_real); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrt<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrtInv;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return hkMath::quadRsqrt23(self.m_real); break;
        case HK_ACC_12_BIT: return _mm_rsqrt_ps(self.m_real); break;
        default:            return _mm_setzero_ps(); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrtInv<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

struct SimdRealWrap : public hkSimdFloat32 {
    __forceinline explicit SimdRealWrap(const hkSimdFloat32& x) { m_real = x.m_real; }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrt23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrt<A, S>::apply(*this));
    }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrtInv23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrtInv<A, S>::apply(*this));
    }
};

struct Vec4Wrap : public hkVector4f {
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 length23() const
    {
        const hkSimdFloat32 len2 = lengthSquared<N>();
        return static_cast<const SimdRealWrap&>(len2).sqrt23<A, S>();
    }
};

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

class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
    };
    struct CollidableTransformMap {
        int32_t m_transformSetIndex;
        hkArray<uint32_t, hkContainerHeapAllocator> m_transformIndices;
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;
    };
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<float, hkContainerHeapAllocator> m_particleDatas;
    hkArray<uint16_t, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<uint16_t, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<uint8_t, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<const void*, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkArray<uint32_t, hkContainerHeapAllocator> m_staticCollisionMasks;
    hkArray<hkBool, hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;
    hkArray<const void*, hkContainerHeapAllocator> m_collidablePinchingDatas;
    uint16_t m_minPinchedParticleIndex;
    uint16_t m_maxPinchedParticleIndex;
};

class hclContactPointSet {
public:
    void* m_contactPoints;
    uint16_t* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    char* m_contactPinchPriority;
    int32_t m_numContactPoints;
};

class hclCollisionTriangles;
class hclCollisionConvexes;
class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
    hkArray<void*, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_instanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_worldCollidables;
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
    float m_lastTimeStepUsed;
    float m_effectiveGlobalDampingInv;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    hkArray<const void*, hkContainerHeapAllocator> m_allActions;
    hkArray<int32_t, hkContainerHeapAllocator> m_allActionIds;
    hclContactPointSet m_contactPointSet;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};


class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    enum ParticleState {
        STATE_FREE = 0,
        STATE_PINCHED = 1,
        STATE_TO_ANIM = 2,
        STATE_TO_SIM = 3
    };

    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        hkArray<float, hkContainerHeapAllocator> m_transitionTimers;
        hkArray<hkEnum<ParticleState, uint8_t>, hkContainerHeapAllocator> m_particleStates;
    };

private:
    template <typename VECTOR_ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f78d10
template <>
void hclAntiPinchConstraintSet::applyConstraintSetGeneric<hclSimdVectorAccessor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData) const
{
    ClothMonitorFrameInfo timer("TtAnti-Pinch Constraints");

    Runtime* runtime = static_cast<Runtime*>(constraintData);
    hkSimdFloat32 toAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toAnimPeriod));
    hkSimdFloat32 toSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toSimPeriod));
    hkSimdFloat32 maxSimDist = hkSimdFloat32::convert(_mm_set_ps1(m_toSimMaxDistance));
    hkSimdFloat32 invToSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toSimPeriod));
    hkSimdFloat32 invToAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toAnimPeriod));

    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    uint16_t minPinched = simClothData->m_minPinchedParticleIndex;

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        hkBool isPinched = simClothInstance->m_contactPointSet.m_particlePinched[pIdx - minPinched];
        ParticleState state = runtime->m_particleStates[i];

        switch (state) {
        case STATE_FREE:
        case STATE_TO_SIM:
            if (isPinched) {
                runtime->m_particleStates[i] = STATE_TO_ANIM;
                runtime->m_transitionTimers[i] = 0.0f;
                runtime->m_referenceDistances[i] = 3.40282e+38f;
            }
            break;
        case STATE_PINCHED:
        case STATE_TO_ANIM:
            if (!isPinched) {
                runtime->m_particleStates[i] = STATE_TO_SIM;
                runtime->m_transitionTimers[i] = 0.0f;
            }
            break;
        default:
            break;
        }
    }

    hclSimdVectorAccessor refPositions(referenceBuffer.m_positions);

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        uint16_t refIdx = m_perParticleData[i].m_referenceVertex;
        ParticleState state = runtime->m_particleStates[i];
        if (state == STATE_FREE) {
            continue;
        }

        hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_transitionTimers[i]));

        switch (state) {
        case STATE_PINCHED: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[pIdx] = refWorld;
            break;
        }
        case STATE_TO_ANIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_35_m128_f32_0);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                runtime->m_referenceDistances[i] = dist.getReal();
            } else if (t.isGreaterEqual(toAnimPeriod)) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else {
                hkSimdFloat32 refDist = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_referenceDistances[i]));
                hkSimdFloat32 one = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_3_m128_f32_0);
                hkSimdFloat32 maxDist = (one - t * invToAnimPeriod) * refDist;
                if (dist.isGreater(maxDist)) {
                    hkSimdFloat32 dist2 = dist * dist;
                    hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    hkSimdFloat32 scale = invDist * (maxDist - dist);
                    simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
                }
            }
            break;
        }
        case STATE_TO_SIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)g_vectorfConstants_35_m128_f32_0);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else if (t.isLess(toSimPeriod)) {
                hkSimdFloat32 clampedDist = dist;
                if (clampedDist.isGreater(maxSimDist)) {
                    clampedDist = maxSimDist;
                }
                hkSimdFloat32 dist2 = clampedDist * clampedDist;
                hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                simClothInstance->m_particlePositions[pIdx] = refWorld;
                hkSimdFloat32 scale = (t * invToSimPeriod * clampedDist) * invDist;
                simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
            }
            break;
        }
        default:
            break;
        }
    }

    timer.finish();
}
}   // namespace ns_hclAntiPinchConstraintSet_applyConstraintSetGeneric_hclSimdVectorAccessor

// @f4 0x141f79300  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclAntiPinchConstraintInstanceData {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclAntiPinchConstraintInstanceData(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclAntiPinchConstraintInstanceData

// @f4 0x141f79370
namespace ns_hclAntiPinchConstraintInstanceData_dtor {
// Reference: FNV hkxsparselyanimatedenumclass.cpp array destruction. Target contains three arrays; final base type from target vtable binding.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,int);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(hkMemoryAllocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct hclAntiPinchConstraintInstanceData:hkBaseObject {unsigned __int64 field8;Array<int> first,second;Array<char> third;void hclAntiPinchConstraintInstanceData_dtor();};
void hclAntiPinchConstraintInstanceData::hclAntiPinchConstraintInstanceData_dtor(){third.Clear(hkContainerHeapAllocator_s_alloc);second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);hkBaseObject::~hkBaseObject();}
}   // namespace ns_hclAntiPinchConstraintInstanceData_dtor

// @f4 0x141f79440  Havok/cloth/cloth/constraint/antipinch/hclAntiPinchConstraintSet.h:28
namespace ns_hclAntiPinchConstraintInstanceData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclAntiPinchConstraintInstanceData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_operator_new

// @f4 0x141f79470  Havok/cloth/cloth/constraint/antipinch/hclAntiPinchConstraintSet.h:28
namespace ns_hclAntiPinchConstraintInstanceData_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclAntiPinchConstraintInstanceData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_operator_delete

// @f4 0x141f79500
namespace ns_hclAntiPinchConstraintInstanceData_scalar_deleting_dtor {
void hclAntiPinchConstraintInstanceData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintInstanceData(void* object, uint32_t flags) {
    hclAntiPinchConstraintInstanceData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_scalar_deleting_dtor

// @f4 0x141f79560  Havok/common/base/container/array/hkarray.inl:169
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_hkEnum(MemoryInterface& memory) throw();
};
void Buffer::hkArrayBase_clearAndDeallocate_hkEnum(MemoryInterface& memory) throw() {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*1);
 storage=0; capacityFlags=0x80000000;
}

// @f4 0x141f79600  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkEnum {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkEnum(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkEnum

// @f4 0x141f79650  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_setSize_hkEnum {
// Growable byte array: data pointer, element count, capacity with flag bits in the top two bits.
struct ByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_setSize_hkEnum(void* allocator, int n, const uint8_t& fill);
};

// Grows the storage of an array to hold at least the requested number of elements.
void hkArrayUtil_reserve(int* result, void* allocator, void* array, int capacity, int elementSize);

// src: reasoned name unknown; kept as the placeholder.
// Resizes the array to n elements, filling every newly added element with the given byte.
void ByteArray::hkArrayBase_setSize_hkEnum(void* alloc, int n, const uint8_t& fill)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity * 2;
        int result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 1);
    }
    int count = n - size;
    uint8_t* p = data + size;
    for (int i = 0; i < count; ++i)
    {
        new (p + i) uint8_t(fill);
    }
    size = n;
}
}   // namespace ns_hkArrayBase_setSize_hkEnum

// @f4 0x141f796e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintInstanceData {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkEnum(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintInstanceData

// @f4 0x141f797b0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hkEnum {
struct GrowResult {
    uint32_t status;
};

extern const uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(GrowResult* result, const void* allocator, void* array, int32_t capacity, int32_t elementSize);

// A Havok-style byte array.  src: modding community (hkArray)
struct ByteArray {
    uint8_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

inline void ConstructFill(uint8_t* bytes, int32_t count, const uint8_t& fill) {
    for (int32_t i = 0; i < count; ++i) {
        new (bytes + i) uint8_t(fill);
    }
}

// Resizes the array to size, filling new bytes with *fill (growing the buffer, at least doubling, when needed).
void hkArray_setSize_hkEnum(ByteArray* array, int32_t size, const uint8_t* fill) {
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, array, size < doubled ? doubled : size, 1);
    }
    ConstructFill(array->data + array->size, size - array->size, *fill);
    array->size = size;
}
}   // namespace ns_hkArray_setSize_hkEnum

// @f4 0x141f785b0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:69
namespace ns_hclAntiPinchConstraintSet_ctor_hclAntiPinchConstraintSetCpu {
// The derived-class vtable.  src: RTTI (??_7hclAntiPinchConstraintSet@@6B@)
extern "C" void* hclAntiPinchConstraintSet_vftable[];

// The base-class constructor.  src: traced callee
extern "C" void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t type);

// The anti-pinch constraint set.  src: RTTI (hclAntiPinchConstraintSet)
struct hclAntiPinchConstraintSet
{
    void*    m_pVTable;    // +0x00
    uint8_t  m_pad08[0x18];
    uint64_t m_perParticleData_m_data;   // +0x20
    uint32_t m_perParticleData_m_size;   // +0x28
    volatile uint32_t m_uField2c;   // +0x2c
};

// Initialises the constraint set and its defaults.  src: RTTI
hclAntiPinchConstraintSet* hclAntiPinchConstraintSet_ctor(hclAntiPinchConstraintSet* self)
{
    hclConstraintSet_ctor_hclConstraintSetType(self, HCL_CONSTRAINTSET_ANTI_PINCH);
    self->m_pVTable = hclAntiPinchConstraintSet_vftable;
    self->m_uField2c = 0x80000000;
    self->m_perParticleData_m_data = 0;
    self->m_perParticleData_m_size = 0;
    return self;
}
}   // namespace ns_hclAntiPinchConstraintSet_ctor_hclAntiPinchConstraintSetCpu
