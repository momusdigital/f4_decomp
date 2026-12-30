// Functions of Havok/physics/physics/dynamics/motion/hknpMotion in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14174e900  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:85
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotion_setFromMassProperties {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char pad28[0x18];
    hkVector4f m_linearVelocity;
    char pad50[0x20];
    hkVector4f m_previousStepAngularVelocity;

    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void setVelocities(const hkVector4f& linearVelocity, const hkVector4f& angularVelocity,
                       const hkVector4f& centerOfMass);
    void setPreviousStepVelocities(const hkVector4f& linearVelocity, const hkVector4f& angularVelocity,
                                   const hkVector4f& centerOfMass);
    void setFromMassProperties(const hkMassProperties& mp, const hkTransformf& massPropertiesTransform);
};

// src: PC_PDB_2019 0x14174e900
void hknpMotion::setFromMassProperties(const hkMassProperties& mp, const hkTransformf& massPropertiesTransform)
{
    hkVector4f linVel = m_linearVelocity;
    hkVector4f angVel;
    getAngularVelocity(angVel);

    hkVector4f prevLinVel = m_linearVelocity;
    hkVector4f prevAngVel;
    prevAngVel._setRotatedDir(m_orientation, m_previousStepAngularVelocity);

    hkVector4f centerOfMass;
    centerOfMass._setTransformedPos(massPropertiesTransform, mp.m_centerOfMass);
    m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

    if (mp.m_mass > 0.0f) {
        hkRotationf bodyRmotion;
        hkRotationf worldRmotion;
        hkVector4f inertiaDiagonal;
        mp.m_inertiaTensor.diagonalizeSymmetricApproximation(bodyRmotion, inertiaDiagonal, 10);
        inertiaDiagonal(3) = mp.m_mass;
        inertiaDiagonal.setMax(inertiaDiagonal, hkVector4f::getConstant<HK_QUADREAL_EPS>());

        worldRmotion.setMul(massPropertiesTransform.getRotation(), bodyRmotion);
        hkQuaternionf worldQmotion;
        worldQmotion.set(worldRmotion);
        hkVector4f inverseLength;
        inverseLength.setAll(worldQmotion.m_vec.lengthInverse<4, HK_ACC_MID, HK_SQRT_IGNORE>());
        worldQmotion.m_vec.mul(inverseLength);

        const hkQuadFloat32 diagonal = inertiaDiagonal.getQuad();
        const hkQuadFloat32 estimate = _mm_rcp_ps(diagonal);
        m_orientation = worldQmotion;

        const hkQuadFloat32 two = _mm_load_ps(
            reinterpret_cast<const float*>(hkMath::hkSse_floatTwo));
        const hkQuadFloat32 correction = _mm_sub_ps(two, _mm_mul_ps(diagonal, estimate));
        hkVector4f inverse(_mm_mul_ps(correction, estimate));
        inverse.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_NEAREST>(m_inverseInertia);
    } else {
        for (int i = 0; i < 4; ++i) {
            m_inverseInertia[i].setZero();
        }
    }

    setVelocities(linVel, angVel, m_centerOfMassAndMassFactor);
    setPreviousStepVelocities(prevLinVel, prevAngVel, m_centerOfMassAndMassFactor);
}
}   // namespace ns_hknpMotion_setFromMassProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14174f400  Havok/physics/physics/dynamics/motion/hknpMotion.cpp:157
#pragma push_macro("hkSse_floatTwo")
// Bind the reciprocal helper's SIMD constant to the original data symbol.
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo

class hknpMotion
{
public:
    void getInverseInertiaWorld(hkMatrix3f& inverseInertia) const;
    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effectiveMass) const;

private:
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
};

// Subtracts the argument from the destination matrix in place.
extern "C" void hkMatrix3f_sub(hkMatrix3f* destination, const hkMatrix3f& subtrahend);

// src: decorated symbol in the local symbol table
void hknpMotion::buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effectiveMass) const
{
    hkVector4f inverseInertiaAndMass;
    inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
    hkFloat32 inverseMass = inverseInertiaAndMass.getComponent<3>().getReal();
    if (inverseMass == 0.0f) {
        inverseMass = 1.0f;
    }

    hkVector4f offset;
    offset.setSub(position, m_centerOfMassWorld);
    hkMatrix3f skew;
    skew.setCrossSkewSymmetric(offset);
    hkMatrix3f inverseInertiaWorld;
    getInverseInertiaWorld(inverseInertiaWorld);

    effectiveMass.setZero();
    effectiveMass(0, 0) = inverseMass;
    effectiveMass(1, 1) = inverseMass;
    effectiveMass(2, 2) = inverseMass;

    hkMatrix3f skewTimesInertia;
    skewTimesInertia._setMul(skew, inverseInertiaWorld);
    hkMatrix3f angularInverseMass;
    angularInverseMass._setMul(skewTimesInertia, skew);
    hkMatrix3f_sub(&effectiveMass, angularInverseMass);

    effectiveMass._invertSymmetric();
}
#pragma pop_macro("hkSse_floatTwo")
