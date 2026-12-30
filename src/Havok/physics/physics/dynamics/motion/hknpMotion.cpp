// Functions of Havok/physics/physics/dynamics/motion/hknpMotion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"
#include "types/hknpSolverIdDiscriminant.h"

// @f4 0x14174e8b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpMotion(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x14174e8d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpMotion(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x14174eb20  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:31
struct Matrix
{
    __m128 rows[3];
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t scale0;
    uint16_t scale1;
    uint16_t scale2;
    uint16_t scale3;
};

void hkRotationf_set(void* matrix, const void* source);
void hkMatrix3f_setMulInverse(void* destination, const Matrix* scaled, const Matrix* matrix);

void hknpMotion_getInverseInertiaWorld(Source* source, void* destination)
{
    Matrix matrix;
    Matrix scaled;

    hkRotationf_set(&matrix, &source->unk10);

    __m128d raw = _mm_load_sd((const double*)&source->scale0);
    __m128 zero = _mm_setzero_ps();
    __m128 lanes = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_castps_si128(zero), _mm_castpd_si128(raw)));

    __m128 s0 = _mm_shuffle_ps(lanes, lanes, 0);
    __m128 s1 = _mm_shuffle_ps(lanes, lanes, 0x55);
    __m128 s2 = _mm_shuffle_ps(lanes, lanes, 0xaa);

    __m128 r0 = _mm_mul_ps(s0, matrix.rows[0]);
    __m128 r1 = _mm_mul_ps(s1, matrix.rows[1]);
    __m128 r2 = _mm_mul_ps(s2, matrix.rows[2]);

    scaled.rows[0] = r0;
    scaled.rows[1] = r1;
    scaled.rows[2] = r2;

    hkMatrix3f_setMulInverse(destination, &scaled, &matrix);
}

// @f4 0x14174ec70  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:127
namespace ns_hknpMotion_getAngularVelocity {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
    void getAngularVelocity(hkVector4f& result) const;
};

extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

void hknpMotion::getAngularVelocity(hkVector4f& angularVelWorldOut) const
{
    __m128 angular = this->angular.value;
    __m128 inertia = angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, g_vectorfConstants_18_m128_f32_0);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    angularVelWorldOut.value = sum;
}
}   // namespace ns_hknpMotion_getAngularVelocity

// @f4 0x14174f180  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:152
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setAngularVelocity {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};


struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    void setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f180
void hknpMotion::setAngularVelocity(hkVector4f const& angVelocityWorld){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocityWorld);
}
}   // namespace ns_hknpMotion_setAngularVelocity
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f210  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:67
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setVelocities {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};


struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    void setVelocities(hkVector4f const&,hkVector4f const&,hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f210
void hknpMotion::setVelocities(hkVector4f const& linearVelocity,hkVector4f const& angularVelocity,hkVector4f const& centerOfLinearVelocityInWorld){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angularVelocity);
 hkVector4f offset,correction;
 offset.setSub(centerOfLinearVelocityInWorld,m_centerOfMassAndMassFactor);
 correction.setCross(offset,angularVelocity);
 m_linearVelocity.setAdd(correction,linearVelocity);
}
}   // namespace ns_hknpMotion_setVelocities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f2c0  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:77
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setPreviousStepVelocities {
// The 0.5 constant the quaternion rotate uses lives at g_vectorfConstants_18_m128_f32_0 in the game;
// g_vectorfConstants[HK_QUADREAL_INV_2] = base + 0x120 lands exactly on it.
#define g_vectorfConstants g_vectorfConstants_2_global

// src: PC_PDB_2019 0x14174f2c0
// hknpMotion::setPreviousStepVelocities

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x00
    hkQuaternionf m_orientation;              // 0x10
    char m_pad[0x40];                         // 0x20..0x5f
    hkVector4f m_previousStepLinearVelocity;  // 0x60
    hkVector4f m_previousStepAngularVelocity; // 0x70
    void setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                   const hkVector4f& angularVelocity,
                                   const hkVector4f& centerOfLinearVelocityInWorld);
};

