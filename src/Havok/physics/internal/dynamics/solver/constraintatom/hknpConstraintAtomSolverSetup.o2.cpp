// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "hknpCollisionTypes.h"

// @f4 0x1418f8530  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:166

// src: PDB 1.10.155
struct hkpVelocityAccumulator2
{
    unsigned char m_type;                       // 0x00
    unsigned char m_context;                    // 0x01
    unsigned int m_deactivationClass;           // 0x04
    float m_gravityFactor;                      // 0x08
    char m_padding[4];                          // 0x0c
    hkVector4f m_linearVel;                     // 0x10
    hkVector4f m_angularVel;                    // 0x20
    hkVector4f m_invMasses;                     // 0x30
    hkVector4f m_scratch0;                      // 0x40
    hkVector4f m_scratch1;                      // 0x50
    hkVector4f m_scratch2;                      // 0x60
    hkVector4f m_scratch3;                      // 0x70
    hkQuaternionf m_coreQworld;                 // 0x80
    hkVector4f m_prevIntegrationLinearVelocity; // 0x90
    hkVector4f m_prevIntegrationAngularVelocity;// 0xa0
};

// hkRotationf::set
extern void hkRotationf_set(hkRotationf* rotationOut, const hkQuaternionf& quaternionIn);

namespace
{

// src: PC_PDB_2019 0x1418f8530
void _initVelocityAccumulator(const hknpMotion* __restrict motion, hkpVelocityAccumulator2* velAccum)
{
    hkVector4f linVel = motion->m_linearVelocity;
    hkVector4f angVel = motion->m_angularVelocity;
    velAccum->m_linearVel = linVel;
    velAccum->m_angularVel = angVel;

    __m128 packedInertia = _mm_castpd_ps(_mm_load_sd((const double*)&motion->m_inverseInertia[0]));
    velAccum->m_invMasses.m_quad = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), _mm_castps_si128(packedInertia)));

    __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    __m128 conjugate = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, 0x40));

    hkQuaternionf motionQworld;
    motionQworld.m_vec.m_quad = _mm_xor_ps(conjugate, motion->m_orientation.m_vec.m_quad);

    hkRotationf motionRworld;
    hkRotationf_set(&motionRworld, motionQworld);

    velAccum->m_scratch0 = motionRworld.getColumn<0>();
    velAccum->m_scratch1 = motionRworld.getColumn<1>();
    velAccum->m_scratch2 = motionRworld.getColumn<2>();
    velAccum->m_scratch3 = motion->m_centerOfMassAndMassFactor;
    velAccum->m_coreQworld = motionQworld;
    velAccum->m_prevIntegrationLinearVelocity = motion->m_previousStepLinearVelocity;
    velAccum->m_prevIntegrationAngularVelocity = motion->m_previousStepAngularVelocity;
}

} // namespace
