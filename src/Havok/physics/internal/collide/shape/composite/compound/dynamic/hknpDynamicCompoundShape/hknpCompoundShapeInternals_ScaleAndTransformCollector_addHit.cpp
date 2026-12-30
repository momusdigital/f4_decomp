#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hknpStaticCompoundShapeInternals.h"

// src: PC_PDB_2019 0x141571d30


extern __m128 hkMath_hkSse_floatThree;    // 1.5  (rsqrt Newton constant)
extern __m128 hkMath_hkSse_floatHalf;    // 0.5  (rsqrt Newton constant)

__forceinline void normalize(hkVector4f& value)
{
    __m128 n2 = _mm_mul_ps(value.m_quad, value.m_quad);
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(n2, n2, 0x55), _mm_shuffle_ps(n2, n2, 0)), _mm_shuffle_ps(n2, n2, 0xaa));
    __m128 r = _mm_rsqrt_ps(len2);
    r = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(len2, r), r)), _mm_mul_ps(r, hkMath_hkSse_floatHalf));
    value.m_quad = _mm_mul_ps(value.m_quad, r);
}

struct hknpCollisionResult;

class hknpCollisionQueryCollector
{
public:
    virtual void v0() = 0;                     // slot 0
    virtual void v1() = 0;                     // slot 1
    virtual void reset() = 0;                     // slot 2
    virtual void addHit(hknpCollisionResult const& hit) = 0;  // slot 3

    void* m_field8;                            // 0x08..0x10
    hkVector4f m_field10;                      // 0x10..0x20
};

struct hknpCollisionResult
{
    hkVector4f m_position;     // 0x00
    hkVector4f m_normal;       // 0x10
    hkVector4f m_payload20;    // 0x20
    hkVector4f m_payload30;    // 0x30
    hkVector4f m_payload40;    // 0x40
    hkVector4f m_payload50;    // 0x50
};


template <class TR>
class hknpCompoundShapeInternals_Target
{
public:
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;                    // 0x20
        hkVector4f m_invScale;                 // 0x30
        hkTransformf const* m_transform;       // 0x40
        hknpCollisionQueryCollector* m_childCollector; // 0x48

        virtual void addHit(hknpCollisionResult const& flippedHit);
    };
};

template <class TR>
void hknpCompoundShapeInternals_Target<TR>::ScaleAndTransformCollector::addHit(hknpCollisionResult const& flippedHit)
{
    hknpCollisionResult hit = flippedHit;
    hit.m_position.mul(m_scale);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);
    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(m_transform->getRotation(), hit.m_normal);
    normalize(hit.m_normal);
    m_childCollector->addHit(hit);
    m_field10.m_quad = m_childCollector->m_field10.m_quad;
}

template class hknpCompoundShapeInternals_Target<hknpStaticCompoundShapeInternals>;