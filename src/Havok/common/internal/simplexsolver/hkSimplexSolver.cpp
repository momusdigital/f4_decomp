// Functions of Havok/common/internal/simplexsolver/hkSimplexSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141a8c440  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:596
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hkSimplexSolverSolve {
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

// src: PC_PDB_2019 hkSimplexSolverActivePlanes.
struct hkSimplexSolverActivePlanes
{
    int m_index;
    const hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;
};

// src: PC_PDB_2019 hkSimplexSolverInfo.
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
static void hkSimplexSolverSolve2d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut)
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
                staticFriction = staticFriction + hkSimdFloat32::fromFloat(sci0.m_extraUpStaticFriction + sci1.m_extraUpStaticFriction) * upDot;
            else
                staticFriction = staticFriction + hkSimdFloat32::fromFloat(sci0.m_extraDownStaticFriction + sci1.m_extraDownStaticFriction) * upDot;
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

// Q14: stand-in body for the plane examination step of the same unit; only its
// use of the solver info (read and written in place, never stored) matters here.
static bool hkSimplexSolverSolveTest1d(const hkSurfaceConstraintInfo& sci, const hkVector4f& velocityIn)
{
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(velocityIn, sci.m_velocity);
    return relativeVelocity.dot<3>(sci.m_plane).isLess(
        hkSimdFloat32::fromFloat(-0.001f)) != 0;
}

static void hkSimplexSolverExamineActivePlanes(hkSimplexSolverInfo& info)
{
    for (;;)
    {
        switch (info.m_numSupportPlanes)
        {
        case 1:
            hkSimplexSolverSolve1d(info, *info.m_supportPlanes[0].m_constraint,
                info.m_output->m_velocity, info.m_output->m_velocity);
            return;
        case 2:
        {
            hkVector4f velocity;
            hkSimplexSolverSolve1d(info, *info.m_supportPlanes[1].m_constraint,
                info.m_output->m_velocity, velocity);
            if (!hkSimplexSolverSolveTest1d(*info.m_supportPlanes[0].m_constraint, velocity))
            {
                info.m_output->m_velocity = velocity;
                info.m_supportPlanes[0] = info.m_supportPlanes[1];
                info.m_numSupportPlanes = 1;
                return;
            }
            hkSimplexSolverSolve2d(info, *info.m_supportPlanes[0].m_constraint,
                *info.m_supportPlanes[1].m_constraint,
                info.m_output->m_velocity, info.m_output->m_velocity);
            return;
        }
        case 3:
        {
            for (int i = 0; i < 2; ++i)
            {
                hkVector4f velocity;
                hkSimplexSolverSolve1d(info, *info.m_supportPlanes[2].m_constraint,
                    info.m_output->m_velocity, velocity);
                if (!hkSimplexSolverSolveTest1d(*info.m_supportPlanes[i].m_constraint, velocity))
                {
                    info.m_output->m_velocity = velocity;
                    info.m_supportPlanes[0] = info.m_supportPlanes[2];
                    info.m_numSupportPlanes = 1;
                    return;
                }
            }
            for (int i = 0; i < 2; ++i)
            {
                hkVector4f velocity;
                hkSimplexSolverSolve2d(info, *info.m_supportPlanes[i].m_constraint,
                    *info.m_supportPlanes[2].m_constraint, info.m_output->m_velocity, velocity);
                if (!hkSimplexSolverSolveTest1d(*info.m_supportPlanes[1 - i].m_constraint, velocity))
                {
                    info.m_output->m_velocity = velocity;
                    info.m_supportPlanes[1 - i] = info.m_supportPlanes[2];
                    info.m_numSupportPlanes = 2;
                    return;
                }
            }
            info.m_output->m_velocity.setZero();
            return;
        }
        default:
        {
            int worst = 0;
            for (int i = 1; i < info.m_numSupportPlanes; ++i)
            {
                if (info.m_supportPlanes[i].m_constraint->m_priority <
                    info.m_supportPlanes[worst].m_constraint->m_priority)
                    worst = i;
            }
            info.m_supportPlanes[worst] = info.m_supportPlanes[info.m_numSupportPlanes - 1];
            info.m_numSupportPlanes--;
            break;
        }
        }
    }
}
// Q14: the 23-bit division written out step by step.
static inline hkSimdFloat32 hkSimplexSolverDivide(hkSimdFloat32Parameter a, hkSimdFloat32Parameter b)
{
    hkSimdFloat32 r; r.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(b); hkSimdFloat32 q; q.m_real = _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatTwo, (r * b).m_real); return q * r * a;
}

