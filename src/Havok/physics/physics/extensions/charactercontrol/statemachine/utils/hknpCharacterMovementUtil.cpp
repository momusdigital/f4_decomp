// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/utils/hknpCharacterMovementUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8a090  Havok/physics/physics/extensions/charactercontrol/statemachine/utils/hknpCharacterMovementUtil.cpp:13
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCharacterMovementUtil
{
public:
    struct hknpMovementUtilInput
    {
        enum DesiredVelocitySpace
        {
            uiUnknown0 = 0  // meaning unknown
        };

        hkVector4f m_forward;
        hkVector4f m_up;
        hkVector4f m_surfaceNormal;
        hkVector4f m_currentVelocity;
        hkVector4f m_desiredVelocity;
        hkVector4f m_surfaceVelocity;
        float m_gain;
        float m_maxVelocityDelta;
        hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
    };

    static void calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut);
};

// src: PC_PDB_2019 0x141a8a090
void hknpCharacterMovementUtil::calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut)
{
    // Build the surface frame: x and y lie in the surface plane, z is the surface normal.
    hkVector4f sideAxis;
    sideAxis.setCross(input.m_forward, input.m_up);
    if (sideAxis.lengthSquared<3>().isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        return;
    }
    sideAxis.normalize<3>();
    hkVector4f surfaceRight;
    surfaceRight.setCross(sideAxis, input.m_surfaceNormal);
    surfaceRight.normalize<3>();
    hkVector4f surfaceForward;
    surfaceForward.setCross(surfaceRight, input.m_surfaceNormal);
    surfaceForward.normalize<3>();
    hkRotationf surfaceFrame;
    surfaceFrame.setCols(surfaceRight, surfaceForward, input.m_surfaceNormal);

    // Velocity relative to the surface, in the surface frame.
    hkVector4f relative;
    relative.setSub(input.m_currentVelocity, input.m_surfaceVelocity);
    relative.setRotatedInverseDir(surfaceFrame, relative);

    hkVector4f desired;
    if (input.m_desiredVelocitySpace == hknpMovementUtilInput::uiUnknown0)
    {
        desired = input.m_desiredVelocity;
    }
    else
    {
        // Build the surface-space direction from two dot products and preserve the desired speed.
        // Q14: a local copy of m_desiredVelocity, kept for the bytes.
        hkVector4f worldDesired = input.m_desiredVelocity;
        hkSimdFloat32 forwardComponent = worldDesired.dot<3>(input.m_forward);
        hkSimdFloat32 sideComponent = worldDesired.dot<3>(surfaceForward);
        hkSimdFloat32 speed = worldDesired.length<3>();
        desired.set(-forwardComponent, sideComponent, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        desired.normalize<3>();
        desired.mul(speed);
    }

    // Steer towards the desired velocity, limiting the change per step.
    hkVector4f diff;
    diff.setSub(desired, relative);
    hkSimdFloat32 diffLengthSquared = diff.lengthSquared<3>();
    hkSimdFloat32 gain;
    if (diffLengthSquared.getReal() * input.m_gain * input.m_gain > input.m_maxVelocityDelta * input.m_maxVelocityDelta)
    {
        gain.load<1>(&input.m_maxVelocityDelta);
        gain.mul(diffLengthSquared.sqrtInverse());
    }
    else
    {
        gain = hkSimdFloat32::fromFloat(input.m_gain);
    }
    relative.addMul(gain, diff);

    velocityOut.setRotatedDir(surfaceFrame, relative);
    // Q14: the copy-out, add and copy-back order of velocityOut is chosen for the bytes.
    hkVector4f result = velocityOut;
    result.add(input.m_surfaceVelocity);
    velocityOut = result;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
