// Functions of Havok/physics/constraint/data/wheel/hkpWheelConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkpConstraintData.h"
#include "types/hkp2dAngConstraintAtom.h"

// @f4 0x14192e2a0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:121
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
// src: The sine coefficients and range-reduction tables used by hkMath::quadSin.
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#undef hkSse_sinCoeff0
#undef hkSse_sinCoeff1
#undef hkSse_sinCoeff2
#undef hkSse_cosCoeff0
#undef hkSse_cosCoeff1
#undef hkSse_cosCoeff2
#undef hkSse_signMask
#undef hkSse_fourOverPi
#undef hkSse_DP1
#undef hkSse_DP2
#undef hkSse_DP3
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_intOne


struct hkpSetLocalTransformsConstraintAtom
{
    hkUint16 m_type;
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpLinLimitConstraintAtom
{
    hkUint16 m_type;
    hkUint8 m_axisIndex;
    hkReal m_min;
    hkReal m_max;
};

struct hkpLinSoftConstraintAtom
{
    hkUint16 m_type;
    hkUint8 m_axisIndex;
    hkReal m_tau;
    hkReal m_damping;
};

struct hkpLinConstraintAtom
{
    hkUint16 m_type;
    hkUint8 m_axisIndex;
};

struct hkpSetLocalRotationsConstraintAtom
{
    hkUint16 m_type;
    hkRotationf m_rotationA;
    hkRotationf m_rotationB;
};


// src: PC_PDB_2019 0x14192e2a0
class hkpWheelConstraintData : public hkpConstraintData
{
public:
    void setSteeringAngle(float angle);

private:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;
        hkpLinLimitConstraintAtom m_lin0Limit;
        hkpLinSoftConstraintAtom m_lin0Soft;
        hkpLinConstraintAtom m_lin1;
        hkpLinConstraintAtom m_lin2;
        // The rest of the suspension atom storage precedes the steering rotations.
        hkUint64 : 64;
        hkUint64 : 64;
        hkUint64 : 64;
        hkUint64 : 64;
        hkpSetLocalRotationsConstraintAtom m_steeringBase;
        hkp2dAngConstraintAtom m_2dAng;
    };

    Atoms m_atoms;
    hkVector4f m_initialAxleInB;
    hkVector4f m_initialSteeringAxisInB;
};

// src: PC_PDB_2019 0x14192e2a0
void hkpWheelConstraintData::setSteeringAngle(float angle)
{
    const hkReal sinAlpha = hkMath::sin(angle);
    const hkReal cosAlpha = hkMath::sqrt(1.0f - sinAlpha * sinAlpha);

    hkVector4f tangent = m_initialSteeringAxisInB;
    tangent.setCross(tangent, m_initialAxleInB);

    hkRotationf& rotation = m_atoms.m_steeringBase.m_rotationB;
    hkVector4f& axle = rotation.getColumn<0>();
    axle.setMul(hkSimdFloat32::fromFloat(cosAlpha), m_initialAxleInB);
    axle.addMul(hkSimdFloat32::fromFloat(sinAlpha), tangent);
    rotation.getColumn<2>().setCross(axle, m_initialSteeringAxisInB);
}
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