// src: PC_PDB_2019 0x141a8c440. Void/ref spelling follows the measured ABI and
// side effects; the undecorated PDB identity alone does not prove the prototype.
extern "C" void hkSimplexSolverSolve(const hkSimplexSolverInput& input,
                                    hkSimplexSolverOutput& output)
{
    hkSimplexSolverInfo info;
    {
        // Q14: one initialised record copied into every support slot.
        hkSimplexSolverActivePlanes planes;
        planes.m_index = static_cast<int>(0xfafafafa);
        planes.m_constraint = 0;
        planes.m_interaction = 0;
        for (int i = 0; i < 4; ++i)
            info.m_supportPlanes[i] = planes;
    }
    info.m_numSupportPlanes = 0;
    info.m_currentTime = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    info.m_input = &input;
    info.m_output = &output;
    hkSimdFloat32 remainingTime;
    remainingTime.setFromFloat(input.m_deltaTime);
    output.m_velocity = input.m_velocity;
    output.m_position = input.m_position;

    for (int i = 0; i < input.m_numConstraints; ++i)
    {
        hkSurfaceConstraintInteraction& interaction = output.m_planeInteractions[i];
        interaction.m_touched = 0;
        interaction.m_stopped = 0;
        interaction.m_surfaceTime = 0.0f;
        interaction.m_penaltyDistance = 0.0f;
        interaction.m_status = static_cast<hkSurfaceConstraintInteraction::hkStatus>(0);
    }
    if (remainingTime.isLessZero())
        return;

    hkSimdFloat32 zero; zero.setZero();
    const hkSimdFloat32 advanceThreshold = hkSimdFloat32::fromFloat(0.0001f);
    for (;;)
    {
        hkSimdFloat32 hitTime = remainingTime;
        int hitIndex = -1;
        for (int i = 0; i < input.m_numConstraints; ++i)
        {
            if (info.m_numSupportPlanes >= 1 && info.m_supportPlanes[0].m_index == i)
                continue;
            if (info.m_numSupportPlanes >= 2 && info.m_supportPlanes[1].m_index == i)
                continue;
            if (info.m_numSupportPlanes >= 3 && info.m_supportPlanes[2].m_index == i)
                continue;
            if (output.m_planeInteractions[i].m_status != 0)
                continue;

            const hkSurfaceConstraintInfo& constraint = input.m_constraints[i];
            hkVector4f relativeVelocity;
            relativeVelocity.setSub(output.m_velocity, constraint.m_velocity);
            hkSimdFloat32 closingSpeed;
            closingSpeed.setSub(zero, relativeVelocity.dot<3>(constraint.m_plane));
            if (!closingSpeed.isGreaterZero())
                continue;

            hkVector4f relativePosition;
            relativePosition.setSubMul(output.m_position, constraint.m_velocity,
                                       info.m_currentTime);
            hkSimdFloat32 distance = constraint.m_plane.dot4xyz1(relativePosition);
            distance.zeroIfTrue(distance.lessEqual(
                hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
            // Q14: the penalty is loaded with the one-component load.
            hkSimdFloat32 penalty;
            penalty.load<1>(&info.m_output->m_planeInteractions[i].m_penaltyDistance);
            hkSimdFloat32 numerator;
            numerator.setAdd(distance, penalty);
            if (numerator.isGreaterEqual(hitTime * closingSpeed))
                continue;

            hitTime = hkSimplexSolverDivide(numerator, closingSpeed);
            hitIndex = i;
        }

        if (hitTime.isGreater(advanceThreshold))
        {
            info.m_currentTime.add(hitTime);
            remainingTime.sub(hitTime);
            output.m_position.addMul(hitTime, output.m_velocity);
            for (int i = 0; i < info.m_numSupportPlanes; ++i)
            {
                hkSurfaceConstraintInteraction& interaction =
                    *info.m_supportPlanes[i].m_interaction;
                // Q14: load, add and store keep the flag store after the time update.
                hkSimdFloat32 surfaceTime;
                surfaceTime.load<1>(&interaction.m_surfaceTime);
                surfaceTime.add(hitTime);
                surfaceTime.store<1>(&interaction.m_surfaceTime);
                interaction.m_touched = 1;
            }
            output.m_deltaTime = info.m_currentTime.getReal();
            if (info.m_currentTime.isGreater(
                    hkSimdFloat32::fromFloat(info.m_input->m_minDeltaTime)))
                break;
        }
        if (hitIndex < 0)
        {
            output.m_deltaTime = input.m_deltaTime;
            break;
        }

        hkSimplexSolverActivePlanes& plane = info.m_supportPlanes[info.m_numSupportPlanes++];
        plane.m_index = hitIndex;
        plane.m_constraint = &input.m_constraints[hitIndex];
        plane.m_interaction = &output.m_planeInteractions[hitIndex];
        plane.m_interaction->m_penaltyDistance =
            (plane.m_interaction->m_penaltyDistance + 1.1920928955078125e-7f) * 2.0f;
        hkSimplexSolverExamineActivePlanes(info);
        if (remainingTime.isLessZero())
            break;
    }
}

static_assert(sizeof(hkSurfaceConstraintInfo) == 64 &&
    sizeof(hkSurfaceConstraintInteraction) == 16 &&
    sizeof(hkSimplexSolverInput) == 96 && sizeof(hkSimplexSolverOutput) == 48 &&
    sizeof(hkSimplexSolverActivePlanes) == 24 && sizeof(hkSimplexSolverInfo) == 144,
    "PDB solver layouts");

}   // namespace ns_hkSimplexSolverSolve
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141a8c880  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:38
namespace ns_hkSimplexSolverSortInfo {
// Layout fits the Havok surface constraint (plane, velocity, frictions, priority); names reasoned.
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

// Names reasoned from the function name.
class hkSurfaceConstraintInteraction;
struct hkSimplexSolverActivePlanes
{
    void* pUnknown00;       // meaning unknown
    hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;       // meaning unknown
};

struct hkSimplexSolverInfo
{
    hkSimplexSolverActivePlanes m_supportPlanes[4];
    int m_numSupportPlanes;
};

// src: PC_PDB_2019 0x141a8c880
void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info)
{
    for (int i = 0; i < info.m_numSupportPlanes - 1; i++)
    {
        for (int j = i + 1; j < info.m_numSupportPlanes; j++)
        {
            hkSimplexSolverActivePlanes& a = info.m_supportPlanes[i];
            hkSimplexSolverActivePlanes& b = info.m_supportPlanes[j];
            if (a.m_constraint->m_priority < b.m_constraint->m_priority)
                continue;
            if (a.m_constraint->m_priority == b.m_constraint->m_priority
                && a.m_constraint->m_velocity.lengthSquared3().isLess(b.m_constraint->m_velocity.lengthSquared3()))
                continue;
            hkSimplexSolverActivePlanes t = a;
            a = b;
            b = t;
        }
    }
}
}   // namespace ns_hkSimplexSolverSortInfo