void hknpMotion::setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                           const hkVector4f& angularVelocity,
                                           const hkVector4f& centerOfLinearVelocityInWorld)
{
    // previous-step angular velocity = inverse-rotate angularVelocity by orientation
    hkVector4f ang;
    ang._setRotatedInverseDir(m_orientation, angularVelocity);
    m_previousStepAngularVelocity = ang;

    // previous-step linear velocity = (center - centerOfMass) x angularVelocity + linearVelocity
    hkVector4f diff;
    diff.setSub(centerOfLinearVelocityInWorld, m_centerOfMassAndMassFactor);
    hkVector4f lin;
    lin.setCross(diff, angularVelocity);
    lin.add(linearVelocity);
    m_previousStepLinearVelocity = lin;
}
}   // namespace ns_hknpMotion_setPreviousStepVelocities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f370  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:230
namespace ns_hknpMotion_reintegrate {



struct hkHalf {
    int16_t m_value;
};

class hknpMotion {
public:
    void reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint32_t m_firstAttachedBodyId;
    uint32_t m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    uint16_t m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    uint8_t m_cellIndex;
    uint8_t m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionUtil {
    static void integrateMotionTransform(
        const hkVector4f& linVel,
        const hkVector4f& angVel,
        const hkSimdFloat32& deltaTime,
        hknpMotion* __restrict motion);
};

// src: PC_PDB_2019 0x14174f370
void hknpMotion::reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime) {
    hkVector4f linVel = m_previousStepLinearVelocity;
    hkVector4f angVel = m_previousStepAngularVelocity;

    union {
        int i;
        float f;
    } u;
    u.i = static_cast<int>(m_integrationFactor.m_value) << 16;
    __m128 factor = _mm_set_ss(u.f);
    factor = _mm_shuffle_ps(factor, factor, 0);
    __m128 scaled = _mm_mul_ps(factor, t.m_real);
    __m128i s = _mm_srai_epi32(_mm_castps_si128(scaled), 16);
    __m128i p = _mm_packs_epi32(s, s);
    float outF;
    _mm_store_ss(&outF, _mm_castsi128_ps(p));
    m_integrationFactor.m_value = *reinterpret_cast<const int16_t*>(&outF);

    hkSimdFloat32 tCopy = t;
    hkSimdFloat32 reverseTime;
    reverseTime.m_real = _mm_sub_ps(_mm_mul_ps(deltaTime.m_real, tCopy.m_real), deltaTime.m_real);

    m_previousStepLinearVelocity.m_quad = _mm_mul_ps(linVel.m_quad, tCopy.m_real);
    m_previousStepAngularVelocity.m_quad = _mm_mul_ps(angVel.m_quad, tCopy.m_real);

    hknpMotionUtil::integrateMotionTransform(linVel, angVel, reverseTime, this);
}
}   // namespace ns_hknpMotion_reintegrate

// @f4 0x14174f720  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:205
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpMotion_reduceKineticEnergy {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

class hknpMotion
{
public:
    void reduceKineticEnergy(const hkSimdFloat32& energyToRemove);

private:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    char m_motionProperties[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

// src: PC_PDB_2019
void hknpMotion::reduceKineticEnergy(const hkSimdFloat32& energy)
{
    hkVector4f inverseInertiaAndMass, inertiaAndMass, angularMomentum;
    inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
    inertiaAndMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(inverseInertiaAndMass);
    angularMomentum.setMul(m_angularVelocity, inertiaAndMass);

    const hkSimdFloat32 twiceEnergy =
        m_linearVelocity.lengthSquared<3>() * inertiaAndMass.getComponent<3>() +
        angularMomentum.dot<3>(m_angularVelocity);
    const hkSimdFloat32 twiceEnergyToRemove = energy + energy;
    if (!twiceEnergyToRemove.isGreaterEqual(twiceEnergy)) {
        hkSimdFloat32 removedFraction;
        removedFraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(twiceEnergyToRemove, twiceEnergy);
        const hkSimdFloat32 speedScale = (twiceEnergy - removedFraction).sqrt();
        m_linearVelocity.mul(speedScale);
        m_angularVelocity.mul(speedScale);
    } else {
        m_linearVelocity.setZero();
        m_angularVelocity.setZero();
    }
}
}   // namespace ns_hknpMotion_reduceKineticEnergy
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14174f880  Havok/physics/physics/dynamics/motion/hknpMotion.inl:42
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_getPointVelocity_2 {
#define g_vectorfConstants g_vectorfConstants_2




class hknpMotion
{
public:
    void _getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f880
void hknpMotion::_getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const
{
    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f worldAngVel;
    worldAngVel._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f vel;
    vel.setCross(worldAngVel, relPos);
    velOut.setAdd(vel, m_linearVelocity);
}
}   // namespace ns_hknpMotion_getPointVelocity_2
#pragma pop_macro("g_vectorfConstants")
