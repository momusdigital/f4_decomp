// Functions of Havok/physics/physics/collide/narrowphase/hknpCollidePipeline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/Vector4.h"
#include "fields/hknpManifold.h"

// @f4 0x1418f2370  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpCollidePipeline(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1418f23a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:639
void hkMath_prefetch128_hknpCollidePipeline(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}

// @f4 0x1418f23b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hknpCollidePipeline(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x1418f3330  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector.inl:22
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*Callback9V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCvxCvxCdDetector_buildJacobians(int64_t tl,int64_t sharedData,uint64_t *cdBodyA,uint64_t *cdBodyB, int64_t manifolds,int numManifoldCreated,uint64_t manifoldCdCache,uint64_t jacInjector)
{
  int64_t *value1;
  int64_t value2;
  int64_t index;

  value1 = *(int64_t **)(*(int64_t *)(tl + 0x30) + 0x568);
  ((Callback6V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(jacInjector), (uint64_t)(cdBodyA[2]), (uint64_t)(*cdBodyA), (uint64_t)(cdBodyB[2]), (uint64_t)(*cdBodyB));
  index = 0;
  do {
    value2 = *value1;
    cdBodyB[4] = *(uint64_t *)&((fields::hknpManifold *)manifolds)->m_materialB;
    ((Callback9V)(*(uint64_t *)(value2 + 0x68)))((uint64_t)(value1), (uint64_t)(jacInjector), (uint64_t)(0), (uint64_t)(tl), (uint64_t)(*(uint64_t *)(sharedData + 0x18)), (uint64_t)(manifoldCdCache), (uint64_t)(manifolds), (uint64_t)(cdBodyA), (uint64_t)(cdBodyB));
    index = index + 1;
    manifolds = manifolds + 0x100;
  } while (index < numManifoldCreated);
  return;
}

// @f4 0x1418f3480  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.h:366
namespace ns_hkBlockStreamBase_RandomAccessConsumer_dtor {
struct RandomAccessConsumer {
    uint64_t m_blockStream;
    uint64_t unk08;
    uint64_t m_allocator;
    void* m_currentBlock;
};

void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(RandomAccessConsumer* holder);

void hkBlockStreamBase_RandomAccessConsumer_dtor(RandomAccessConsumer* holder)
{
    if (holder->m_currentBlock != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(holder);
        holder->m_currentBlock = 0;
    } else {
        holder->m_currentBlock = 0;
    }
}
}   // namespace ns_hkBlockStreamBase_RandomAccessConsumer_dtor

// @f4 0x1418f34c0
namespace ns_hknpJacobianConsumer_dtor {
struct PointerHolder;

struct hknpJacobianConsumer {
    uint64_t m_blockStream;
    uint64_t unk08;
    uint64_t m_allocator;
    void* m_currentBlock;
};
void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(PointerHolder*);

void hknpJacobianConsumer_dtor(hknpJacobianConsumer* holder)
{
    if (holder->m_currentBlock != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock((PointerHolder*)holder);
        holder->m_currentBlock = 0;
    } else {
        holder->m_currentBlock = 0;
    }
}
}   // namespace ns_hknpJacobianConsumer_dtor

// @f4 0x1418f3d10  Havok/physics/physics/collide/narrowphase/hknpCollidePipeline.cpp:149
// src: PC_PDB_2019 0x1418f3d10 (declaration types; members are read and written at byte offsets)

uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(uint8_t*);

void hknpCollidePipeline_exportActivePair(uint64_t motionA, uint64_t motionB, uint8_t* activePairWriter)
{
    uint8_t* v0;
    uint8_t t0;
    uint8_t t1;
    uint8_t* allocateAndAccessNewBlock;
    uint32_t t3;
    t0 = *(uint8_t*)((uint8_t*)(uint8_t*)motionA + 0x3e);
    t1 = *(uint8_t*)((uint8_t*)(uint8_t*)motionB + 0x3e);
    if (((int32_t)((uint32_t)*(int32_t*)(activePairWriter + 0x10) + 0xc) <= 0xfe0)) {
        v0 = (uint8_t*)((*(uint64_t*)(activePairWriter + 0x8) + (uint64_t)0x20) + (uint64_t)(int64_t)*(int32_t*)(activePairWriter + 0x10));
    } else {
        allocateAndAccessNewBlock = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(activePairWriter);
        v0 = allocateAndAccessNewBlock;
    }
    t3 = *(uint32_t*)((uint8_t*)(uint8_t*)motionA + 0x2c);
    *(uint32_t*)(activePairWriter + 0x10) = (*(uint32_t*)(activePairWriter + 0x10) + 0xc);
    *(uint32_t*)(activePairWriter + 0x14) = (*(uint32_t*)(activePairWriter + 0x14) + 1);
    *(uint8_t*)(v0 + 0x8) = (uint8_t)t0;
    *(uint8_t*)(v0 + 0x9) = (uint8_t)t1;
    ((uint32_t*)(v0))[0] = t3;
    *(uint32_t*)(v0 + 0x4) = *(uint32_t*)((uint8_t*)(uint8_t*)motionB + 0x2c);
}
