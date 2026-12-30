// Functions of Havok/physics/physics/collide/query/collector/hknpClosestHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae7e0  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.cpp:15
union ExtentValue
{
    float value;
    uint32_t bits;
};

struct BlockPair
{
    __m128 first;
    __m128 second;
};

struct hknpCollisionResult
{
    BlockPair blocks;
    ExtentValue extent;
    uint32_t unk24;
    uint32_t m_queryBodyInfo_m_bodyId;
    uint16_t m_queryBodyInfo_m_shapeMaterialId;
    uint32_t m_queryBodyInfo_m_shapeKey;
    uint32_t m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_queryBodyInfo_m_shapeUserData;
    uint32_t m_hitBodyInfo_m_bodyId;
    uint16_t m_hitBodyInfo_m_shapeMaterialId;
    uint32_t m_hitBodyInfo_m_shapeKey;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hitBodyInfo_m_shapeUserData;
    uint32_t m_queryType;
    uint32_t m_hitResult;
};

struct hknpClosestHitCollector
{
    uint64_t unk00;
    uint64_t unk08;
    __m128 broadcast;
    BlockPair blocks;
    ExtentValue extent;
    uint32_t unk44;
    uint32_t m_hit_m_queryBodyInfo_m_bodyId;
    uint16_t m_hit_m_queryBodyInfo_m_shapeMaterialId;
    uint32_t m_hit_m_queryBodyInfo_m_shapeKey;
    uint32_t m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hit_m_queryBodyInfo_m_shapeUserData;
    uint32_t m_hit_m_hitBodyInfo_m_bodyId;
    uint16_t m_hit_m_hitBodyInfo_m_shapeMaterialId;
    uint32_t m_hit_m_hitBodyInfo_m_shapeKey;
    uint32_t m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hit_m_hitBodyInfo_m_shapeUserData;
    uint32_t m_hit_m_queryType;
    uint32_t m_hit_m_hitResult;
    uint8_t m_hasHit;
};

void hknpClosestHitCollector_addHit(hknpClosestHitCollector* dest, const hknpCollisionResult& hit)
{
    if (dest->extent.value > hit.extent.value)
    {
        dest->blocks = hit.blocks;
        dest->extent.bits = hit.extent.bits;
        dest->m_hit_m_queryBodyInfo_m_bodyId = hit.m_queryBodyInfo_m_bodyId;
        dest->m_hit_m_queryBodyInfo_m_shapeMaterialId = hit.m_queryBodyInfo_m_shapeMaterialId;
        dest->m_hit_m_queryBodyInfo_m_shapeKey = hit.m_queryBodyInfo_m_shapeKey;
        dest->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = hit.m_queryBodyInfo_m_shapeCollisionFilterInfo;
        dest->m_hit_m_queryBodyInfo_m_shapeUserData = hit.m_queryBodyInfo_m_shapeUserData;
        dest->m_hit_m_hitBodyInfo_m_bodyId = hit.m_hitBodyInfo_m_bodyId;
        dest->m_hit_m_hitBodyInfo_m_shapeMaterialId = hit.m_hitBodyInfo_m_shapeMaterialId;
        dest->m_hit_m_hitBodyInfo_m_shapeKey = hit.m_hitBodyInfo_m_shapeKey;
        dest->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo = hit.m_hitBodyInfo_m_shapeCollisionFilterInfo;
        dest->m_hit_m_hitBodyInfo_m_shapeUserData = hit.m_hitBodyInfo_m_shapeUserData;
        dest->m_hit_m_queryType = hit.m_queryType;
        dest->m_hit_m_hitResult = hit.m_hitResult;
        (&dest->m_hasHit)[0] = 1;
        dest->broadcast = _mm_set1_ps(hit.extent.value);
    }
}

// @f4 0x1414ae870  Havok/common/base/math/vector/sse/hkssesimdreal.inl:782
void hkSimdFloat32_load_1(float* destination, float* p)
{
    __m128 value = _mm_load_ss(p);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}

// @f4 0x1414ae880  Havok/common/base/math/vector/sse/hkssesimdreal.inl:734
// src: Havok hkVector4
struct LocalHkVector4
{
    void hkSimdReal_AdvancedInterface_unrollf_load_1_apply(const float& value); // setAll
    __m128 quad;
};

void LocalHkVector4::hkSimdReal_AdvancedInterface_unrollf_load_1_apply(const float& p)
{
    quad = _mm_set1_ps(p);
}

// @f4 0x1414ae890  Havok/common/base/math/vector/sse/hkssesimdreal.inl:746
void hkSimdReal_AdvancedInterface_unrollf_load_2_apply(float* self, float* p)
{
    __m128 value = _mm_load_ss(p);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(self, value);
}

// @f4 0x1414ae8a0  Havok/common/base/math/vector/sse/hkssesimdreal.inl:722
void hkSimdReal_AdvancedInterface_unrollf_load_0_apply(float* self, float* p)
{
    __m128 value = _mm_load_ss(p);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(self, value);
}

// @f4 0x1414ae8b0  Havok/common/base/types/hkBaseTypes.h:873
void* hkPadSpu_float_ref(void* value)
{
    return value;
}