// @f4 0x141a8c970  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:65
extern const float real_ba83126f;

// src: PC_PDB_2019 0x141a8c970
int hkSimplexSolverSolveTest1d(const __m128* sci, const __m128* velocityIn)
{
    float eps = real_ba83126f;
    __m128 e = _mm_shuffle_ps(_mm_load_ss(&eps), _mm_load_ss(&eps), 0);
    __m128 v = _mm_load_ps((const float*)velocityIn);
    v = _mm_mul_ps(_mm_sub_ps(v, sci[1]), sci[0]);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0)), _mm_shuffle_ps(v, v, 0xaa));
    int c = _mm_ucomilt_ss(sum, e);
    int result = 0;
    return result + c;
}

// @f4 0x141a8c9d0  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSimplexSolverSolve1d {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkSimplexSolverInput {
  hkVector4f m_position, m_velocity, m_maxSurfaceVelocity, m_upVector;
};
struct hkSimplexSolverInfo {
  char m_supportPlanes[96];
  int m_numSupportPlanes;
  hkSimdFloat32 m_currentTime;
  const hkSimplexSolverInput *m_input;
};
struct hkSurfaceConstraintInfo {
  hkVector4f m_plane, m_velocity;
  float m_staticFriction, m_extraUpStaticFriction, m_extraDownStaticFriction,
      m_dynamicFriction;
  int m_priority;
};

