// Functions of Havok/common/internal/simplexsolver/hkSimplexSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkSimplexSolverActivePlanes.h"

// @f4 0x141a8cd10  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:184
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkSurfaceConstraintInfo.
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

// src: PC_PDB_2019 hkSurfaceConstraintInteraction. Enum names are retained;
// individual values are not served, so zero is not given an invented name.
struct hkSurfaceConstraintInteraction
{
    enum hkStatus {};
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    hkStatus m_status;
};

// src: PC_PDB_2019 hkSimplexSolverInput and hkSimplexSolverOutput.
struct hkSimplexSolverInput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};
struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};


// src: PC_PDB_2019 hkSimplexSolverInfo. Four entries follow the measured96B
// support-array extent and24B record layout, confirmed by four initial records.
struct hkSimplexSolverInfo
{
    hkSimplexSolverActivePlanes m_supportPlanes[4];
    int m_numSupportPlanes;
    hkSimdFloat32 m_currentTime;
    const hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};

// src: PC_PDB_2019 0x141a8c9d0. Genuine retained one-plane body;
// exact const/reference spelling follows measured reads and argument ABI.
static void hkSimplexSolverSolve1d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci,
    const hkVector4f& velocityIn, hkVector4f& velocityOut)
{
    const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    const hkSimdFloat32 staticFriction = hkSimdFloat32::fromFloat(sci.m_staticFriction);
    const hkSimdFloat32 dynamicFriction = hkSimdFloat32::fromFloat(sci.m_dynamicFriction);
    const hkVector4f surfaceVelocity = sci.m_velocity;
    const hkVector4f normal = sci.m_plane;
    hkVector4f tangent;
    tangent.setSub(velocityIn, surfaceVelocity);
    const hkSimdFloat32 normalSpeed = tangent.dot<3>(normal);
    const hkSimdFloat32 originalLengthSquared = tangent.lengthSquared<3>();
    tangent.subMul(normal, normalSpeed);
    const hkSimdFloat32 normalSpeedSquared = normalSpeed * normalSpeed;

    const hkSimdFloat32 upSpeed = info.m_input->m_upVector.dot<3>(tangent);
    hkSimdFloat32 extraFriction = hkSimdFloat32::fromFloat(
        upSpeed.isGreaterZero() ? sci.m_extraUpStaticFriction : sci.m_extraDownStaticFriction);
    if (extraFriction.isGreaterZero()) {
        hkVector4f lateralAxis;
        lateralAxis.setCross(info.m_input->m_upVector, normal);
        const hkSimdFloat32 lateralLengthSquared = lateralAxis.lengthSquared<3>();
        hkSimdFloat32 lateralSpeed = zero;
        if (lateralLengthSquared.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            lateralAxis.mul(lateralLengthSquared.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
            lateralSpeed = lateralAxis.dot<3>(tangent);
            if ((staticFriction * staticFriction * normalSpeedSquared).isGreaterEqual(
                    lateralSpeed * lateralSpeed)) {
                tangent.subMul(lateralAxis, lateralSpeed);
                lateralSpeed = zero;
            }
        }
        extraFriction.add(staticFriction);
        if ((extraFriction * extraFriction * normalSpeedSquared).isGreaterEqual(
                originalLengthSquared - lateralSpeed * lateralSpeed - normalSpeedSquared)) {
            if (lateralSpeed.isEqualZero()) {
                velocityOut = surfaceVelocity;
                return;
            }
            tangent.setMul(lateralAxis, lateralSpeed);
        }
    } else {
        if (((staticFriction * staticFriction + hkSimdFloat32::getConstant<HK_QUADREAL_1>()) * normalSpeedSquared).isGreaterEqual(
                originalLengthSquared)) {
            velocityOut = surfaceVelocity;
            return;
        }
    }

    if (dynamicFriction.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_1>())) {
        const hkSimdFloat32 tangentLengthSquared = tangent.lengthSquared<3>();
        if (tangentLengthSquared.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
            tangentLengthSquared.isGreater(hkSimdFloat32::fromFloat(0.001f) * originalLengthSquared)) {
            hkSimdFloat32 inverseTangentLengthSquared;
            inverseTangentLengthSquared.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(
                tangentLengthSquared);
            const hkSimdFloat32 ratio = inverseTangentLengthSquared * originalLengthSquared;
            const hkSimdFloat32 factor = (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dynamicFriction) *
                ratio.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + dynamicFriction;
            tangent.mul(factor);
            tangent.subMul(normal, tangent.dot<3>(normal));
        }
    }
    velocityOut.setAdd(tangent, surfaceVelocity);
}

