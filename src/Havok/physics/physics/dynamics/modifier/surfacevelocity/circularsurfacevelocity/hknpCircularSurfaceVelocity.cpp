// Functions of Havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpCircularSurfaceVelocity in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f90cc0  Havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpCircularSurfaceVelocity.cpp:24
struct hknpCircularSurfaceVelocity
{
    uint8_t pad0[0x20];
    __m128 m20;
    __m128 m30;
};

struct Object2
{
    __m128 m0;
};

struct Object3
{
    __m128 m0;
};

struct Object4
{
    __m128 m0;
};

void* hknpCircularSurfaceVelocity_calcSurfaceVelocity(const hknpCircularSurfaceVelocity* apArg1, Object2* __restrict positionWs, void* __restrict normalWs, void* shapeTransform, Object4* __restrict linearSurfaceVelocityWsOut, Object3* __restrict angularSurfaceVelocityWsOut)
{
    __m128 xmm2;
    __m128 xmm1;
    xmm2 = positionWs->m0;
    xmm1 = apArg1->m30;
    auto t1 = apArg1->m20;
    xmm2 = _mm_sub_ps(xmm2, t1);
    __m128 xmm0 = xmm1;
    (&angularSurfaceVelocityWsOut->m0)[0] = xmm1;
    xmm0 = _mm_shuffle_ps(xmm0, xmm1, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm2);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm1);
    xmm2 = _mm_sub_ps(xmm2, xmm0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    (&linearSurfaceVelocityWsOut->m0)[0] = xmm2;
    return linearSurfaceVelocityWsOut;
}