// src: PC_PDB_2019 0x141a8c9d0
void hkSimplexSolverSolve1d(const hkSimplexSolverInfo &info,
                            const hkSurfaceConstraintInfo &sci,
                            const hkVector4f &velocityIn,
                            hkVector4f &velocityOut) {
  const hkSimdFloat32 dynamic = hkSimdFloat32::fromFloat(sci.m_dynamicFriction);
  hkSimdFloat32 friction;
  friction.load<1>(&sci.m_staticFriction);
  hkVector4f relative;
  relative.setSub(velocityIn, sci.m_velocity);
  hkSimdFloat32 normal = relative.dot<3>(sci.m_plane);
  hkSimdFloat32 speedSq = relative.lengthSquared<3>();
  relative.subMul(normal, sci.m_plane);
  const hkSimdFloat32 normalSq = normal * normal;

  hkSimdFloat32 extra = hkSimdFloat32::fromFloat(
      info.m_input->m_upVector.dot<3>(relative).isGreaterZero()
          ? sci.m_extraUpStaticFriction
          : sci.m_extraDownStaticFriction);
  if (extra.isGreaterZero()) {
    hkVector4f side;
    side.setCross(info.m_input->m_upVector, sci.m_plane);
    hkSimdFloat32 sideSq = side.lengthSquared<3>();
    hkSimdFloat32 slide;
    slide.setZero();
    if (sideSq > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) {
      side.mul(sideSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
      slide = side.dot<3>(relative);
      if (friction * friction * normalSq >= slide * slide) {
        relative.subMul(side, slide);
        slide.setZero();
      }
    }
    const hkSimdFloat32 total = friction + extra;
    if (total * total * normalSq >= (speedSq - slide * slide) - normalSq) {
      if (slide.isEqualZero()) {
        velocityOut = sci.m_velocity;
        return;
      }
      relative.setMul(side, slide);
    }
  } else if ((hkSimdFloat32::getConstant<HK_QUADREAL_1>() + friction * friction) *
             normalSq >= speedSq) {
    velocityOut = sci.m_velocity;
    return;
  }
  if (dynamic < hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {
    hkSimdFloat32 projectedSq = relative.lengthSquared<3>();
    if (projectedSq >= hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() &&
        projectedSq > hkSimdFloat32::fromFloat(0.001f) * speedSq) {
      hkSimdFloat32 ratio;
      ratio.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(speedSq, projectedSq);
      relative.mul(dynamic + (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dynamic) * ratio.sqrt());
      relative.subMul(sci.m_plane, relative.dot<3>(sci.m_plane));
    }
  }
  velocityOut.setAdd(relative, sci.m_velocity);
}
}   // namespace ns_hkSimplexSolverSolve1d
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a8d150  Havok/common/internal/simplexsolver/hkSimplexSolver.cpp:314
namespace ns_hkSimplexSolverSolve3d {
struct hkSurfaceConstraintInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction // src: reasoned; offsets from this function, other field names guessed
{
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
};

struct hkSimplexSolverOutput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

struct hkSimplexSolverActivePlanes // src: reasoned; offsets from this function, other field names guessed
{
    int m_index;
    const hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;
};

struct hkSimplexSolverInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkSimplexSolverActivePlanes m_supportPlanes[4];
    int m_numSupportPlanes;
    hkVector4f m_currentVelocity;
    hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};

void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info); // src: PC_PDB_2019 0x141a8c880
// hkSimplexSolverSolve2d (src: PC_PDB_2019 0x141a8cd10); not bound in the shared map
void hkSimplexSolverSolve2d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut);

void hkSimplexSolverSolve3d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkSurfaceConstraintInfo& sci2, hkBool32 allowResort, const hkVector4f& velocityIn, hkVector4f& velocityOut) // src: PC_PDB_2019 0x141a8d150
{
    {
        hkVector4f r[3];
        r[0].setCross(sci1.m_plane, sci2.m_plane);
        r[1].setCross(sci2.m_plane, sci0.m_plane);
        r[2].setCross(sci0.m_plane, sci1.m_plane);

        const hkSimdFloat32 det = sci0.m_plane.dot<3>(r[0]);
        hkSimdFloat32 absDet; absDet.setAbs(det);
        if (!absDet.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            hkVector4f points;
            points.set(sci0.m_velocity.dot<3>(sci0.m_plane), sci1.m_velocity.dot<3>(sci1.m_plane), sci2.m_velocity.dot<3>(sci2.m_plane), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

            hkVector4f newVelocity;
            newVelocity.setMul(r[0], points.getComponent<0>());
            newVelocity.addMul(r[1], points.getComponent<1>());
            newVelocity.addMul(r[2], points.getComponent<2>());

            hkVector4f detVector; detVector.setAll(det);
            newVelocity.div(detVector);

            hkVector4f absVelocity; absVelocity.setAbs(newVelocity);
            if (!info.m_input->m_maxSurfaceVelocity.less(absVelocity).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
            {
                velocityOut = newVelocity;
                return;
            }
        }
    }

    const hkSurfaceConstraintInfo* p0 = &sci0;
    const hkSurfaceConstraintInfo* p1 = &sci1;
    const hkSurfaceConstraintInfo* p2 = &sci2;
    if (allowResort)
    {
        hkSimplexSolverSortInfo(info);
        p0 = info.m_supportPlanes[0].m_constraint;
        p1 = info.m_supportPlanes[1].m_constraint;
        p2 = info.m_supportPlanes[2].m_constraint;
    }

    info.m_output->m_planeInteractions[p0 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p1 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p2 - info.m_input->m_constraints].m_status = 1;

    const int numSupportPlanes = info.m_numSupportPlanes;
    hkSimplexSolverSolve2d(info, *p0, *p1, velocityIn, velocityOut);
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d(info, *p0, *p2, velocityOut, velocityOut);
    }
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d(info, *p1, *p2, velocityOut, velocityOut);
    }
}
}   // namespace ns_hkSimplexSolverSolve3d