// src: PC_PDB_2019 0x141a8cd10
void hkSimplexSolverSolve2d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut)
{
    hkVector4f axis;
    axis.setCross(sci0.m_plane, sci1.m_plane);
    hkSimdFloat32 axisLen2 = axis.lengthSquared<3>();

    if (axisLen2.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        hkSimdFloat32 invAxisLen = axisLen2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        axis.mul(invAxisLen);

        hkVector4f axisVel;
        {
            hkMatrix3f m;
            hkVector4f r0; r0.setCross(sci0.m_plane, sci1.m_plane);
            hkVector4f r1; r1.setCross(sci1.m_plane, axis);
            hkVector4f r2; r2.setCross(axis, sci0.m_plane);
            m.setCols(r0, r1, r2);

            hkVector4f sumVel; sumVel.setAdd(sci0.m_velocity, sci1.m_velocity);
            const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkVector4f t;
            t.set(axis.dot<3>(sumVel) * half, sci0.m_plane.dot<3>(sci0.m_velocity), sci1.m_plane.dot<3>(sci1.m_velocity), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            axisVel._setRotatedDir(m, t);
            axisVel.mul(invAxisLen);
        }

        hkVector4f absVel; absVel.setAbs(axisVel);
        if (!info.m_input->m_maxSurfaceVelocity.less(absVel).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
        {
            hkVector4f diff; diff.setSub(velocityIn, axisVel);
            hkSimdFloat32 zero; zero.setZero();
            hkSimdFloat32 diffLen2 = diff.lengthSquared<3>();
            hkSimdFloat32 upDot = info.m_input->m_upVector.dot<3>(axis);
            hkSimdFloat32 axisDot = diff.dot<3>(axis);

            hkSimdFloat32 staticFriction = hkSimdFloat32::fromFloat(sci0.m_staticFriction + sci1.m_staticFriction);
            if ((axisDot * upDot).isGreater(zero))
                staticFriction.add(hkSimdFloat32::fromFloat(sci0.m_extraUpStaticFriction + sci1.m_extraUpStaticFriction) * upDot);
            else
                staticFriction.add(hkSimdFloat32::fromFloat(sci0.m_extraDownStaticFriction + sci1.m_extraDownStaticFriction) * upDot);
            hkSimdFloat32 dynamicFriction = hkSimdFloat32::fromFloat(sci0.m_dynamicFriction + sci1.m_dynamicFriction);
            const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            staticFriction.mul(half);
            dynamicFriction.mul(half);
            hkSimdFloat32 axisDot2 = axisDot * axisDot;
            hkSimdFloat32 perpLen2 = diffLen2 - axisDot2;

            if ((staticFriction * staticFriction * perpLen2).isGreaterEqual(axisDot2))
            {
                velocityOut = axisVel;
                return;
            }

            const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            if (dynamicFriction.isLess(one) && axisDot2.isGreater(hkSimdFloat32::fromFloat(0.001f) * diffLen2))
            {
                hkSimdFloat32 invAxisDot; invAxisDot.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(axisDot);
                invAxisDot.setAbs(invAxisDot);
                hkSimdFloat32 f = diffLen2.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() * invAxisDot * (one - dynamicFriction) + dynamicFriction;
                axisDot.mul(f);
            }
            velocityOut.setAddMul(axisVel, axis, axisDot);
            return;
        }
    }

    {
        info.m_output->m_planeInteractions[&sci0 - info.m_input->m_constraints].m_status = static_cast<hkSurfaceConstraintInteraction::hkStatus>(2);
        info.m_output->m_planeInteractions[&sci1 - info.m_input->m_constraints].m_status = static_cast<hkSurfaceConstraintInteraction::hkStatus>(2);

        if (sci0.m_priority > sci1.m_priority)
        {
            hkSimplexSolverSolve1d(info, sci1, velocityIn, velocityOut);
            hkSimplexSolverSolve1d(info, sci0, velocityOut, velocityOut);
        }
        else
        {
            hkSimplexSolverSolve1d(info, sci0, velocityIn, velocityOut);
            hkSimplexSolverSolve1d(info, sci1, velocityOut, velocityOut);
        }
    }
}

static_assert(sizeof(hkSurfaceConstraintInfo) == 64 &&
    sizeof(hkSurfaceConstraintInteraction) == 16 &&
    sizeof(hkSimplexSolverInput) == 96 && sizeof(hkSimplexSolverOutput) == 48 &&
    sizeof(hkSimplexSolverActivePlanes) == 24 && sizeof(hkSimplexSolverInfo) == 144,
    "PDB solver layouts");
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
